import re
from pathlib import Path

def pragmas(text):
  path = re.findall(r"Dump of file (.+)\.dll", text, re.I)[0]
  target = path.replace("\\", "\\\\") if "system32" in path.lower() else f"{Path(path).name}_orig"
  for ordinal, name in re.findall(r"^ +(\d+) .{4} .{8} (\S+)", text, re.M):
    symbol, source, flags = (f"Ord{ordinal}", f"#{ordinal}", ",NONAME") if name == "[NONAME]" else (name, name, "")
    yield f'#pragma comment(linker, "/export:{symbol}={target}.{source},@{ordinal}{flags}")\n'

root = Path(__file__).parent

for dump in (root / "build").glob("*.dump"):
  (root / f"{dump.stem}.pragmas").write_text("".join(pragmas(dump.read_text())))
