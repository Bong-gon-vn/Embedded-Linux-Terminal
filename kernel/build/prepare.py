#!/usr/bin/env python3
"""Prepare a private copy of buttons and LCD code for Kbuild, without editing incoming files."""
from pathlib import Path
import subprocess as sp
import re, sys
if len(sys.argv)!=4: sys.exit("Usage: prepare.py BUTTONS_DIR ST7789_DIR NEW_ROOT")
out=Path(sys.argv[3])
out.mkdir(parents=True,exist_ok=False)
for dev,src,compat in zip(('buttons','st7789'),sys.argv[1:3],('elt,buttons','elt,st7789')):
    d=out/'drivers'/dev
    sp.run([sys.executable,Path(__file__).with_name('copy-driver.py'),src,d],check=True)
    sources=sorted(d.rglob('*.c'))
    if not sources: sys.exit('Missing C sources for '+dev+'. Cannot reuse the stock .ko.')
    if not any(compat in f.read_text() for f in sources+list(d.rglob('*.h'))): sys.exit('Check OF compatible '+compat)
    kb=d/'Kbuild'
    if not kb.exists():
        makefile=d/'Makefile'
        if makefile.exists() and re.search(r'(?m)^\s*obj-m\s*[:+]?=',makefile.read_text()):
            # Kbuild will read the supplied Makefile.
            kb=makefile
        elif len(sources)==1 and sources[0].parent==d and re.fullmatch('[a-zA-Z0-9_-]+',sources[0].stem):
            kb.write_text('obj-m += '+sources[0].stem+'.o\n')
        else: sys.exit('Need Kbuild/Makefile for '+dev)
    builtin=d/'Kbuild.builtin'
    if not builtin.exists():
        rules=kb.read_text()
        targets=re.findall(r'(?m)^\s*obj-m\s*[:+]?=\s*([\w-]+\.o)\s*(?:#.*)?$',rules)
        if len(targets)!=1 or len(sources)!=1 or targets[0]!=sources[0].stem+'.o' or sources[0].parent!=d or re.search(r'(?m)^\s*(?:ccflags|CFLAGS|EXTRA_CFLAGS|include\s|subdir-ccflags)',rules):
            sys.exit('Provide Kbuild.builtin with obj-y and any per-driver flags for '+dev)
        builtin.write_text('obj-y += '+targets[0]+'\n')
    print(dev, '->', d, 'C files',len(sources))
