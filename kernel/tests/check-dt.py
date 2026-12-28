#!/usr/bin/env python3
"""Validate resolved trees independently of the DTS source."""
import subprocess as sp
import sys

file, selection = sys.argv[1:]

def check(ok, label):
    if not ok:
        sys.exit("FAIL " + label)

def read(*args):
    return sp.check_output(["fdtget", *args], text=True).strip()

def prop(node, key, default=None):
    flags = ["-d", default] if default is not None else []
    return read(*flags, file, node, key)

def cells(node, key):
    return list(map(int, read("-tu", file, node, key).split()))

def symbol(key):
    return prop("/__symbols__", key)

def live(node):
    return prop(node, "status", "okay") in ("ok", "okay")

check("raspberrypi,4-model-b" in prop("/", "compatible"), "model")
gpio, spi = symbol("gpio"), symbol("spi0")
ph, = cells(gpio, "phandle")
pins = []
buttons = "/project-buttons"
lcd = spi + "/lcd@0"
check(("project-buttons" in read("-l", file, "/").split()) == (selection != "lcd"), "buttons isolation")
check(("lcd@0" in read("-l", file, spi).split()) == (selection != "buttons"), "LCD isolation")
if selection != "lcd":
    check(prop(buttons, "compatible") == "elt,buttons" and live(buttons), "buttons")
    group = gpio + "/elt-buttons-pins"
    check(cells(buttons, "pinctrl-0") == cells(group, "phandle"), "pinctrl")
    check(prop(buttons, "pinctrl-names") == "default", "default state")
    check(cells(group, "brcm,function") == [0] and cells(group, "brcm,pull") == [2], "input/pull-up")
    for name in "up down left right select return".split():
        ctrl, pin, flags = cells(buttons, name + "-gpios")
        check((ctrl, flags) == (ph, 1), name)
        pins.append(pin)
    check(pins == [17, 27, 22, 23, 24, 25] == cells(group, "brcm,pins"), "BCM order")
if selection != "buttons":
    check(live(spi) and live(lcd) and prop(lcd, "compatible") == "elt,st7789", "SPI")
    check(not live(symbol("spidev0")), "spidev0")
    owners = [n for n in read("-l", file, spi).split() if live(spi+"/"+n)
              and "reg" in read("-p", file, spi+"/"+n).split() and cells(spi+"/"+n, "reg") == [0]]
    check(owners == ["lcd@0"], "CE0 ownership")
    check(cells(spi, "cs-gpios")[:3] == [ph, 8, 1], "CE0 GPIO")
    check(cells(lcd, "spi-max-frequency") == [10000000], "max clock")
    check({"spi-cpol", "spi-cpha"} <= set(read("-p", file, lcd).split()), "mode 3")
    bus, cs = symbol("spi0_pins"), symbol("spi0_cs_pins")
    check(live(bus) and live(cs), "SPI pin groups disabled")
    check(prop(spi, "pinctrl-names", "") == "default", "SPI default state")
    check("pinctrl-0" in read("-p", file, spi).split(), "SPI pinctrl-0 missing")
    bus_id, = cells(bus, "phandle")
    cs_id, = cells(cs, "phandle")
    refs = cells(spi, "pinctrl-0")
    check(bus_id != cs_id and sorted(refs) == sorted([bus_id, cs_id]), "SPI pinctrl-0 linkage")
    check(cells(bus, "brcm,pins") == [9,10,11] and cells(bus,"brcm,function") == [4], "SPI ALT0")
    check(cells(cs, "brcm,pins") == [8,7] and cells(cs,"brcm,function") == [1], "CS output")
    pins.extend([7,8,9,10,11])
    for key, val in (("width",320), ("height",240), ("x-offset",0), ("y-offset",0), ("madctl",96)):
        check(cells(lcd,key)==[val],key)
    for key, expected, polarity in [("dc-gpios", 5, 0), ("reset-gpios", 6, 1), ("backlight-gpios",12,0)]:
        ctrl, pin, flags = cells(lcd, key)
        check(pin not in pins, "GPIO collision " + str(pin))
        check((ctrl, pin, flags) == (ph, expected, polarity), key)
        pins.append(pin)
check(len(pins) == len(set(pins)), "GPIO collision")
print("PASS", selection, "BCM", *pins)
