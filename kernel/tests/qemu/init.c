// M3 test init for disposable QEMU initramfs only. Not for installation.
#define _GNU_SOURCE
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mount.h>
#include <sys/reboot.h>
#include <sys/syscall.h>
#include <sys/utsname.h>
#include <sys/stat.h>
static int dt_match(const char *path, const char *value) {
    char buf[128] = {0};
    int fd = open(path, O_RDONLY);
    if (fd < 0) return 0;
    ssize_t len = read(fd, buf, sizeof(buf)-1);
    close(fd);
    return len > 0 && !strcmp(buf, value);
}
static _Noreturn void end(int ok) {
    dprintf(STDOUT_FILENO, "M3: %s\n", ok ? "PASS" : "FAIL");
    fflush(stdout);
    /* Let the serial console drain printk before QEMU powers down. */
    usleep(500000);
    reboot(RB_POWER_OFF);
    for (;;) pause();
}
static _Noreturn void fail(char *name) { perror(name); end(0); }
int main(void) {
    if (getpid()!=1) return 2;
    int logfd=open("/dev/kmsg",O_WRONLY);
    if(logfd>=0){
        dup2(logfd, STDOUT_FILENO);
        dup2(logfd, STDERR_FILENO);
    }
    setbuf(stdout, NULL);
    struct utsname u;
    if (uname(&u)) fail("uname");
    printf("M3: kernel=%s machine=%s\n", u.release, u.machine);
    if (strcmp(u.machine,"aarch64") || strcmp(u.release, EXPECT_RELEASE)) end(0);
    mkdir("/proc",0555);
    if (mount("proc","/proc","proc",0,NULL)) fail("proc");
    mkdir("/sys",0555);
    if (mount("sysfs","/sys","sysfs",0,NULL)) fail("sysfs");
    char model[192]={0};
    int fd=open("/proc/device-tree/model",O_RDONLY);
    if(fd>=0){ if(read(fd,model,sizeof(model)-1)>0) printf("M3: model=%s\n",model); close(fd); }
    if (!access("/expect-dt",F_OK)) {
        if (!dt_match("/proc/device-tree/project-buttons/compatible","elt,buttons") ||
            !dt_match("/proc/device-tree/soc/spi@7e204000/lcd@0/compatible","elt,st7789")) {
            dprintf(STDOUT_FILENO, "M3: missing DT nodes\n"); end(0);
        }
        dprintf(STDOUT_FILENO, "M3: both device tree nodes visible\n");
    }
    if (!access("/incompatible.ko",R_OK)) {
        fd=open("/incompatible.ko",O_RDONLY);
        if (fd<0) fail("open incompatible");
        if (syscall(SYS_finit_module,fd,"",0) != -1 || errno != ENOEXEC) {
            dprintf(STDOUT_FILENO, "M3: unexpected result for incompatible module\n"); end(0);
        }
        close(fd);
        dprintf(STDOUT_FILENO, "M3: incompatible module rejected (ENOEXEC)\n");
    }
    if (!access("/button_driver.ko",R_OK)) {
        const char *drivers[] = {"button_driver", "project_lcd"};
        char path[128];
        for (int i=0; i<2; i++) {
            snprintf(path, sizeof path, "/%s.ko", drivers[i]);
            fd=open(path,O_RDONLY);
            if (fd<0 || syscall(SYS_finit_module,fd,"",0)) fail("load driver");
            close(fd);
            snprintf(path, sizeof path, "/sys/module/%s", drivers[i]);
            if (access(path,F_OK)) fail("sysfs driver");
            dprintf(STDOUT_FILENO,"M3: registered %s\n",drivers[i]);
        }
        for (int i=1; i>=0; i--) {
            if (syscall(SYS_delete_module,drivers[i],O_NONBLOCK)) fail("unload driver");
            dprintf(STDOUT_FILENO,"M3: unloaded %s\n",drivers[i]);
        }
        end(1);
    }
    if (access("/m3_probe.ko", R_OK)==0) {
        fd=open("/m3_probe.ko",O_RDONLY);
        if (fd<0 || syscall(SYS_finit_module,fd,"",0)) fail("finit_module");
        close(fd);
        if (access("/sys/module/m3_probe",F_OK)) fail("sysfs module");
        dprintf(STDOUT_FILENO, "M3: external module loaded\n");
        if (syscall(SYS_delete_module,"m3_probe",O_NONBLOCK)) fail("delete_module");
        dprintf(STDOUT_FILENO, "M3: external module unloaded\n");
    } else dprintf(STDOUT_FILENO, "M3: no module supplied, boot only\n");
    end(1);
}
