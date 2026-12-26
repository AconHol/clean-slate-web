from pathlib import Path
import subprocess,sys
root=Path(__file__).resolve().parent
zig=sys.argv[1] if len(sys.argv)>1 else 'zig'
def run(*args):subprocess.run([zig,'cc','-target','wasm32-wasi',*args],cwd=root,check=True)
run('-x','c++','-std=c++17','-Oz','-fno-exceptions','-fno-rtti','-ffp-contract=off','-fno-strict-aliasing','-fms-extensions','-fsigned-char','-Wno-address-of-temporary','-Wno-unused-value','-c','phoenix.cpp','-o','phoenix.o')
run('-mexec-model=reactor','-Wl,-z,stack-size=1048576','-s','phoenix.o','-o','phoenix.wasm')
(root/'phoenix.o').unlink()
