import subprocess
import sys
from pathlib import Path
import re, tempfile

# Add support for includes without messing with the dumb dx11 syntax bs
def inline(shader: Path) -> str:
    return re.sub(r'^[ \t]*#include\s+"([^"]+)".*$',
                  lambda m: inline(shader.parent / m[1]) + "\n",
                  shader.read_text(), flags=re.M)

ROOT = Path(__file__).resolve().parent.parent
MINIFIER = ROOT / "ext" / "shader_minifier.exe"
SHADER_DIR = ROOT / "shaders"
OUT_DIR = ROOT / "inc" / "shaders"


def minify(shader: Path, header: Path) -> None:
    #result = subprocess.run(
    #    [str(MINIFIER), "--hlsl", "--format", "text",
    #    "--no-overloading",
    #    # "--no-renaming-list", "vs_main,ps_main,cs_main",
    #    "--no-renaming",
    #    "--no-remove-unused",
    #     "-o", "-", str(shader)],
    #    capture_output=True,
    #    text=True,
    #)
    #if result.returncode != 0:
    #    sys.stderr.write(result.stderr)
    #    raise SystemExit(f"shader_minifier failed on {shader}")
    name = f"g_{shader.stem}_src"
    source = shader.read_text()
    header.write_text(
        f'#pragma once\nstatic const char {name}[] = R"SMOL({source})SMOL";\n',
        newline="\n",
    )


def main() -> None:
    OUT_DIR.mkdir(parents=True, exist_ok=True)
    for shader in SHADER_DIR.rglob("*.hlsl"):
        header = OUT_DIR / f"{shader.stem}_shader.h"
        tmp = Path(tempfile.gettempdir()) / shader.name
        tmp.write_text(inline(shader))
        print(f"Minifying shader {shader.name}")
        minify(tmp, header)


if __name__ == "__main__":
    main()
