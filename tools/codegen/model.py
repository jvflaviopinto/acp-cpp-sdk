"""Schema JSON do ACP -> modelo intermediário (T3.2).

Classifica todos os tipos de `$defs`. Um tipo que não se encaixe em nenhuma regra do mapeamento
da seção 7.1 faz a geração falhar (REQ-SCH-3). Só usa a biblioteca padrão.
"""

from __future__ import annotations

import re
from dataclasses import dataclass, field

# --- Referências de tipo --------------------------------------------------------------------


@dataclass(frozen=True)
class TPrim:
    """string, bool, double ou inteiro (int8..uint64)."""

    name: str


@dataclass(frozen=True)
class TNamed:
    name: str


@dataclass(frozen=True)
class TVector:
    item: "TypeRef"


@dataclass(frozen=True)
class TMap:
    value: "TypeRef"


@dataclass(frozen=True)
class TRaw:
    pass


@dataclass(frozen=True)
class TNull:
    pass


TypeRef = TPrim | TNamed | TVector | TMap | TRaw | TNull

INT_FORMATS = {
    "int8": "std::int8_t",
    "int16": "std::int16_t",
    "int32": "std::int32_t",
    "int64": "std::int64_t",
    "uint8": "std::uint8_t",
    "uint16": "std::uint16_t",
    "uint32": "std::uint32_t",
    "uint64": "std::uint64_t",
}

# --- Definições ---------------------------------------------------------------------------------


@dataclass
class Field:
    wire: str
    cpp: str
    type: TypeRef
    optional: bool
    default_on_error: bool = False
    skip_invalid_items: bool = False
    default_on_null: bool = False
    doc: str = ""


@dataclass
class Alt:
    """Alternativa de união. `tag` é o valor do discriminador; vazio = alternativa não marcada."""

    type: TypeRef
    tag: str | None = None
    unknown: bool = False


@dataclass
class UnionSpec:
    tag_key: str | None
    alts: list[Alt]
    unknown_type: str | None = None  # nome da struct Unknown, se houver


@dataclass
class Def:
    name: str
    kind: str  # id | int_alias | raw_alias | enum | struct | union | prim_union | excluded
    doc: str = ""
    # enum
    values: list[tuple[str, str]] = field(default_factory=list)  # (fio, cpp)
    open: bool = False
    # int_alias
    int_type: str = ""
    # struct
    fields: list[Field] = field(default_factory=list)
    base: str | None = None  # struct derivada (alternativa repetida numa união)
    embedded: str | None = None  # nome do alias da união embutida
    embedded_member: str = ""
    embedded_optional: bool = False
    embedded_default_on_error: bool = False
    # union
    union: UnionSpec | None = None
    alias_of: str | None = None  # união idêntica a outra: só um alias
    # prim_union: alternativas em union.alts (tipos primitivos)
    method: str | None = None
    side: str | None = None
    generated: bool = False  # criado pelo gerador, não está em $defs


class SchemaError(Exception):
    pass


# --- Nomes --------------------------------------------------------------------------------------

CPP_KEYWORDS = set(
    """alignas alignof and and_eq asm auto bitand bitor bool break case catch char char8_t
    char16_t char32_t class compl concept const consteval constexpr constinit const_cast continue
    co_await co_return co_yield decltype default delete do double dynamic_cast else enum explicit
    export extern false float for friend goto if inline int long mutable namespace new noexcept not
    not_eq nullptr operator or or_eq private protected public register reinterpret_cast requires
    return short signed sizeof static static_assert static_cast struct switch template this
    thread_local throw true try typedef typeid typename union unsigned using virtual void volatile
    wchar_t while xor xor_eq""".split()
)


def snake(name: str) -> str:
    name = name.lstrip("_")
    name = re.sub(r"([a-z0-9])([A-Z])", r"\1_\2", name)
    name = re.sub(r"([A-Z]+)([A-Z][a-z])", r"\1_\2", name)
    name = re.sub(r"[^0-9a-zA-Z]+", "_", name).strip("_").lower()
    if not name or name[0].isdigit():
        name = "v_" + name
    return name


def pascal(name: str) -> str:
    parts = re.split(r"[^0-9a-zA-Z]+", name)
    out = "".join(p[:1].upper() + p[1:] for p in parts if p)
    return out if out and not out[0].isdigit() else "V" + out


def first_paragraph(text: str | None) -> str:
    if not text:
        return ""
    return text.strip().split("\n\n")[0].strip()


# --- Construção do modelo -----------------------------------------------------------------------


class Builder:
    def __init__(self, schema: dict, overrides: dict):
        self.defs_json: dict = schema["$defs"]
        self.overrides = overrides
        self.defs: dict[str, Def] = {}
        self.used_field_renames: set[str] = set()
        self.used_enum_renames: set[str] = set()
        self.used_members: set[str] = set()
        excl = overrides.get("exclude", {}).get("types", [])
        self.excluded = set(excl)
        self.unknown_unions = set(overrides.get("unknown_alternative", {}).get("unions", []))
        self.field_renames = overrides.get("rename", {}).get("fields", {})
        self.enum_renames = overrides.get("rename", {}).get("enumerators", {})
        self.members = overrides.get("embedded_union", {}).get("member", {})

    # -- tipos de propriedade

    def ref_name(self, ref: str) -> str:
        prefix = "#/$defs/"
        if not ref.startswith(prefix):
            raise SchemaError(f"referência não suportada: {ref}")
        name = ref[len(prefix):]
        if name not in self.defs_json:
            raise SchemaError(f"referência a tipo inexistente: {ref}")
        if name in self.excluded:
            raise SchemaError(f"tipo excluído {name} é referenciado")
        return name

    def prop_type(self, p: dict, where: str) -> tuple[TypeRef, bool]:
        """Tipo de uma propriedade e se ela admite null."""
        if "$ref" in p:
            return TNamed(self.ref_name(p["$ref"])), False
        if "allOf" in p:
            if len(p["allOf"]) == 1 and "$ref" in p["allOf"][0]:
                return TNamed(self.ref_name(p["allOf"][0]["$ref"])), False
            raise SchemaError(f"{where}: allOf com mais de uma referência")
        if "anyOf" in p:
            non_null = [a for a in p["anyOf"] if a.get("type") != "null"]
            nullable = len(non_null) != len(p["anyOf"])
            if len(non_null) == 1:
                t, inner_nullable = self.prop_type(non_null[0], where)
                return t, nullable or inner_nullable
            raise SchemaError(f"{where}: anyOf inline com várias alternativas")
        raw_type = p.get("type")
        nullable = False
        if isinstance(raw_type, list):
            nullable = "null" in raw_type
            rest = [t for t in raw_type if t != "null"]
            if len(rest) != 1:
                raise SchemaError(f"{where}: tipo múltiplo {raw_type}")
            raw_type = rest[0]
        if raw_type is None:
            if set(p) - {"description", "title", "default", "examples"} - {
                k for k in p if k.startswith("x-")
            }:
                raise SchemaError(f"{where}: propriedade sem tipo e com restrições")
            return TRaw(), False
        if raw_type == "string":
            return TPrim("string"), nullable
        if raw_type == "boolean":
            return TPrim("bool"), nullable
        if raw_type == "number":
            return TPrim("double"), nullable
        if raw_type == "integer":
            fmt = p.get("format", "int64")
            if fmt not in INT_FORMATS:
                raise SchemaError(f"{where}: formato inteiro {fmt}")
            return TPrim(fmt), nullable
        if raw_type == "array":
            item, _ = self.prop_type(p["items"], where + "[]")
            return TVector(item), nullable
        if raw_type == "object":
            addl = p.get("additionalProperties")
            if isinstance(addl, dict):
                value, _ = self.prop_type(addl, where + "{}")
                return TMap(value), nullable
            if p.get("properties"):
                raise SchemaError(f"{where}: objeto inline com propriedades")
            return TRaw(), nullable
        if raw_type == "null":
            return TNull(), True
        raise SchemaError(f"{where}: tipo {raw_type}")

    def make_field(self, owner: str, wire: str, p: dict, required: bool) -> Field:
        t, nullable = self.prop_type(p, f"{owner}.{wire}")
        key = f"{owner}.{wire}"
        cpp = "meta" if wire == "_meta" else snake(wire)
        if key in self.field_renames:
            cpp = self.field_renames[key]
            self.used_field_renames.add(key)
        elif cpp in CPP_KEYWORDS:
            raise SchemaError(f"{key}: '{cpp}' é palavra reservada; registre em overrides.toml")
        optional = (not required) or (nullable and not p.get("x-deserialize-default-on-null"))
        return Field(
            wire=wire,
            cpp=cpp,
            type=t,
            optional=optional,
            default_on_error=bool(p.get("x-deserialize-default-on-error")),
            skip_invalid_items=bool(p.get("x-deserialize-skip-invalid-items")),
            default_on_null=bool(p.get("x-deserialize-default-on-null")),
            doc=first_paragraph(p.get("description")),
        )

    # -- classificação

    def build(self) -> dict[str, Def]:
        for name in sorted(self.defs_json):
            if name in self.excluded:
                self.defs[name] = Def(name=name, kind="excluded")
        for name in sorted(self.defs_json):
            if name not in self.excluded:
                self.classify(name)
        self.check_overrides()
        return self.defs

    def classify(self, name: str) -> None:
        d = self.defs_json[name]
        doc = first_paragraph(d.get("description"))
        content = {k for k in d if k not in ("description", "title", "$comment")}
        method = d.get("x-method")
        side = d.get("x-side")

        if not content:
            self.defs[name] = Def(name=name, kind="raw_alias", doc=doc)
            return
        if d.get("type") == "string" and not (content - {"type", "format"}):
            self.defs[name] = Def(name=name, kind="id", doc=doc)
            return
        if d.get("type") == "integer" and not (
            content - {"type", "format", "minimum", "maximum"}
        ):
            fmt = d.get("format", "int64")
            self.defs[name] = Def(name=name, kind="int_alias", doc=doc, int_type=fmt)
            return
        if "properties" in d or d.get("type") == "object":
            self.defs[name] = self.struct(name, d, doc, method, side)
            return
        alts = d.get("oneOf") or d.get("anyOf")
        if alts is not None and not (content - {"oneOf", "anyOf", "discriminator"}):
            self.defs[name] = self.union_like(name, d, alts, doc)
            return
        raise SchemaError(f"{name}: tipo sem regra de mapeamento ({sorted(content)})")

    def union_like(self, name: str, d: dict, alts: list[dict], doc: str) -> Def:
        # enum de strings, fechado ou aberto
        def is_const_string(a: dict) -> bool:
            return a.get("type") == "string" and "const" in a

        def is_open_string(a: dict) -> bool:
            return a.get("type") == "string" and "const" not in a and a.get("title") == "other"

        if all(is_const_string(a) or is_open_string(a) for a in alts):
            values = []
            for a in alts:
                if is_const_string(a):
                    wire = a["const"]
                    key = f"{name}.{wire}"
                    cpp = snake(wire)
                    if key in self.enum_renames:
                        cpp = self.enum_renames[key]
                        self.used_enum_renames.add(key)
                    elif cpp in CPP_KEYWORDS:
                        raise SchemaError(f"{key}: '{cpp}' é palavra reservada; registre em overrides.toml")
                    values.append((wire, cpp))
            return Def(
                name=name, kind="enum", doc=doc, values=values,
                open=any(is_open_string(a) for a in alts),
            )
        # inteiros com constantes (ErrorCode): alias inteiro aberto
        if all(a.get("type") == "integer" for a in alts):
            fmts = {a.get("format", "int64") for a in alts}
            if len(fmts) != 1:
                raise SchemaError(f"{name}: formatos inteiros diferentes")
            return Def(name=name, kind="int_alias", doc=doc, int_type=fmts.pop())
        # união de primitivos
        prim_types = {"null", "integer", "number", "boolean", "string", "array"}
        if all(a.get("type") in prim_types and "properties" not in a and "allOf" not in a
               and not (a.get("type") == "array" and "$ref" in a.get("items", {}))
               for a in alts):
            out = []
            for a in alts:
                t, _ = self.prop_type(a, name)
                out.append(Alt(type=t, tag=a.get("title")))
            return Def(name=name, kind="prim_union", doc=doc, union=UnionSpec(None, out))
        spec = self.union_spec(name, d, alts, name in self.unknown_unions)
        return Def(name=name, kind="union", doc=doc, union=spec)

    def tag_key(self, d: dict, alts: list[dict]) -> str | None:
        if "discriminator" in d:
            return d["discriminator"]["propertyName"]
        keys = set()
        for a in alts:
            for pn, p in a.get("properties", {}).items():
                if "const" in p:
                    keys.add(pn)
        if len(keys) > 1:
            raise SchemaError(f"discriminadores ambíguos {sorted(keys)}")
        return keys.pop() if keys else None

    def union_spec(self, owner: str, d: dict, alts: list[dict], force_unknown: bool) -> UnionSpec:
        key = self.tag_key(d, alts)
        out: list[Alt] = []
        unknown_type = None
        refs_count: dict[str, int] = {}
        for a in alts:
            ref = self.alt_ref(a)
            if ref and a.get("title") != "other":
                refs_count[ref] = refs_count.get(ref, 0) + 1
        for a in alts:
            title = a.get("title")
            tag = a.get("properties", {}).get(key, {}).get("const") if key else None
            if title == "other":
                unknown_type = owner + "Unknown"
                continue
            ref = self.alt_ref(a)
            inline = {pn: p for pn, p in a.get("properties", {}).items() if pn != key}
            if a.get("type") == "array" and "items" in a:
                t, _ = self.prop_type(a, f"{owner}.{title}")
                out.append(Alt(type=t, tag=tag))
                continue
            if ref and not inline:
                if refs_count[ref] > 1:
                    # A mesma struct em várias alternativas: cada uma ganha um tipo derivado.
                    wrapper = pascal(tag or title or ref)
                    if wrapper in self.defs_json:
                        wrapper = owner + wrapper
                    self.add_generated(Def(name=wrapper, kind="struct", base=ref, generated=True,
                                           doc=f"Alternativa `{tag}` de `{owner}`."))
                    out.append(Alt(type=TNamed(wrapper), tag=tag))
                else:
                    out.append(Alt(type=TNamed(ref), tag=tag))
                continue
            # alternativa inline (propriedades próprias e/ou só o discriminador)
            gen_name = owner + pascal(tag or title or "Alternative")
            required = set(a.get("required", [])) - {key}
            fields = [self.make_field(gen_name, pn, p, pn in required) for pn, p in inline.items()]
            self.add_generated(Def(name=gen_name, kind="struct", fields=fields, base=ref,
                                   generated=True,
                                   doc=f"Alternativa `{tag or title}` de `{owner}`."))
            out.append(Alt(type=TNamed(gen_name), tag=tag))
        if force_unknown and unknown_type is None:
            unknown_type = owner + "Unknown"
        if unknown_type:
            if key is None:
                raise SchemaError(f"{owner}: alternativa desconhecida sem discriminador")
            self.add_generated(Def(name=unknown_type, kind="unknown", generated=True,
                                   doc=f"Alternativa desconhecida de `{owner}`: o valor do "
                                       f"discriminador e o objeto original."))
        if not out:
            raise SchemaError(f"{owner}: união sem alternativas")
        return UnionSpec(tag_key=key, alts=out, unknown_type=unknown_type)

    def alt_ref(self, a: dict) -> str | None:
        if "$ref" in a:
            return self.ref_name(a["$ref"])
        all_of = a.get("allOf")
        if all_of:
            if len(all_of) != 1 or "$ref" not in all_of[0]:
                raise SchemaError("alternativa com allOf composto")
            return self.ref_name(all_of[0]["$ref"])
        return None

    def add_generated(self, definition: Def) -> None:
        if definition.name in self.defs_json or definition.name in self.defs:
            existing = self.defs.get(definition.name)
            if existing is not None and existing.generated and existing.base == definition.base \
                    and existing.kind == definition.kind and definition.base is not None:
                return
            raise SchemaError(f"nome gerado {definition.name} colide com outro tipo")
        self.defs[definition.name] = definition

    def struct(self, name: str, d: dict, doc: str, method, side) -> Def:
        alts = d.get("oneOf") or d.get("anyOf")
        spec = None
        if alts:
            spec = self.union_spec(name, d, alts, False)
        tag_key = spec.tag_key if spec else None
        required = set(d.get("required", []))
        fields = [
            self.make_field(name, pn, p, pn in required)
            for pn, p in d.get("properties", {}).items()
            if pn != tag_key
        ]
        result = Def(name=name, kind="struct", doc=doc, fields=fields, method=method, side=side)
        if spec:
            member = self.members.get(name)
            if member:
                self.used_members.add(name)
            elif tag_key == "type":
                member = "kind"
            elif tag_key:
                member = snake(tag_key)
            else:
                member = "alternative"
            alias = name + pascal(member)
            self.add_generated(Def(name=alias, kind="union", union=spec, generated=True,
                                   doc=f"União embutida em `{name}`."))
            tag_prop = d.get("properties", {}).get(tag_key, {}) if tag_key else {}
            result.embedded = alias
            result.embedded_member = member
            result.embedded_optional = (bool(tag_key) and tag_key not in required
                                        and all(alt.tag is not None for alt in spec.alts))
            result.embedded_default_on_error = bool(tag_prop.get("x-deserialize-default-on-error"))
            common = {f.wire for f in fields}
            for alt in spec.alts:
                if isinstance(alt.type, TNamed):
                    alt_def = self.defs_json.get(alt.type.name, {})
                    overlap = common & set(alt_def.get("properties", {}))
                    if overlap:
                        raise SchemaError(f"{name}: campos {sorted(overlap)} na struct e na união")
        return result

    def check_overrides(self) -> None:
        stale = (set(self.field_renames) - self.used_field_renames) | (
            set(self.enum_renames) - self.used_enum_renames) | (
            set(self.members) - self.used_members)
        for name in self.excluded:
            if name not in self.defs_json:
                stale.add(name)
        for name in self.unknown_unions:
            d = self.defs.get(name)
            if d is None or d.kind != "union":
                stale.add(name)
        if stale:
            raise SchemaError(f"overrides.toml tem entradas que não se aplicam: {sorted(stale)}")


def dedupe_unions(defs: dict[str, Def]) -> None:
    """Uniões com a mesma assinatura viram alias da primeira, para não duplicar codecs."""
    seen: dict[tuple, str] = {}
    for name in sorted(defs):
        d = defs[name]
        if d.kind != "union":
            continue
        spec = d.union
        key = (spec.tag_key, spec.unknown_type is not None,
               tuple((repr(a.type), a.tag) for a in spec.alts))
        if key in seen:
            d.alias_of = seen[key]
        else:
            seen[key] = name


def type_deps(t: TypeRef) -> set[str]:
    if isinstance(t, TNamed):
        return {t.name}
    if isinstance(t, TVector):
        return type_deps(t.item)
    if isinstance(t, TMap):
        return type_deps(t.value)
    return set()


def deps_of(d: Def) -> set[str]:
    out: set[str] = set()
    for f in d.fields:
        out |= type_deps(f.type)
    if d.base:
        out.add(d.base)
    if d.embedded:
        out.add(d.embedded)
    if d.union:
        for a in d.union.alts:
            out |= type_deps(a.type)
        if d.union.unknown_type:
            out.add(d.union.unknown_type)
    if d.alias_of:
        out.add(d.alias_of)
    return out


def topo_order(defs: dict[str, Def], kinds: set[str]) -> list[str]:
    """Ordem de declaração dos tipos de `kinds`; falha em ciclo."""
    names = sorted(n for n, d in defs.items() if d.kind in kinds)
    order: list[str] = []
    state: dict[str, int] = {}

    def visit(n: str, stack: list[str]) -> None:
        if state.get(n) == 2:
            return
        if state.get(n) == 1:
            raise SchemaError("ciclo de tipos: " + " -> ".join(stack + [n]))
        state[n] = 1
        for dep in sorted(deps_of(defs[n])):
            if dep in defs and defs[dep].kind in kinds:
                visit(dep, stack + [n])
        state[n] = 2
        order.append(n)

    for n in names:
        visit(n, [])
    return order


def build_model(schema: dict, overrides: dict) -> dict[str, Def]:
    defs = Builder(schema, overrides).build()
    dedupe_unions(defs)
    return defs


@dataclass
class MethodDesc:
    cpp: str  # session_new
    wire: str  # session/new
    group: str  # agent | client | protocol (quem trata o método)
    params: str
    result: str | None  # None = notificação


def build_methods(defs_json: dict, meta: dict) -> list[MethodDesc]:
    """Descritores a partir de meta.json e x-method/x-side (T3.6)."""
    by_method: dict[str, list[str]] = {}
    for name, d in defs_json.items():
        if "x-method" in d:
            by_method.setdefault(d["x-method"], []).append(name)
    out = []
    for group_key, group in (("agentMethods", "agent"), ("clientMethods", "client"),
                             ("protocolMethods", "protocol")):
        for cpp, wire in sorted(meta.get(group_key, {}).items()):
            names = sorted(by_method.get(wire, []))
            requests = [n for n in names if n.endswith("Request") or n.endswith("Notification")]
            responses = [n for n in names if n.endswith("Response")]
            if len(requests) != 1 or len(responses) > 1:
                raise SchemaError(f"método {wire}: tipos {names}")
            out.append(MethodDesc(cpp=cpp, wire=wire, group=group, params=requests[0],
                                  result=responses[0] if responses else None))
    return out
