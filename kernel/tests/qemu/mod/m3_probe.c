// SPDX-License-Identifier: GPL-2.0-only
/* Smoke test of a matching external build. No hardware operations. */
#include <linux/init.h>
#include <linux/module.h>
static int __init m3_probe_start(void)
{
    pr_info("m3_probe: loaded\n");
    return 0;
}
static void __exit m3_probe_stop(void)
{
    pr_info("m3_probe: unloaded\n");
}
module_init(m3_probe_start);
module_exit(m3_probe_stop);
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("ELT M3 ABI smoke test");
