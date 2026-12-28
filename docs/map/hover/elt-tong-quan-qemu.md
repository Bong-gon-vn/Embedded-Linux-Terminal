# Boot smoke test

Boot kernel với chương trình `/init` tối giản để kiểm tra khởi động và thử nạp module nếu được cấp.

`kernel/tests/qemu/boot-smoke.sh:41–45`

```bash
qemu-system-aarch64 --version | head -1
timeout 75s qemu-system-aarch64 "${opts[@]}" -display none -serial stdio -monitor none -nic none \
    -kernel "$image" -initrd initramfs.cpio.gz -append "$serial rdinit=/init panic=1 loglevel=7" -no-reboot > "$log" 2>&1 || rc=$?
tail -18 "$log"
grep -Fq 'M3: PASS' "$log" || { echo "Failed QEMU boot (rc=${rc:-0})"; exit 1; }
```

## File liên quan

- `kernel/tests/qemu/boot-smoke.sh:11`
- `kernel/tests/qemu/boot-smoke.sh:35`
- `kernel/tests/qemu/init.c:30`
- `kernel/tests/qemu/mod/m3_probe.c:14`
