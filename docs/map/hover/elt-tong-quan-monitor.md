# System Monitor

Đọc dữ liệu CPU và RAM trên Pi để hiển thị số liệu.

`application/apps/system_monitor.c:6`

```c
FILE*f=fopen("/proc/meminfo","r");
```

`application/apps/system_monitor.c:6`

```c
f=fopen("/proc/stat","r");
```

## File liên quan

- `application/apps/system_monitor.c:4`
- `application/core/app.c:373`
