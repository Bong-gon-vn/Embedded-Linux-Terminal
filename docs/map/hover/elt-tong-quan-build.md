# Build kernel và overlay

Dùng Kbuild để tạo kernel ARM64 và dùng DTC để biên dịch hai Device Tree overlay.

`kernel/build/m3.sh:155–157`

```bash
        target_dt=dtbs
        if [[ $mode == trial ]]; then target_dt="broadcom/$dt"; fi
        km Image modules "$target_dt" 2>&1 | tee "$out/build.log"
```

`kernel/tests/overlay.sh:10`

```bash
    dtc -@ -I dts -O dtb -o "project-$dev.dtbo" "$here/../overlays/project-$dev-overlay.dts"
```

## File liên quan

- `kernel/build/m3.sh:157`
- `kernel/tests/overlay.sh:10`
- `kernel/build/driver.sh:26`
