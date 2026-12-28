# `buttons_probe()` gắn GPIO và đăng ký callback

Task kernel đọc mức ban đầu, đăng ký ngắt hai cạnh, đặt lịch đọc lại để bù lúc khởi tạo và đăng ký `/dev/project_buttons`. Mã M1 nằm ở `artifacts/` trong workspace, ngoài repo.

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

`artifacts/2026-12-23-m2-integration/M1/source/drivers/buttons/button_driver.c:158–169`

```c
 kref_init(&b->ref); spin_lock_init(&b->lock); init_waitqueue_head(&b->wait);
 for (i=0; i<NKEYS; i++) {
  struct button_key *k = &b->keys[i];
  k->owner = b; k->bit = i; INIT_DELAYED_WORK(&k->work, debounce);
  k->gpio = devm_gpiod_get(&pdev->dev, names[i], GPIOD_IN);
  if (IS_ERR(k->gpio)) { ret = PTR_ERR(k->gpio); goto fail; }
  v = gpiod_get_value_cansleep(k->gpio);
  if (v < 0) { ret = v; goto fail; }
  sample(k, v);
  k->irq = gpiod_to_irq(k->gpio);
  if (k->irq < 0) { ret = k->irq; goto fail; }
  ret = request_irq(k->irq, button_irq, IRQF_TRIGGER_RISING | IRQF_TRIGGER_FALLING, "project_buttons", k);
```

`artifacts/2026-12-23-m2-integration/M1/source/drivers/buttons/button_driver.c:171–177`

```c
  k->registered = true;
  /* Resample after IRQ registration to cover the setup window. */
  mod_delayed_work(system_wq, &k->work, msecs_to_jiffies(DEBOUNCE_MS));
 }
 b->misc.minor = MISC_DYNAMIC_MINOR; b->misc.name = "project_buttons";
 b->misc.fops = &fops; b->misc.parent = &pdev->dev; b->misc.mode = 0660;
 ret = misc_register(&b->misc);
```
