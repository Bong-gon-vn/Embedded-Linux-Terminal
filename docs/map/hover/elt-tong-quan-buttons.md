# Sáu nút nhấn

Device Tree khai báo sáu đường GPIO active-low có pull-up.

`kernel/overlays/project-buttons-overlay.dts:20–29`

```dts
            project-buttons {
                compatible = "elt,buttons";
                pinctrl-names = "default";
                pinctrl-0 = <&elt_keys>;
                up-gpios     = <&gpio 17 1>;
                down-gpios   = <&gpio 27 1>;
                left-gpios   = <&gpio 22 1>;
                right-gpios  = <&gpio 23 1>;
                select-gpios = <&gpio 24 1>;
                return-gpios = <&gpio 25 1>;
```

## File liên quan

- `kernel/overlays/project-buttons-overlay.dts:10`
- `kernel/overlays/project-buttons-overlay.dts:24`
