# GPIO của sáu nút

GPIO17 là UP, bit 0. Overlay cấu hình input có pull-up, active-low nên nhấn kéo mức xuống thấp.

`kernel/overlays/project-buttons-overlay.dts:10–14`

```dts
            elt_keys: elt-buttons-pins {
                brcm,pins = <17 27 22 23 24 25>;
                brcm,function = <0>;
                brcm,pull = <2>;
            };
```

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
