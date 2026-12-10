/*
 * b2bwatch2 —— 记录指定物理区间的「写」访问，并解出源寄存器值。
 *
 * 用法：
 *   -plugin /path/b2bwatch2.so,lo=0x16200000,hi=0x16240000,max=20000
 *
 * 输出（stderr）：
 *   B2BW <seq> cpu=<c> pa=0x... pc=0x... file=0x... sz=<n> rt=<r> val=0x...
 *   （rt=99 表示未能解码出源寄存器）
 */
#include <glib.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <qemu-plugin.h>

QEMU_PLUGIN_EXPORT int qemu_plugin_version = QEMU_PLUGIN_VERSION;

static uint64_t watch_lo, watch_hi, seq, max_lines = 20000;
static GMutex lock;
static GArray *regs_by_cpu[16]; /* 每 CPU 的寄存器描述表 */
static int have_regs[16];

typedef struct {
    uint64_t pc;
    uint32_t insn;
    int rt;      /* -1 未知 */
    int rt2;     /* store pair 的第二寄存器，-1 无 */
    int sz;      /* 单次写的字节数 */
} Site;

static void vcpu_init(unsigned long vcpu, unsigned int cpu)
{
    GArray *r = qemu_plugin_get_registers();

    if (cpu >= 16) {
        return;
    }
    g_mutex_lock(&lock);
    regs_by_cpu[cpu] = r;
    have_regs[cpu] = (r && r->len > 0);
    g_mutex_unlock(&lock);
}

/* 解 AArch64 store 指令，返回源寄存器号（-1 失败） */
static void decode_site(Site *s)
{
    uint32_t w = s->insn;
    int opc, size;

    s->rt = -1;
    s->rt2 = -1;
    s->sz = 4;

    size = (w >> 30) & 3;

    /* load/store pair: 0010 1000 ... */
    if ((w & 0x3A000000) == 0x28000000) {
        int L = (w >> 22) & 1;
        if (L) {
            return;
        }
        s->rt = w & 0x1F;
        s->rt2 = (w >> 10) & 0x1F;
        s->sz = (size == 0) ? 4 : 8;
        return;
    }
    /* 其它 store 形态：bits[29:27]=111, bit26=0(V=0) */
    if ((w & 0x3B000000) == 0x39000000) {          /* unsigned imm */
        opc = (w >> 22) & 3;
        if (opc != 0) {
            return;
        }
        s->rt = w & 0x1F;
        s->sz = (size == 0) ? 1 : (size == 1) ? 2 : (size == 2) ? 4 : 8;
        return;
    }
    if ((w & 0x3B200C00) == 0x38000000) {          /* unscaled / pre / post */
        opc = (w >> 22) & 3;
        if (opc != 0) {
            return;
        }
        s->rt = w & 0x1F;
        s->sz = (size == 0) ? 1 : (size == 1) ? 2 : (size == 2) ? 4 : 8;
        return;
    }
    if ((w & 0x3B200C00) == 0x38200800) {          /* register offset */
        opc = (w >> 22) & 3;
        if (opc != 0) {
            return;
        }
        s->rt = w & 0x1F;
        s->sz = (size == 0) ? 1 : (size == 1) ? 2 : (size == 2) ? 4 : 8;
        return;
    }
}

static gboolean read_reg_by_num(unsigned cpu, int num, uint64_t *out)
{
    GArray *regs;

    if (cpu >= 16 || !have_regs[cpu] || num < 0 || num > 30) {
        return FALSE;
    }
    regs = regs_by_cpu[cpu];
    for (guint i = 0; i < regs->len; i++) {
        qemu_plugin_reg_descriptor *d = &g_array_index(regs, qemu_plugin_reg_descriptor, i);
        char want[8];
        GByteArray *b;

        if (!d->name) {
            continue;
        }
        g_snprintf(want, sizeof(want), "x%d", num);
        if (strcmp(d->name, want) != 0) {
            continue;
        }
        b = g_byte_array_sized_new(8);
        g_byte_array_set_size(b, 8);
        if (qemu_plugin_read_register(d->handle, b) > 0 && b->len >= 8) {
            memcpy(out, b->data, 8);
            g_byte_array_free(b, TRUE);
            return TRUE;
        }
        g_byte_array_free(b, TRUE);
        return FALSE;
    }
    return FALSE;
}

static void on_mem(unsigned cpu, qemu_plugin_meminfo_t info, uint64_t va,
                   void *opaque)
{
    Site *s = opaque;
    struct qemu_plugin_hwaddr *hw;
    uint64_t pa, v1 = 0, v2 = 0;
    unsigned shift;
    bool g1 = false, g2 = false;
    uint64_t mask;

    if (!qemu_plugin_mem_is_store(info)) {
        return;
    }
    hw = qemu_plugin_get_hwaddr(info, va);
    if (!hw) {
        return;
    }
    pa = qemu_plugin_hwaddr_phys_addr(hw);
    if (pa < watch_lo || pa >= watch_hi) {
        return;
    }
    shift = qemu_plugin_mem_size_shift(info);
    if (shift > 3) {
        shift = 3;
    }

    g_mutex_lock(&lock);
    g1 = read_reg_by_num(cpu, s->rt, &v1);
    if (s->rt2 >= 0) {
        g2 = read_reg_by_num(cpu, s->rt2, &v2);
    }
    seq++;
    if (seq <= max_lines) {
        mask = (1ULL << (8u << shift)) - 1;
        if (g1) {
            v1 &= mask;
        }
        if (g2) {
            v2 &= mask;
        }
        if (s->rt2 >= 0) {
            fprintf(stderr,
                    "B2BW %" PRIu64 " cpu=%u pa=0x%" PRIx64 " pc=0x%" PRIx64
                    " sz=%u rt=%d val=%s0x%" PRIx64 " rt2=%d val2=%s0x%" PRIx64 "\n",
                    seq, cpu, pa, s->pc, 1u << shift, s->rt, g1 ? "" : "?", v1,
                    s->rt2, g2 ? "" : "?", v2);
        } else {
            fprintf(stderr,
                    "B2BW %" PRIu64 " cpu=%u pa=0x%" PRIx64 " pc=0x%" PRIx64
                    " sz=%u rt=%d val=%s0x%" PRIx64 "\n",
                    seq, cpu, pa, s->pc, 1u << shift, s->rt, g1 ? "" : "?", v1);
        }
    }
    g_mutex_unlock(&lock);
}

static void tb_trans(qemu_plugin_id_t id, struct qemu_plugin_tb *tb)
{
    size_t n = qemu_plugin_tb_n_insns(tb);

    for (size_t i = 0; i < n; i++) {
        struct qemu_plugin_insn *insn = qemu_plugin_tb_get_insn(tb, i);
        Site *s;
        uint8_t buf[4] = {0, 0, 0, 0};
        size_t got;

        s = g_new0(Site, 1);
        s->pc = qemu_plugin_insn_vaddr(insn);
        got = qemu_plugin_insn_data(insn, buf, 4);
        if (got != 4) {
            g_free(s);
            continue;
        }
        s->insn = (uint32_t)buf[0] | ((uint32_t)buf[1] << 8) |
                  ((uint32_t)buf[2] << 16) | ((uint32_t)buf[3] << 24);
        decode_site(s);
        if (s->rt < 0) {
            g_free(s);
            continue;
        }
        qemu_plugin_register_vcpu_mem_cb(insn, on_mem,
                                         QEMU_PLUGIN_CB_R_REGS,
                                         QEMU_PLUGIN_MEM_W, s);
    }
}

static void atexit_cb(qemu_plugin_id_t id, void *udata)
{
    fprintf(stderr, "b2bwatch2: 写记录=%" PRIu64 " 窗口 0x%" PRIx64 "..0x%" PRIx64
            " regs=%s\n", seq, watch_lo, watch_hi, have_regs[3] ? "ok" : "none");
}

QEMU_PLUGIN_EXPORT int qemu_plugin_install(qemu_plugin_id_t id,
                                           const qemu_info_t *info,
                                           int argc, char **argv)
{
    for (int i = 0; i < argc; i++) {
        if (!strncmp(argv[i], "lo=", 3)) {
            watch_lo = strtoull(argv[i] + 3, NULL, 0);
        } else if (!strncmp(argv[i], "hi=", 3)) {
            watch_hi = strtoull(argv[i] + 3, NULL, 0);
        } else if (!strncmp(argv[i], "max=", 4)) {
            max_lines = strtoull(argv[i] + 4, NULL, 0);
        }
    }
    if (!watch_lo || !watch_hi || watch_hi <= watch_lo) {
        fprintf(stderr, "b2bwatch2: 需要 lo=/hi=（hi>lo）\n");
        return -1;
    }
    qemu_plugin_register_vcpu_init_cb(id, vcpu_init);
    qemu_plugin_register_vcpu_tb_trans_cb(id, tb_trans);
    qemu_plugin_register_atexit_cb(id, atexit_cb, NULL);
    fprintf(stderr, "b2bwatch2: 监视写 0x%" PRIx64 "..0x%" PRIx64 "\n",
            watch_lo, watch_hi);
    return 0;
}
