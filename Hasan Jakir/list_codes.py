#!/usr/bin/env python3
import re
from pathlib import Path

codes_dir = Path("codes")
out_file = Path("codes_list.txt")

lines = []
for f in sorted(codes_dir.glob("*.cpp")):
    text = f.read_text(encoding="utf-8", errors="ignore")
    deps = re.findall(r'#include\s+"([^"]+)"', text)
    if deps:
        lines.append(f"{f.name}  [deps: {', '.join(deps)}]")
    else:
        lines.append(f.name)

out_file.write_text("\n".join(lines) + "\n", encoding="utf-8")
print(f"Wrote {len(lines)} files to {out_file}")
