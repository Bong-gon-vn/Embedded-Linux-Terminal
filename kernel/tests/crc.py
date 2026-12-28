#!/usr/bin/env python3
"""Compare every basic modversion in an ARM64 module to a specific Module.symvers."""
from pathlib import Path
from struct import unpack_from
import sys

def check(ok, s):
    if not ok: raise SystemExit("FAIL " + s)

def versions(ko):
    d = Path(ko).read_bytes()
    check(d[:6]==b'\x7fELF\x02\x01' and unpack_from('<HH',d,16)==(1,183),'required AArch64 ET_REL')
    start, = unpack_from('<Q', d, 40)
    sz,n,idx=unpack_from('<HHH', d,58)
    check(sz==64 and 0 < idx < n and start+n*sz<=len(d),'section table')
    def section(i):
        name, = unpack_from('<I',d,start+i*sz)
        off,size=unpack_from('<QQ',d,start+i*sz+24)
        return name,d[off:off+size]
    names=section(idx)[1]
    for i in range(n):
        key, data=section(i)
        if names[key:].split(b'\0',1)[0] == b'__versions':
            check(len(data)>0 and len(data)%64==0, 'version table size')
            for j in range(0,len(data),64):
                yield data[j+8:j+64].split(b'\0',1)[0].decode('ascii'),unpack_from('<Q',data,j)[0]
            return
    raise SystemExit("FAIL expected basic __versions (Pi 6.18.65 with MODVERSIONS)")
if __name__=='__main__':
    symvers,ko=sys.argv[1:]
    symbols={s[1]:int(s[0],16) for s in map(str.split,Path(symvers).read_text().splitlines()) if s}
    v=list(versions(ko))
    missing=[s for s,c in v if c!=symbols.get(s)]
    check(not missing,'symbol/CRC mismatch '+', '.join(missing))
    print("PASS",len(v),"versioned symbols",Path(ko).name)
