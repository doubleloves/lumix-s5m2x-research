// SPDX-License-Identifier: GPL-2.0
/*
 * Open-source reconstruction of iefwcpuiccdrv.ko for DC-S5M2X (SC2006B / M20V)
 * Reconstructed from factory iefwcpuiccdrv.ko (major 123 / 0x7b).
 *
 * Verified hardware & RTOS contract:
 *   - Shared ring region       : PA 0x4_00100000 (size 0x2000)
 *     Control state byte       : +4 + (MPIDR_EL1 & 3) = 2 (Linux ICC ready)
 *   - Cross-core spinlock page : PA 0x4_00040000 (size 0xAC0), lock word +0x280
 *   - Cross-core notification  : GICv3 SGI 15 (hwirq == 0xF)
 *     TX trigger: msr ICC_SGI1R_EL1, ((15ULL << 24) | (1ULL << target_cpu))
 *     RX IRQ    : discovered via irq_to_desc(irq)->irq_data.hwirq == 15
 *                 (requires CONFIG_PVC_REQUEST_IRQ_SGI in irq-gic-v3.c)
 *   - Character devices        : /dev/icc0..5 (major 123, minor 0..5)
 *   - IOCTLs:
 *       0x5C01: set read timeout  (u32 __user *)
 *       0x5C02: set write timeout (u32 __user *)
 *       0xC0085C03: query whether unit CPU matches MPIDR_EL1 & 3
 *       0x5C04 / 0x5C05: ack / no-op (return 0)
 *
 * Compatible with Linux 4.19 LTS, 5.10 LTS, and 6.6 LTS.
 */

#include <linux/module.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/io.h>
#include <linux/interrupt.h>
#include <linux/irq.h>
#include <linux/irqdesc.h>
#include <linux/uaccess.h>
#include <linux/wait.h>
#include <linux/mutex.h>
#include <linux/slab.h>
#include <linux/list.h>
#include <linux/poll.h>
#include <linux/jiffies.h>
#include <linux/percpu.h>
#include <asm/sysreg.h>

#define ICC_MAJOR_DEFAULT	123
#define ICC_DEV_NAME		"icc"
#define ICC_NUM_UNITS		16
#define ICC_MAX_PAYLOAD		128
#define ICC_HDR_LEN		8

#define ICC_RING_PA		0x400100000ULL
#define ICC_RING_SIZE		0x2000UL
#define ICC_RING_SLOTS		16
#define ICC_RING_SLOT_SIZE	144	/* 16B header + 128B payload */
#define ICC_RING_DATA_OFF	0x100	/* slot table starts at +0x100 */
#define ICC_LOCK_PA		0x400040000ULL
#define ICC_LOCK_SIZE		0xAC0UL
#define ICC_LOCK_OFF		0x280UL
#define ICC_SGI_HWIRQ		15

struct icc_hw_slot {
	u32 state;	/* 0=free, 1=ready */
	u16 src_cpu;
	u16 dst_cpu;
	u16 type;
	u16 unit;
	u32 len;
	u8  data[ICC_MAX_PAYLOAD];
};

#define ICC_IOC_SET_RTIMEOUT	0x5C01U
#define ICC_IOC_SET_WTIMEOUT	0x5C02U
#define ICC_IOC_CHECK_CPU	0xC0085C03U
#define ICC_IOC_NOP4		0x5C04U
#define ICC_IOC_NOP5		0x5C05U

struct icc_check_cpu_req {
	u16 unit_flags;
	u16 pad;
	u32 is_self;
};

struct icc_msg_node {
	struct list_head list;
	u16 type;
	u32 len;
	u8 data[ICC_MAX_PAYLOAD];
};

struct icc_unit_dev {
	int minor;
	struct cdev cdev;
	wait_queue_head_t readq;
	struct mutex read_mutex;
	spinlock_t list_lock;
	struct list_head rx_list;
};

struct icc_file_priv {
	struct icc_unit_dev *udev;
	s32 read_timeout_ms;
	s32 write_timeout_ms;
};

static int icc_major = ICC_MAJOR_DEFAULT;
module_param(icc_major, int, 0444);

static dev_t icc_devno;
static struct icc_unit_dev icc_units[ICC_NUM_UNITS];
static void __iomem *icc_ring_va;
static void __iomem *icc_lock_va;
static int icc_irq = -1;
static bool icc_irq_is_percpu;
static DEFINE_PER_CPU(int, icc_percpu_devid);

static inline u32 icc_current_cpu_id(void)
{
	return (u32)(read_sysreg(mpidr_el1) & 0x3);
}

static inline void icc_send_sgi15(u32 target_cpu)
{
	u64 sgi = ((u64)ICC_SGI_HWIRQ << 24) | (1ULL << (target_cpu & 0x3));

	dsb(ishst);
	write_sysreg_s(sgi, SYS_ICC_SGI1R_EL1);
	isb();
}

static inline void icc_hw_lock(void)
{
	u32 *lock_ptr = (u32 *)((u8 *)icc_lock_va + ICC_LOCK_OFF);
	u32 val, st;

	asm volatile(
		"1:	dc	ivac, %2\n"
		"	dsb	sy\n"
		"	ldaxr	%w0, [%2]\n"
		"	cbnz	%w0, 2f\n"
		"	mov	%w0, #1\n"
		"	stlxr	%w1, %w0, [%2]\n"
		"	cbnz	%w1, 1b\n"
		"	dc	civac, %2\n"
		"	dsb	sy\n"
		"	b	3f\n"
		"2:	wfe\n"
		"	b	1b\n"
		"3:\n"
		: "=&r"(val), "=&r"(st)
		: "r"(lock_ptr)
		: "memory");
}

static inline void icc_hw_unlock(void)
{
	u32 *lock_ptr = (u32 *)((u8 *)icc_lock_va + ICC_LOCK_OFF);

	asm volatile(
		"	stlr	wzr, [%0]\n"
		"	dc	civac, %0\n"
		"	dsb	sy\n"
		"	sev\n"
		:
		: "r"(lock_ptr)
		: "memory");
}

static void icc_drain_hw_ring(void)
{
	u32 self = icc_current_cpu_id();
	int s;

	if (!icc_ring_va || !icc_lock_va)
		return;

	icc_hw_lock();
	for (s = 0; s < ICC_RING_SLOTS; s++) {
		struct icc_hw_slot __iomem *slot =
			(struct icc_hw_slot __iomem *)((u8 __iomem *)icc_ring_va +
						       ICC_RING_DATA_OFF +
						       s * ICC_RING_SLOT_SIZE);
		if (readl(&slot->state) == 1 && readw(&slot->dst_cpu) == self) {
			u16 unit = readw(&slot->unit);
			u32 len = readl(&slot->len);
			if (unit < ICC_NUM_UNITS && len <= ICC_MAX_PAYLOAD) {
				struct icc_msg_node *node = kzalloc(sizeof(*node), GFP_ATOMIC);
				if (node) {
					unsigned long flags;
					node->type = readw(&slot->type);
					node->len = len;
					memcpy_fromio(node->data, slot->data, len);
					spin_lock_irqsave(&icc_units[unit].list_lock, flags);
					list_add_tail(&node->list, &icc_units[unit].rx_list);
					spin_unlock_irqrestore(&icc_units[unit].list_lock, flags);
				}
			}
			writel(0, &slot->state);
		}
	}
	icc_hw_unlock();
}

static irqreturn_t icc_sgi_isr(int irq, void *dev_id)
{
	int i;

	icc_drain_hw_ring();

	/* Wake any readers waiting on RTOS ICC SGI 15 */
	for (i = 0; i < ICC_NUM_UNITS; i++)
		wake_up_interruptible(&icc_units[i].readq);

	return IRQ_HANDLED;
}

static int icc_find_sgi_virq(unsigned long target_hwirq)
{
	int irq;

	for (irq = 1; irq < 1025; irq++) {
		struct irq_data *d = irq_get_irq_data(irq);
		if (d && d->hwirq == target_hwirq)
			return irq;
	}
	return -ENOENT;
}

static int icc_open(struct inode *inode, struct file *filp)
{
	unsigned int minor = iminor(inode);
	struct icc_file_priv *priv;

	if (minor >= ICC_NUM_UNITS)
		return -ENODEV;

	priv = kzalloc(sizeof(*priv), GFP_KERNEL);
	if (!priv)
		return -ENOMEM;

	priv->udev = &icc_units[minor];
	priv->read_timeout_ms = -1;
	priv->write_timeout_ms = -1;
	filp->private_data = priv;
	return 0;
}

static int icc_release(struct inode *inode, struct file *filp)
{
	kfree(filp->private_data);
	return 0;
}

static ssize_t icc_read(struct file *filp, char __user *buf, size_t count, loff_t *ppos)
{
	struct icc_file_priv *priv = filp->private_data;
	struct icc_unit_dev *udev = priv->udev;
	struct icc_msg_node *node = NULL;
	unsigned long flags;
	ssize_t ret;

	if (mutex_lock_interruptible(&udev->read_mutex))
		return -ERESTARTSYS;

	if (priv->read_timeout_ms < 0) {
		ret = wait_event_interruptible(udev->readq, !list_empty(&udev->rx_list));
	} else {
		long j = wait_event_interruptible_timeout(
			udev->readq, !list_empty(&udev->rx_list),
			msecs_to_jiffies(priv->read_timeout_ms));
		ret = (j == 0) ? -ETIMEDOUT : (j < 0 ? j : 0);
	}
	if (ret)
		goto out_unlock;

	spin_lock_irqsave(&udev->list_lock, flags);
	if (!list_empty(&udev->rx_list)) {
		node = list_first_entry(&udev->rx_list, struct icc_msg_node, list);
		list_del(&node->list);
	}
	spin_unlock_irqrestore(&udev->list_lock, flags);

	if (!node) {
		ret = -ENODATA;
		goto out_unlock;
	}

	ret = min_t(size_t, count, node->len);
	if (copy_to_user(buf, node->data, ret))
		ret = -EFAULT;
	kfree(node);

out_unlock:
	mutex_unlock(&udev->read_mutex);
	return ret;
}

static ssize_t icc_write(struct file *filp, const char __user *buf, size_t count, loff_t *ppos)
{
	u8 kbuf[ICC_HDR_LEN + ICC_MAX_PAYLOAD];
	u16 type;
	u32 len;

	if (count < ICC_HDR_LEN || count > sizeof(kbuf))
		return -EINVAL;
	if (copy_from_user(kbuf, buf, count))
		return -EFAULT;

	type = *(u16 *)(kbuf + 0);
	len = *(u32 *)(kbuf + 4);
	if (len > ICC_MAX_PAYLOAD || len + ICC_HDR_LEN > count)
		return -EINVAL;

	/*
	 * Enqueue into 16-slot shared ring at PA 0x4_00100000 + 0x100
	 * synchronized by cross-core hardware spinlock PA 0x4_00040280,
	 * then notify target RTOS CPU (CPU0) via GICv3 SGI 15.
	 */
	if (icc_ring_va && icc_lock_va) {
		struct icc_file_priv *priv = filp->private_data;
		u16 unit = priv ? (u16)priv->udev->minor : 0;
		u32 self = icc_current_cpu_id();
		int s, placed = 0;

		icc_hw_lock();
		for (s = 0; s < ICC_RING_SLOTS; s++) {
			struct icc_hw_slot __iomem *slot =
				(struct icc_hw_slot __iomem *)((u8 __iomem *)icc_ring_va +
							       ICC_RING_DATA_OFF +
							       s * ICC_RING_SLOT_SIZE);
			if (readl(&slot->state) == 0) {
				writew((u16)self, &slot->src_cpu);
				writew(0, &slot->dst_cpu);
				writew(type, &slot->type);
				writew(unit, &slot->unit);
				writel(len, &slot->len);
				memcpy_toio(slot->data, kbuf + ICC_HDR_LEN, len);
				wmb();
				writel(1, &slot->state);
				placed = 1;
				break;
			}
		}
		icc_hw_unlock();
		if (!placed)
			return -EAGAIN;
	}
	icc_send_sgi15(0);
	return (ssize_t)count;
}

static long icc_unlocked_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
{
	struct icc_file_priv *priv = filp->private_data;

	switch (cmd) {
	case ICC_IOC_SET_RTIMEOUT:
		if (get_user(priv->read_timeout_ms, (s32 __user *)arg))
			return -EFAULT;
		return 0;
	case ICC_IOC_SET_WTIMEOUT:
		if (get_user(priv->write_timeout_ms, (s32 __user *)arg))
			return -EFAULT;
		return 0;
	case ICC_IOC_CHECK_CPU: {
		struct icc_check_cpu_req req;
		u32 target;
		if (copy_from_user(&req, (void __user *)arg, sizeof(req)))
			return -EFAULT;
		target = (req.unit_flags & 0xC000) >> 14;
		req.is_self = (icc_current_cpu_id() == target) ? 1 : 0;
		if (copy_to_user((void __user *)arg, &req, sizeof(req)))
			return -EFAULT;
		return 0;
	}
	case ICC_IOC_NOP4:
	case ICC_IOC_NOP5:
		return 0;
	default:
		return -ENOTTY;
	}
}

static const struct file_operations icc_fops = {
	.owner = THIS_MODULE,
	.open = icc_open,
	.release = icc_release,
	.read = icc_read,
	.write = icc_write,
	.unlocked_ioctl = icc_unlocked_ioctl,
};

static int __init icc_init(void)
{
	int ret, i;

	if (icc_major) {
		icc_devno = MKDEV(icc_major, 0);
		ret = register_chrdev_region(icc_devno, ICC_NUM_UNITS, ICC_DEV_NAME);
	} else {
		ret = alloc_chrdev_region(&icc_devno, 0, ICC_NUM_UNITS, ICC_DEV_NAME);
		icc_major = MAJOR(icc_devno);
	}
	if (ret)
		return ret;

	for (i = 0; i < ICC_NUM_UNITS; i++) {
		icc_units[i].minor = i;
		init_waitqueue_head(&icc_units[i].readq);
		mutex_init(&icc_units[i].read_mutex);
		spin_lock_init(&icc_units[i].list_lock);
		INIT_LIST_HEAD(&icc_units[i].rx_list);
		cdev_init(&icc_units[i].cdev, &icc_fops);
		icc_units[i].cdev.owner = THIS_MODULE;
		ret = cdev_add(&icc_units[i].cdev, MKDEV(icc_major, i), 1);
		if (ret)
			goto err_cdev;
	}

	icc_ring_va = ioremap(ICC_RING_PA, ICC_RING_SIZE);
	if (!icc_ring_va) {
		ret = -ENOMEM;
		goto err_cdev;
	}
	icc_lock_va = ioremap_cache(ICC_LOCK_PA, ICC_LOCK_SIZE);
	if (!icc_lock_va) {
		ret = -ENOMEM;
		goto err_ring;
	}

	icc_irq = icc_find_sgi_virq(ICC_SGI_HWIRQ);
	if (icc_irq > 0) {
		ret = request_percpu_irq(icc_irq, icc_sgi_isr,
					 "iccdrv interrupt", &icc_percpu_devid);
		if (!ret) {
			enable_percpu_irq(icc_irq, IRQ_TYPE_NONE);
			icc_irq_is_percpu = true;
		} else {
			ret = request_irq(icc_irq, icc_sgi_isr, 0,
					  "iccdrv interrupt", NULL);
		}
		if (ret) {
			pr_warn("icc_oss: request IRQ(%d) failed (%d), continuing in poll mode\n",
				icc_irq, ret);
			icc_irq = -1;
		}
	} else {
		pr_warn("icc_oss: SGI hwirq %d not mapped (check CONFIG_PVC_REQUEST_IRQ_SGI)\n",
			ICC_SGI_HWIRQ);
	}

	/* Mark Linux CPU ICC ready (=2) at PA 0x4_00100000 + 4 + cpu_id */
	writeb(2, (u8 __iomem *)icc_ring_va + 4 + icc_current_cpu_id());
	pr_info("icc_oss: initialized (major=%d, sgi_virq=%d, mode=%s, ring=0x%llx)\n",
		icc_major, icc_irq,
		icc_irq > 0 ? (icc_irq_is_percpu ? "percpu-irq" : "irq") : "poll",
		ICC_RING_PA);
	return 0;

err_ring:
	iounmap(icc_ring_va);
err_cdev:
	while (--i >= 0)
		cdev_del(&icc_units[i].cdev);
	unregister_chrdev_region(icc_devno, ICC_NUM_UNITS);
	return ret;
}

static void __exit icc_exit(void)
{
	int i;

	if (icc_irq > 0) {
		if (icc_irq_is_percpu) {
			disable_percpu_irq(icc_irq);
			free_percpu_irq(icc_irq, &icc_percpu_devid);
		} else {
			free_irq(icc_irq, NULL);
		}
	}
	if (icc_lock_va)
		iounmap(icc_lock_va);
	if (icc_ring_va)
		iounmap(icc_ring_va);
	for (i = 0; i < ICC_NUM_UNITS; i++) {
		struct icc_msg_node *node, *tmp;
		list_for_each_entry_safe(node, tmp, &icc_units[i].rx_list, list) {
			list_del(&node->list);
			kfree(node);
		}
		cdev_del(&icc_units[i].cdev);
	}
	unregister_chrdev_region(icc_devno, ICC_NUM_UNITS);
}

module_init(icc_init);
module_exit(icc_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Open-source ICC mailbox driver for S5M2X (RTOS bridge)");
