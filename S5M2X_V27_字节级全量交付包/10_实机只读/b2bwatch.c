/*
 * b2bwatch —— 记录指定物理地址区间的「写」访问（含 PC 与值），用于 B2B 写序。
 *
 * 用法：
 *   -plugin /path/b2bwatch.so,lo=0x16200000,hi=0x16240000,max=8000
 *
 * 输出（stderr，每行）：
 *   B2BW <seq> cpu=<c> pa=0x... pc=0x... sz=<n> val=0x...
 */
#include <glib.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <qemu-plugin.h>

QEMU_PLUGIN_EXPORT int qemu_plugin_version = QEMU_PLUGIN_VERSION;

static uint64_t watch_lo, watch_hi;
static uint64_t seq;
static uint64_t max_lines = 8000;
static GMutex lock;

static void on_mem(unsigned cpu, qemu_plugin_meminfo_t info, uint64_t va,
                   void *opaque)
{
    struct qemu_plugin_hwaddr *hw;
    uint64_t pa, value = 0;
    unsigned shift;
    bool got = false;
    GByteArray *buf;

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
    buf = g_byte_array_sized_new(8);
    g_byte_array_set_size(buf, 8);
    if (qemu_plugin_read_memory_vaddr(va, buf, 8)) {
        memcpy(&value, buf->data, 8);
        got = true;
    }
    g_byte_array_free(buf, TRUE);

    g_mutex_lock(&lock);
    seq++;
    if (seq <= max_lines) {
        fprintf(stderr,
                "B2BW %" PRIu64 " cpu=%u pa=0x%" PRIx64 " pc=0x%" PRIx64
                " sz=%u val=%s0x%" PRIx64 "\n",
                seq, cpu, pa, (uint64_t)(uintptr_t)opaque, 1u << shift,
                got ? "" : "?", value);
    }
    g_mutex_unlock(&lock);
}

static void tb_trans(qemu_plugin_id_t id, struct qemu_plugin_tb *tb)
{
    size_t n = qemu_plugin_tb_n_insns(tb);

    for (size_t i = 0; i < n; i++) {
        struct qemu_plugin_insn *insn = qemu_plugin_tb_get_insn(tb, i);
        uint64_t pc = qemu_plugin_insn_vaddr(insn);

        qemu_plugin_register_vcpu_mem_cb(insn, on_mem,
                                         QEMU_PLUGIN_CB_NO_REGS,
                                         QEMU_PLUGIN_MEM_W,
                                         (void *)(uintptr_t)pc);
    }
}

static void atexit_cb(qemu_plugin_id_t id, void *udata)
{
    fprintf(stderr, "b2bwatch: 写记录总数=%" PRIu64 " 窗口 0x%" PRIx64
            "..0x%" PRIx64 "\n", seq, watch_lo, watch_hi);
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
        fprintf(stderr, "b2bwatch: 需要 lo= 与 hi=（hi>lo）\n");
        return -1;
    }
    qemu_plugin_register_vcpu_tb_trans_cb(id, tb_trans);
    qemu_plugin_register_atexit_cb(id, atexit_cb, NULL);
    fprintf(stderr, "b2bwatch: 监视写 0x%" PRIx64 "..0x%" PRIx64 "\n",
            watch_lo, watch_hi);
    return 0;
}
