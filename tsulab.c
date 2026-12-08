#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/timekeeping.h>
#include <linux/cpumask.h>
#include <linux/atomic.h>
#include <linux/version.h>

#define PROC_NAME "tsulab"

static struct proc_dir_entry *tsulab_entry;

static atomic_t open_count = ATOMIC_INIT(0);

static int tsulab_show(struct seq_file *m, void *v)
{
    unsigned long up = (unsigned long)ktime_get_boottime_seconds();

    unsigned long days    = up / 86400;
    unsigned long hours   = (up % 86400) / 3600;
    unsigned long minutes = (up % 3600) / 60;
    unsigned long seconds = up % 60;

    seq_printf(m, "Uptime: %lu s (%lu d %02lu:%02lu:%02lu)\n",
               up, days, hours, minutes, seconds);
    seq_printf(m, "Online CPUs: %u\n", num_online_cpus());
    seq_printf(m, "Opens of this file: %d\n", atomic_read(&open_count));
    return 0;
}

static int tsulab_open(struct inode *inode, struct file *file)
{
    atomic_inc(&open_count);
    return single_open(file, tsulab_show, NULL);
}

#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 6, 0)
static const struct proc_ops tsulab_ops = {
    .proc_open    = tsulab_open,
    .proc_read    = seq_read,
    .proc_lseek   = seq_lseek,
    .proc_release = single_release,
};
#else
static const struct file_operations tsulab_ops = {
    .owner   = THIS_MODULE,
    .open    = tsulab_open,
    .read    = seq_read,
    .llseek  = seq_lseek,
    .release = single_release,
};
#endif

static int __init tsulab_init(void)
{
    tsulab_entry = proc_create(PROC_NAME, 0444, NULL, &tsulab_ops);
    if (!tsulab_entry) {
        pr_err("cannot create /proc/%s\n", PROC_NAME);
        return -ENOMEM;
    }
    pr_info("Welcome to the Tomsk State University\n");
    return 0;
}

static void __exit tsulab_exit(void)
{
    proc_remove(tsulab_entry);
    pr_info("Tomsk State University forever!\n");
}

module_init(tsulab_init);
module_exit(tsulab_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Student");
MODULE_DESCRIPTION("os/lab3: /proc/tsulab with uptime and CPU count");