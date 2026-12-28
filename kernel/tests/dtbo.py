#!/usr/bin/env python3
"""Inspect Pi 4B FDT and verify ELT overlay fixups without third-party Python modules.
Checks the two exact ELT schemas only. Also run overlay.sh with libfdt on the host."""
from pathlib import Path
import struct
import sys

def check(cond, name):
    if not cond:
        raise SystemExit("FAIL " + name)

def tree(path):
    data = Path(path).read_bytes()
    magic, size, i, strings, _, _, _, _, ns, nd = struct.unpack_from(">10I", data)
    check(magic == 0xd00dfeed and size == len(data) and strings + ns <= size and i + nd <= size, "FDT header")
    end = i + nd
    result, stack = {}, []
    while i < end:
        tag, = struct.unpack_from(">I", data, i)
        i += 4
        if tag == 1:
            j = data.index(0, i, end)
            stack.append(data[i:j].decode())
            i = (j + 4) & ~3
            node = "/".join(stack) or "/"
            check(node not in result, "duplicate "+node)
            result[node] = {}
        elif tag == 2:
            stack.pop()
        elif tag == 3:
            n, off = struct.unpack_from(">II", data, i)
            i += 8
            start = strings + off
            key = data[start:data.index(0, start, strings+ns)].decode()
            props = result["/".join(stack) or "/"]
            check(key not in props and i+n <= end, key)
            props[key] = data[i:i+n]
            i = (i+n+3) & ~3
        elif tag == 9:
            check(not stack, "unclosed node")
            return result
        else:
            check(tag == 4, "unexpected token")
    raise ValueError("truncated FDT")

def cells(*args):
    return struct.pack(">%dI" % len(args), *args)

def strings(value):
    return value.rstrip(b"\0").decode().split("\0")

def run(base, buttons, lcd):
    t = tree(base)
    check("raspberrypi,4-model-b" in strings(t["/"]["compatible"]), "board")
    paths = {k:strings(t["/__symbols__"][k])[0] for k in ("gpio", "spi0", "spidev0")}
    gpio = t[paths["gpio"]]["phandle"]
    spi = paths["spi0"]
    check(paths["spidev0"].startswith(spi + "/") and t[paths["spidev0"]]["reg"] == cells(0), "spidev0 location")
    check(t[spi]["cs-gpios"][:12] == gpio+cells(8,1), "CE0")
    for overlay in (buttons,lcd):
        o = tree(overlay)
        for sym, refs in o["/__fixups__"].items():
            for fix in strings(refs):
                node,key,pos = fix.rsplit(":",2)
                check(pos == "0" and o[node][key][:4] == cells(0xffffffff), fix)
                o[node][key] = t[paths[sym]]["phandle"] + o[node][key][4:]
        if overlay == buttons:
            check(o["/fragment@0"]["target"] == gpio and o["/fragment@1"]["target-path"] == b"/\0","GPIO target")
            group = o["/fragment@0/__overlay__/elt-buttons-pins"]
            b = o["/fragment@1/__overlay__/project-buttons"]
            check(b["compatible"] == b"elt,buttons\0" and b["pinctrl-0"] == group["phandle"],"button binding")
            check(o["/__local_fixups__/fragment@1/__overlay__/project-buttons"]["pinctrl-0"] == cells(0),"local fixup")
            pins = (17,27,22,23,24,25)
            check(group["brcm,pins"] == cells(*pins) and group["brcm,function"] == cells(0) and group["brcm,pull"] == cells(2),"pin group")
            for name,pin in zip("up down left right select return".split(), pins):
                check(b[name+"-gpios"] == gpio+cells(pin,1),name)
            print("PASS M1 buttons, pull-up, active-low and fixups")
        else:
            for n,sym in enumerate(("spi0","spidev0","spi0")):
                check(o["/fragment@%d"%n]["target"] == t[paths[sym]]["phandle"],sym)
            check(o["/fragment@0/__overlay__"]["status"] == b"okay\0" and o["/fragment@1/__overlay__"]["status"] == b"disabled\0","SPI owner")
            panel=o["/fragment@2/__overlay__/lcd@0"]
            check(panel["compatible"] == b"elt,st7789\0" and panel["spi-cpol"] == panel["spi-cpha"] == b"","ST7789 mode")
            for key,val in zip("reg spi-max-frequency width height x-offset y-offset madctl".split(),(0,10000000,320,240,0,0,96)):
                check(panel[key] == cells(val),key)
            for key,pin,flag in (("dc",5,0),("reset",6,1),("backlight",12,0)):
                check(panel[key+"-gpios"] == gpio+cells(pin,flag),key)
            check(len(set(pins+(5,6,12,7,8,9,10,11))) == 14, "pin collision")
            print("PASS M4 SPI0 CE0, mode 3, 10 MHz, DC5 RST6 BL12, 320x240, MADCTL 0x60")
    print("PASS static DTBO checks only. Run overlay.sh and verify live pinmux separately.")
if __name__ == "__main__":
    run(*sys.argv[1:])
