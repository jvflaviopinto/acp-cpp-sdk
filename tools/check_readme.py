#!/usr/bin/env python3
"""T8.2: os exemplos do README compilam no CI.

Cada bloco do README aberto com ```cpp file=<caminho> deve ser idêntico ao arquivo indicado, que é
compilado pelo alvo de exemplos. Sai com 1 em divergência. Só biblioteca padrão.
"""

from __future__ import annotations

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BLOCK = re.compile(r"^```cpp file=(?P<path>\S+)\n(?P<body>.*?)^```$", re.MULTILINE | re.DOTALL)


def main() -> int:
    readme = (ROOT / "README.md").read_text(encoding="utf-8")
    blocks = list(BLOCK.finditer(readme))
    errors = []
    if not blocks:
        errors.append("README.md não tem blocos ```cpp file=...")
    for block in blocks:
        path = ROOT / block["path"]
        if not path.exists():
            errors.append(f"{block['path']}: arquivo não existe")
        elif path.read_text(encoding="utf-8") != block["body"]:
            errors.append(f"{block['path']}: o bloco do README difere do arquivo")
    for error in errors:
        print(f"check_readme: {error}", file=sys.stderr)
    if not errors:
        print(f"check_readme: {len(blocks)} exemplos em dia")
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
