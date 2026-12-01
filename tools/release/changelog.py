#!/usr/bin/env python3
"""Valida e manipula CHANGELOG.md no formato Keep a Changelog 1.1.0.

Uso:
    changelog.py check                      valida a estrutura do arquivo
    changelog.py notes VERSION              imprime as notas de uma versão
    changelog.py release VERSION [--date D] move [Unreleased] para VERSION

Só usa a biblioteca padrão, como o resto de tools/.
"""

from __future__ import annotations

import argparse
import datetime as dt
import re
import sys
from dataclasses import dataclass, field
from pathlib import Path

REPO_URL = "https://github.com/jvflaviopinto/acp-cpp-sdk"
DEFAULT_PATH = Path(__file__).resolve().parents[2] / "CHANGELOG.md"

# Expressão oficial do SemVer 2.0.0 (semver.org), sem o prefixo "v".
SEMVER = re.compile(
    r"^(0|[1-9]\d*)\.(0|[1-9]\d*)\.(0|[1-9]\d*)"
    r"(?:-((?:0|[1-9]\d*|\d*[a-zA-Z-][0-9a-zA-Z-]*)(?:\.(?:0|[1-9]\d*|\d*[a-zA-Z-][0-9a-zA-Z-]*))*))?"
    r"(?:\+([0-9a-zA-Z-]+(?:\.[0-9a-zA-Z-]+)*))?$"
)
VERSION_HEADER = re.compile(r"^## \[(?P<name>[^\]]+)\](?: - (?P<date>\d{4}-\d{2}-\d{2}))?(?P<rest>.*)$")
SECTION_HEADER = re.compile(r"^### (?P<name>.+?)\s*$")
LINK_REF = re.compile(r"^\[(?P<name>[^\]]+)\]: (?P<url>\S+)\s*$")
ALLOWED_SECTIONS = ("Added", "Changed", "Deprecated", "Removed", "Fixed", "Security")


class ChangelogError(Exception):
    pass


@dataclass
class Release:
    name: str  # "Unreleased" ou a versão sem "v"
    date: str | None
    line: int
    body: list[str] = field(default_factory=list)


@dataclass
class Changelog:
    preamble: list[str]
    releases: list[Release]
    links: dict[str, str]


def parse_semver(version: str) -> tuple:
    m = SEMVER.match(version)
    if not m:
        raise ChangelogError(f"'{version}' não é uma versão SemVer 2.0.0 válida")
    major, minor, patch, pre, _build = m.groups()
    # Precedência do SemVer: versão sem pré-release é maior que com pré-release.
    pre_key: tuple = (1,)
    if pre:
        parts = []
        for ident in pre.split("."):
            parts.append((0, int(ident), "") if ident.isdigit() else (1, 0, ident))
        pre_key = (0, tuple(parts))
    return (int(major), int(minor), int(patch), pre_key)


def parse(text: str) -> Changelog:
    preamble: list[str] = []
    releases: list[Release] = []
    links: dict[str, str] = {}
    for number, line in enumerate(text.splitlines(), start=1):
        if m := VERSION_HEADER.match(line):
            releases.append(Release(m["name"], m["date"], number))
            if m["rest"].strip():
                releases[-1].body.append(line)  # sufixo como " [YANKED]" fica no cabeçalho
            continue
        if m := LINK_REF.match(line):
            links[m["name"]] = m["url"]
            continue
        (releases[-1].body if releases else preamble).append(line)
    return Changelog(preamble, releases, links)


def check(text: str) -> list[str]:
    errors: list[str] = []
    log = parse(text)
    if not log.preamble or not log.preamble[0].startswith("# Changelog"):
        errors.append("a primeira linha deve ser '# Changelog'")
    if not log.releases or log.releases[0].name != "Unreleased":
        errors.append("a primeira seção deve ser '## [Unreleased]'")
    if log.releases and log.releases[0].date:
        errors.append("'[Unreleased]' não leva data")

    seen: set[str] = set()
    previous: tuple | None = None
    for release in log.releases:
        where = f"linha {release.line}"
        if release.name in seen:
            errors.append(f"{where}: versão '{release.name}' repetida")
        seen.add(release.name)
        if release.name not in log.links:
            errors.append(f"{where}: falta a referência de link '[{release.name}]: ...'")
        for offset, line in enumerate(release.body, start=1):
            if (m := SECTION_HEADER.match(line)) and m["name"] not in ALLOWED_SECTIONS:
                errors.append(
                    f"linha {release.line + offset}: seção '{m['name']}' inválida; "
                    f"use {', '.join(ALLOWED_SECTIONS)}"
                )
        if release.name == "Unreleased":
            continue
        try:
            key = parse_semver(release.name)
        except ChangelogError as exc:
            errors.append(f"{where}: {exc}")
            continue
        if not release.date:
            errors.append(f"{where}: a versão '{release.name}' precisa de data AAAA-MM-DD")
        else:
            try:
                dt.date.fromisoformat(release.date)
            except ValueError:
                errors.append(f"{where}: data inválida '{release.date}'")
        if previous is not None and key >= previous:
            errors.append(f"{where}: versões devem estar em ordem decrescente")
        previous = key
    return errors


def notes(text: str, version: str) -> str:
    for release in parse(text).releases:
        if release.name == version:
            body = "\n".join(release.body).strip()
            if not body:
                raise ChangelogError(f"a versão '{version}' não tem notas")
            return body + "\n"
    raise ChangelogError(f"a versão '{version}' não está no changelog")


def release(text: str, version: str, date: str) -> str:
    parse_semver(version)
    log = parse(text)
    if not log.releases or log.releases[0].name != "Unreleased":
        raise ChangelogError("falta a seção '## [Unreleased]'")
    if any(r.name == version for r in log.releases):
        raise ChangelogError(f"a versão '{version}' já existe")
    unreleased = log.releases[0]
    if not "\n".join(unreleased.body).strip():
        raise ChangelogError("'[Unreleased]' está vazio; nada a publicar")
    if len(log.releases) > 1 and parse_semver(version) <= parse_semver(log.releases[1].name):
        raise ChangelogError(f"'{version}' deve ser maior que '{log.releases[1].name}'")

    previous = log.releases[1].name if len(log.releases) > 1 else None
    lines = text.splitlines()
    header_index = unreleased.line - 1
    lines[header_index : header_index + 1] = ["## [Unreleased]", "", f"## [{version}] - {date}"]

    new_links = {
        "Unreleased": f"{REPO_URL}/compare/v{version}...HEAD",
        version: (
            f"{REPO_URL}/compare/v{previous}...v{version}"
            if previous
            else f"{REPO_URL}/releases/tag/v{version}"
        ),
    }
    out: list[str] = []
    inserted = False
    for line in lines:
        m = LINK_REF.match(line)
        if m and m["name"] == "Unreleased":
            out.append(f"[Unreleased]: {new_links['Unreleased']}")
            out.append(f"[{version}]: {new_links[version]}")
            inserted = True
            continue
        out.append(line)
    if not inserted:
        raise ChangelogError("falta a referência de link '[Unreleased]: ...'")
    return "\n".join(out) + "\n"


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawTextHelpFormatter)
    parser.add_argument("--file", type=Path, default=DEFAULT_PATH)
    sub = parser.add_subparsers(dest="command", required=True)
    sub.add_parser("check")
    p_notes = sub.add_parser("notes")
    p_notes.add_argument("version")
    p_release = sub.add_parser("release")
    p_release.add_argument("version")
    p_release.add_argument("--date", default=dt.date.today().isoformat())
    args = parser.parse_args(argv)
    for stream in (sys.stdout, sys.stderr):
        stream.reconfigure(encoding="utf-8")  # o console do Windows não usa UTF-8 por padrão

    text = args.file.read_text(encoding="utf-8")
    try:
        if args.command == "check":
            errors = check(text)
            for error in errors:
                print(f"{args.file.name}: {error}", file=sys.stderr)
            return 1 if errors else 0
        version = args.version.removeprefix("v")
        if args.command == "notes":
            sys.stdout.write(notes(text, version))
        else:
            args.file.write_text(release(text, version, args.date), encoding="utf-8", newline="\n")
    except ChangelogError as exc:
        print(f"erro: {exc}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
