#!/usr/bin/env python3
"""Verifica as regras de dependência da seção 4 da RFC-0001.

1. Um adaptador não depende de outro adaptador.
2. acp::rpc (core, transport, rpc) não inclui headers de schema, client ou agent.
3. Nenhum header instalado inclui a biblioteca JSON; em src/, só core/json_impl.hpp a inclui.
4. Um target não inclui headers de src/ de outro target. Exceção: core/json_impl.hpp, exposto a
   acp::protocol pelo alvo interno acp_json_impl.

Sai com código 1 e lista as violações. Só usa a biblioteca padrão.
"""

from __future__ import annotations

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
INCLUDE = re.compile(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', re.MULTILINE)
SOURCE_SUFFIXES = {".hpp", ".cpp", ".h", ".ipp"}

RPC_AREAS = {"core", "transport", "rpc"}
PROTOCOL_AREAS = {"schema", "client", "agent"}
ADAPTERS = {"qt", "asio"}
JSON_HEADERS = ("nlohmann/",)
JSON_IMPL = "core/json_impl.hpp"


def target_of(path: Path) -> str | None:
    """Target dono do arquivo: rpc, protocol, qt, asio ou None (testes, exemplos, ferramentas)."""
    rel = path.relative_to(ROOT).parts
    if rel[0] == "adapters" and len(rel) > 1:
        return rel[1]
    if rel[0] in ("include", "src"):
        area = rel[2] if rel[0] == "include" and len(rel) > 2 else rel[1] if len(rel) > 1 else ""
        if rel[0] == "include" and len(rel) == 3:  # include/acp/acp.hpp e similares
            return "protocol"
        if area in RPC_AREAS:
            return "rpc"
        if area in PROTOCOL_AREAS:
            return "protocol"
    return None


def is_installed_header(path: Path) -> bool:
    rel = path.relative_to(ROOT).parts
    return rel[0] == "include" or (rel[0] == "adapters" and len(rel) > 2 and rel[2] == "include")


def area_of_include(name: str) -> str | None:
    parts = name.split("/")
    if len(parts) >= 2 and parts[0] == "acp":
        return parts[1]
    return None


def check_file(path: Path) -> list[str]:
    errors: list[str] = []
    rel = path.relative_to(ROOT).as_posix()
    target = target_of(path)
    text = path.read_text(encoding="utf-8", errors="replace")
    for match in INCLUDE.finditer(text):
        name = match.group(1)
        line = text.count("\n", 0, match.start()) + 1
        where = f"{rel}:{line}: {name}"
        area = area_of_include(name)

        # Regra 1.
        if target in ADAPTERS and area in ADAPTERS and area != target:
            errors.append(f"{where}: adaptador {target} depende do adaptador {area} (regra 1)")
        # Regra 2.
        if target == "rpc" and area in PROTOCOL_AREAS:
            errors.append(f"{where}: acp::rpc não pode incluir acp::{area} (regra 2)")
        # Regra 3.
        if name.startswith(JSON_HEADERS):
            if is_installed_header(path):
                errors.append(f"{where}: header instalado inclui a biblioteca JSON (regra 3)")
            elif rel.startswith("src/") and rel != f"src/{JSON_IMPL}":
                errors.append(f"{where}: só src/{JSON_IMPL} inclui a biblioteca JSON (regra 3)")
        # Regra 4: includes de src/ de outro target.
        first = name.split("/")[0]
        if target is not None and first in RPC_AREAS | PROTOCOL_AREAS and area is None:
            owner = "rpc" if first in RPC_AREAS else "protocol"
            if owner != target and name != JSON_IMPL:
                errors.append(f"{where}: {target} inclui src/ de {owner} (regra 4)")
        if is_installed_header(path) and area is None and first in RPC_AREAS | PROTOCOL_AREAS:
            errors.append(f"{where}: header instalado inclui header privado de src/ (regra 4)")
    return errors


def main() -> int:
    roots = [ROOT / "include", ROOT / "src", ROOT / "adapters"]
    errors: list[str] = []
    for base in roots:
        if not base.exists():
            continue
        for path in sorted(base.rglob("*")):
            if path.suffix in SOURCE_SUFFIXES and path.is_file():
                errors.extend(check_file(path))
    for error in errors:
        print(error, file=sys.stderr)
    if not errors:
        print("check_includes: ok")
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
