"""Stage driver inputs only, excluding stale binary products and external symlinks."""
from pathlib import Path
import shutil
import sys
src, dest=map(Path,sys.argv[1:])
if not src.is_dir() or (dest.exists() and any(dest.iterdir())):
    sys.exit('Need source and a new or empty staging directory')
for path in sorted(src.rglob('*')):
    rel=path.relative_to(src)
    if any(x.startswith('.') for x in rel.parts): continue
    if path.is_symlink(): sys.exit('Refusing driver symlink '+str(path))
    if path.is_file() and (path.name in ('Makefile','Kbuild','Kbuild.builtin','Kconfig') or
            path.suffix in ('.c','.h','.inc','.S','.mk')) and not path.name.endswith('.mod.c'):
        (dest/rel).parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(path,dest/rel)
