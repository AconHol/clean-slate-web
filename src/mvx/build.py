import sys,subprocess
from pathlib import Path
root=Path(__file__).resolve().parent
cmd=[sys.argv[1] if len(sys.argv)>1 else 'zig','cc','-target','wasm32-freestanding','-fno-exceptions','-fno-rtti','-nostdlib','-fno-strict-aliasing','-ffp-contract=off','-mbulk-memory','-msimd128','-std=c++17','-Wl,--no-entry','-Wl,--export-memory','-Wl,-z,stack-size=262144','-Wno-unused-label','-Wno-implicit-const-int-float-conversion','-Wno-tautological-constant-out-of-range-compare','-Wno-constant-conversion','-Wno-shift-count-overflow','-O3','-s','machines.cpp','-o','mvx.wasm']
subprocess.run(cmd,cwd=root,check=True)
print('wasm',(root/'mvx.wasm').stat().st_size)
