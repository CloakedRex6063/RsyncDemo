import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
INC_DIR = ROOT / "inc"
SOURCE = ROOT / "src" / "main.cpp"
OUTPUT = ROOT / "src" / "final_main.cpp"

INCLUDE = re.compile(r'\s*#\s*include\s*"([^"]+)"')
PRAGMA_ONCE = re.compile(r"\s*#\s*pragma\s+once\b")


def find_header(name: str, includer: Path) -> Path | None:
    for folder in (includer.parent, INC_DIR):
        if (folder / name).is_file():
            return (folder / name).resolve()
    return None


def paste(path: Path, done: set[Path], stack: tuple[Path, ...] = ()) -> list[str]:
    if path in stack:
        return []
    lines = path.read_text(encoding="utf-8").splitlines()
    once = any(PRAGMA_ONCE.match(line) for line in lines)
    if once and path in done:
        return []

    if once:
        done.add(path)

    out = [f'#line 1 "{path.as_posix()}"']
    for number, line in enumerate(lines, 1):
        if PRAGMA_ONCE.match(line):
            out.append("")
            continue
        include = INCLUDE.match(line)
        header = find_header(include[1], path) if include else None
        if header:
            out += paste(header, done, stack + (path,))
            out.append(f'#line {number + 1} "{path.as_posix()}"')
            continue
        out.append(line)
    return out


def main() -> None:
    lines = paste(SOURCE, set())
    OUTPUT.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"Wrote {OUTPUT} ({len(lines)} lines)")


if __name__ == "__main__":
    main()
