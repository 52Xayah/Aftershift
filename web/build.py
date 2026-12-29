"""Build a self-contained offline preview using Zig 0.13."""
import pathlib, subprocess, base64, sys
root = pathlib.Path(__file__).resolve().parent
subprocess.run([sys.argv[1] if len(sys.argv)>1 else 'zig','c++','-target','wasm32-freestanding',
    '-std=c++17','-nostdlib','-fno-exceptions','-fno-rtti','-O3','-Wl,--no-entry',
    'bridge.cpp','-o','race.wasm'],cwd=root,check=True)
data=base64.b64encode((root/'race.wasm').read_bytes()).decode()
(root.parent/'index.html').write_text((root/'shell.html').read_text(encoding='utf8').replace('@WASM@',data), encoding='utf8')

