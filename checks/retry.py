"""Create a separate fault-injection page to exercise precision recovery in three textures."""
import sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
import pack
normal=pack.read
def read(file):
 s=normal(file)
 if file=='load.js':
  src='let a=gen.read(cache[i],w,h);'
  assert src in s
  s=s.replace(src,src+'if([106,109,131].includes(i))a[0]^=1;')
 return s
pack.read=read
pack.pack(Path('retry.html'))

