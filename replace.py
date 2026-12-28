from pathlib import Path
import re
import sys

root = Path(sys.argv[1] if len(sys.argv) > 1 else ".")
pattern = re.compile(r"/\* EXPECTED_OUTPUT:\n.*?\*/", re.DOTALL)

for path in root.rglob("*.am"):
    if not path.is_file():
        continue
    original = path.read_text(encoding="utf-8")
    updated = pattern.sub("", original)
    if updated != original:
        path.write_text(updated, encoding="utf-8")
