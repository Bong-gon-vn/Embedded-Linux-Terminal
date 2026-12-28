# Linux procfs

Cung cấp số liệu CPU qua `/proc/stat` và số liệu RAM qua `/proc/meminfo`.

`application/apps/system_monitor.c:6`

```c
FILE*f=fopen("/proc/meminfo","r");
```

`application/apps/system_monitor.c:6`

```c
f=fopen("/proc/stat","r");
```

## File liên quan

- `application/apps/system_monitor.c:6`
