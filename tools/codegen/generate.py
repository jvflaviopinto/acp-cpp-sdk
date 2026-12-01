#!/usr/bin/env python3
"""Gera os tipos, codecs e descritores do ACP v1 a partir de schema/v1 (seção 7.1).

Uso:
    python3 tools/codegen/generate.py           escreve os arquivos gerados
    python3 tools/codegen/generate.py --check   falha se o versionado diferir do gerado

Antes de gerar, confere o sha256 dos arquivos de schema contra schema/lock.json (REQ-SCH-1).
Python 3.11 ou superior, só biblioteca padrão (REQ-SCH-2).
"""

from __future__ import annotations

import argparse
import hashlib
import json
import sys
import tomllib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from emit_cpp import Emitter  # noqa: E402
from model import SchemaError, build_methods, build_model  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
GENERATED_DIRS = ["include/acp/schema", "src/schema"]
GENERATED_FILES = ["tests/unit/schema/roundtrip_test.cpp"]


def verify_lock() -> dict:
    lock = json.loads((ROOT / "schema/lock.json").read_text(encoding="utf-8"))
    for name, expected in lock["files"].items():
        actual = hashlib.sha256((ROOT / name).read_bytes()).hexdigest()
        if actual != expected:
            raise SchemaError(f"{name}: sha256 {actual} difere de schema/lock.json ({expected}). "
                              "Trocar o pin exige RFC.")
    return lock


def generate() -> dict[str, str]:
    lock = verify_lock()
    schema = json.loads((ROOT / "schema/v1/schema.json").read_text(encoding="utf-8"))
    meta = json.loads((ROOT / "schema/v1/meta.json").read_text(encoding="utf-8"))
    overrides = tomllib.loads((ROOT / "tools/codegen/overrides.toml").read_text(encoding="utf-8"))
    defs = build_model(schema, overrides)
    methods = build_methods(schema["$defs"], meta)
    stable = sum(1 for _ in methods)
    if stable != 25:
        raise SchemaError(f"esperados 25 métodos estáveis, encontrados {stable}")
    return Emitter(defs, methods, lock["commit"]).all_files()


def existing_generated() -> set[str]:
    found = set()
    for d in GENERATED_DIRS:
        base = ROOT / d
        if base.exists():
            for path in base.rglob("*"):
                if path.is_file():
                    found.add(path.relative_to(ROOT).as_posix())
    for f in GENERATED_FILES:
        if (ROOT / f).exists():
            found.add(f)
    return found


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawTextHelpFormatter)
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args(argv)
    try:
        files = generate()
    except SchemaError as exc:
        print(f"generate.py: {exc}", file=sys.stderr)
        return 1
    stale = existing_generated() - set(files)
    if args.check:
        problems = []
        for rel, content in sorted(files.items()):
            path = ROOT / rel
            if not path.exists():
                problems.append(f"ausente: {rel}")
            elif path.read_text(encoding="utf-8") != content:
                problems.append(f"diferente: {rel}")
        problems += [f"sobrando: {rel}" for rel in sorted(stale)]
        for p in problems:
            print(p, file=sys.stderr)
        if problems:
            print("generate.py --check: rode tools/codegen/generate.py e versione o resultado",
                  file=sys.stderr)
            return 1
        print(f"generate.py --check: {len(files)} arquivos em dia")
        return 0
    for rel in sorted(stale):
        (ROOT / rel).unlink()
    for rel, content in sorted(files.items()):
        path = ROOT / rel
        path.parent.mkdir(parents=True, exist_ok=True)
        if not path.exists() or path.read_text(encoding="utf-8") != content:
            path.write_text(content, encoding="utf-8", newline="\n")
    print(f"generate.py: {len(files)} arquivos gerados")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
