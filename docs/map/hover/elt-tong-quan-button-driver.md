# Driver nút

Mã M1 trong artifacts bắt GPIO theo overlay và tạo thiết bị cho app đọc.

`artifacts/2026-12-23-m2-integration/M1/source/drivers/buttons/button_driver.c:175–177`

```c
 b->misc.minor = MISC_DYNAMIC_MINOR; b->misc.name = "project_buttons";
 b->misc.fops = &fops; b->misc.parent = &pdev->dev; b->misc.mode = 0660;
 ret = misc_register(&b->misc);
```

`artifacts/2026-12-23-m2-integration/M1/source/drivers/buttons/button_driver.c:195–201`

```c
static const struct of_device_id matches[] = {{.compatible = "elt,buttons"}, {}};
MODULE_DEVICE_TABLE(of, matches);
static struct platform_driver elt_buttons_driver = {
 .probe = buttons_probe, .remove = buttons_remove,
 .driver = {.name = "project_buttons", .of_match_table = matches},
};
module_platform_driver(elt_buttons_driver);
```

## File liên quan

- `application/platform/pi/pi_main.c:10`
- `kernel/overlays/project-buttons-overlay.dts:20`
- `kernel/build/m3.sh:95`
