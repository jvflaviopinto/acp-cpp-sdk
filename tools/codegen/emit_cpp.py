"""Modelo intermediário -> headers, codecs e teste de round-trip (T3.3 a T3.7).

A saída é determinística e sem datas (REQ-SCH-2).
"""

from __future__ import annotations

import json

from model import (
    Def, MethodDesc, TMap, TNamed, TNull, TPrim, TRaw, TVector, TypeRef, INT_FORMATS, topo_order,
)

BANNER = "// GERADO - NAO EDITAR. Fonte: schema/v1 no commit {commit}; gerador: tools/codegen.\n"
NS = "acp::schema"


def banner(commit: str) -> str:
    return BANNER.format(commit=commit[:12])


def doc_lines(text: str, indent: str = "") -> str:
    if not text:
        return ""
    out = []
    for line in text.splitlines():
        line = line.rstrip().rstrip("\\")  # barra no fim emendaria a linha seguinte ao comentário
        out.append(f"{indent}///{(' ' + line) if line else ''}")
    return "\n".join(out) + "\n"


def cpp_type(t: TypeRef, qualify: bool = False) -> str:
    q = NS + "::" if qualify else ""
    if isinstance(t, TPrim):
        if t.name == "string":
            return "std::string"
        if t.name in ("bool", "double"):
            return t.name
        return INT_FORMATS[t.name]
    if isinstance(t, TNamed):
        return q + t.name
    if isinstance(t, TVector):
        return f"std::vector<{cpp_type(t.item, qualify)}>"
    if isinstance(t, TMap):
        return f"std::map<std::string, {cpp_type(t.value, qualify)}>"
    if isinstance(t, TRaw):
        return "core::RawJson"
    if isinstance(t, TNull):
        return "std::nullptr_t"
    raise TypeError(t)


def lit(text: str) -> str:
    return json.dumps(text, ensure_ascii=False)


class Emitter:
    def __init__(self, defs: dict[str, Def], methods: list[MethodDesc], commit: str):
        self.defs = defs
        self.methods = methods
        self.commit = commit
        self.order = topo_order(defs, {"struct", "union", "prim_union", "unknown"})
        # discriminador de cada Unknown, para decodificá-lo sozinho
        self.unknown_key: dict[str, str] = {}
        for d in defs.values():
            if d.kind == "union" and d.union.unknown_type:
                self.unknown_key[d.union.unknown_type] = d.union.tag_key

    def kinds(self, *kinds: str) -> list[Def]:
        return [self.defs[n] for n in sorted(self.defs) if self.defs[n].kind in kinds]

    def codec_types(self) -> list[str]:
        """Tipos com especialização pública de Codec."""
        names = []
        for n in self.order:
            d = self.defs[n]
            if d.kind == "union" and d.alias_of:
                continue
            names.append(n)
        names += [d.name for d in self.kinds("enum")]
        return sorted(names)

    # --- headers públicos -----------------------------------------------------------------------

    def ids_hpp(self) -> str:
        out = [banner(self.commit), "#pragma once\n\n",
               '#include "acp/core/raw_json.hpp"\n#include "acp/core/strong_id.hpp"\n\n',
               "#include <cstdint>\n\nnamespace acp::schema {\n\n"]
        for d in self.kinds("id"):
            out.append(doc_lines(d.doc))
            out.append(f"using {d.name} = core::StrongId<struct {d.name}Tag>;\n\n")
        for d in self.kinds("int_alias"):
            out.append(doc_lines(d.doc))
            out.append(f"using {d.name} = {INT_FORMATS[d.int_type]};\n\n")
        for d in self.kinds("raw_alias"):
            out.append(doc_lines(d.doc))
            out.append(f"using {d.name} = core::RawJson;\n\n")
        out.append("} // namespace acp::schema\n")
        return "".join(out)

    def enums_hpp(self) -> str:
        out = [banner(self.commit), "#pragma once\n\n",
               '#include "acp/core/extensible_enum.hpp"\n\n',
               "#include <optional>\n#include <string_view>\n\nnamespace acp::schema {\n\n"]
        enums = self.kinds("enum")
        for d in enums:
            enum_name = d.name + "Known" if d.open else d.name
            out.append(doc_lines(d.doc))
            values = ", ".join(cpp for _, cpp in d.values)
            out.append(f"enum class {enum_name} {{ {values} }};\n\n")
            if d.open:
                out.append(f"/// `{d.name}` com alternativa aberta: valores desconhecidos são "
                           f"preservados.\n")
                out.append(f"using {d.name} = core::ExtensibleEnum<{enum_name}>;\n\n")
        out.append("} // namespace acp::schema\n\n")
        for d in enums:
            enum_name = d.name + "Known" if d.open else d.name
            full = f"{NS}::{enum_name}"
            out.append(f"template <>\nstruct acp::core::EnumTraits<{full}> {{\n")
            out.append(f"    static std::optional<{full}> from_wire(std::string_view text) noexcept {{\n")
            for wire, cpp in d.values:
                out.append(f"        if (text == {lit(wire)}) {{\n            return {full}::{cpp};\n        }}\n")
            out.append("        return std::nullopt;\n    }\n")
            out.append(f"    static std::string_view to_wire({full} value) noexcept {{\n"
                       "        switch (value) {\n")
            for wire, cpp in d.values:
                out.append(f"        case {full}::{cpp}:\n            return {lit(wire)};\n")
            out.append("        }\n        return {};\n    }\n};\n\n")
        return "".join(out).rstrip("\n") + "\n"

    def types_hpp(self) -> str:
        out = [banner(self.commit), "#pragma once\n\n",
               '#include "acp/core/raw_json.hpp"\n#include "acp/schema/enums.hpp"\n'
               '#include "acp/schema/ids.hpp"\n\n',
               "#include <cstddef>\n#include <cstdint>\n#include <map>\n#include <optional>\n"
               "#include <string>\n#include <variant>\n#include <vector>\n\n",
               "namespace acp::schema {\n\n"]
        for n in self.order:
            d = self.defs[n]
            out.append(doc_lines(d.doc))
            if d.kind == "struct":
                base = f" : {d.base}" if d.base else ""
                out.append(f"struct {d.name}{base} {{\n")
                for f in d.fields:
                    out.append(doc_lines(f.doc, "    "))
                    t = cpp_type(f.type)
                    if f.optional:
                        out.append(f"    std::optional<{t}> {f.cpp};\n")
                    else:
                        out.append(f"    {t} {f.cpp}{{}};\n")
                if d.embedded:
                    out.append(f"    /// União embutida: seus campos ficam no mesmo objeto JSON.\n")
                    if d.embedded_optional:
                        out.append(f"    std::optional<{d.embedded}> {d.embedded_member};\n")
                    else:
                        out.append(f"    {d.embedded} {d.embedded_member}{{}};\n")
                out.append(f"\n    friend bool operator==(const {d.name}&, const {d.name}&) = default;\n")
                out.append("};\n\n")
            elif d.kind == "unknown":
                out.append(f"struct {d.name} {{\n    /// Valor do discriminador.\n    std::string tag;\n"
                           f"    /// Objeto recebido, inteiro.\n    core::RawJson raw;\n\n"
                           f"    friend bool operator==(const {d.name}&, const {d.name}&) = default;\n"
                           "};\n\n")
            elif d.kind == "union":
                if d.alias_of:
                    out.append(f"using {d.name} = {d.alias_of};\n\n")
                    continue
                alts = [cpp_type(a.type) for a in d.union.alts]
                if d.union.unknown_type:
                    alts.append(d.union.unknown_type)
                out.append(f"using {d.name} = std::variant<{', '.join(alts)}>;\n\n")
            elif d.kind == "prim_union":
                alts = [cpp_type(a.type) for a in d.union.alts]
                out.append(f"using {d.name} = std::variant<{', '.join(alts)}>;\n\n")
        out.append("} // namespace acp::schema\n")
        return "".join(out)

    def codecs_hpp(self) -> str:
        out = [banner(self.commit), "#pragma once\n\n",
               '#include "acp/rpc/codec.hpp"\n#include "acp/schema/types.hpp"\n\n',
               "// Especializações de rpc::Codec para os tipos do schema, definidas em src/schema.\n\n",
               "// NOLINTNEXTLINE(cppcoreguidelines-macro-usage): declarações repetitivas\n"
               "#define ACP_SCHEMA_DECLARE_CODEC(T)                                                  \\\n"
               "    template <>                                                                    \\\n"
               "    struct acp::rpc::Codec<T> {                                                    \\\n"
               "        static core::Result<T> decode(const JsonValue& json, DecodeContext& context); \\\n"
               "        static void encode(const T& value, JsonValue& json);                       \\\n"
               "    };\n\n"]
        for n in self.codec_types():
            out.append(f"ACP_SCHEMA_DECLARE_CODEC({NS}::{n})\n")
        out.append("\n#undef ACP_SCHEMA_DECLARE_CODEC\n")
        return "".join(out)

    def methods_hpp(self) -> str:
        out = [banner(self.commit), "#pragma once\n\n",
               '#include "acp/rpc/method.hpp"\n#include "acp/schema/codecs.hpp"\n'
               '#include "acp/schema/types.hpp"\n\n',
               "// Descritores dos métodos do ACP v1 (padrão P3). Nenhum nome de método aparece fora\n"
               "// deste arquivo. `agent` agrupa os métodos que o agente trata (cliente -> agente);\n"
               "// `client`, os que o cliente trata; `protocol`, os de ambos.\n\n"]
        for group in ("agent", "client", "protocol"):
            out.append(f"namespace acp::schema::methods::{group} {{\n\n")
            for m in self.methods:
                if m.group != group:
                    continue
                if m.result:
                    out.append(f"inline constexpr rpc::Method<{m.params}, {m.result}> {m.cpp}{{{lit(m.wire)}}};\n")
                else:
                    out.append(f"inline constexpr rpc::Notification<{m.params}> {m.cpp}{{{lit(m.wire)}}};\n")
            out.append(f"\n}} // namespace acp::schema::methods::{group}\n\n")
        return "".join(out).rstrip("\n") + "\n"

    def schema_hpp(self) -> str:
        return (banner(self.commit) + "#pragma once\n\n"
                "// Todos os tipos, codecs e descritores do ACP v1.\n\n"
                '#include "acp/schema/codecs.hpp"   // IWYU pragma: export\n'
                '#include "acp/schema/enums.hpp"    // IWYU pragma: export\n'
                '#include "acp/schema/ids.hpp"      // IWYU pragma: export\n'
                '#include "acp/schema/methods.hpp"  // IWYU pragma: export\n'
                '#include "acp/schema/types.hpp"    // IWYU pragma: export\n')

    # --- codecs privados ------------------------------------------------------------------------

    def support_hpp(self) -> str:
        decls = []
        for n in self.order:
            d = self.defs[n]
            if d.kind == "union" and d.alias_of:
                continue
            decls.append(f"bool decode_value(const Json& json, {n}& out, Decoder& d);\n"
                         f"void encode_value(const {n}& value, Json& json);\n")
        return banner(self.commit) + SUPPORT_HEAD + "".join(decls) + SUPPORT_TAIL

    def struct_codec(self, d: Def) -> str:
        n = d.name
        out = [f"bool decode_value(const Json& json, {n}& out, Decoder& d) {{\n"]
        if d.base:
            out.append(f"    if (!decode_value(json, static_cast<{d.base}&>(out), d)) {{\n        return false;\n    }}\n")
        else:
            out.append("    if (!json.is_object()) {\n        return d.fail(\"esperado objeto\");\n    }\n")
            if not d.fields and not d.embedded:
                out.append("    (void)out;\n")
        for f in d.fields:
            flags = self.flags(f)
            fn = "read_optional" if f.optional else "read_required"
            out.append(f"    if (!{fn}(json, {lit(f.wire)}, out.{f.cpp}, d, {flags})) {{\n        return false;\n    }}\n")
        if d.embedded:
            target = self.defs[d.embedded]
            key = (self.defs[target.alias_of] if target.alias_of else target).union.tag_key
            flags = f"FieldFlags{{.default_on_error = {str(d.embedded_default_on_error).lower()}}}"
            if d.embedded_optional:
                out.append(f"    if (!read_embedded_optional(json, {lit(key)}, out.{d.embedded_member}, d, {flags})) {{\n        return false;\n    }}\n")
            else:
                out.append(f"    if (!decode_value(json, out.{d.embedded_member}, d)) {{\n        return false;\n    }}\n")
        out.append("    return true;\n}\n\n")
        out.append(f"void encode_value(const {n}& value, Json& json) {{\n")
        if d.base:
            out.append(f"    encode_value(static_cast<const {d.base}&>(value), json);\n")
        else:
            out.append("    json = Json::object();\n")
            if not d.fields and not d.embedded:
                out.append("    (void)value;\n")
        for f in d.fields:
            fn = "write_optional" if f.optional else "write_field"
            out.append(f"    {fn}(json, {lit(f.wire)}, value.{f.cpp});\n")
        if d.embedded:
            if d.embedded_optional:
                out.append(f"    if (value.{d.embedded_member}.has_value()) {{\n"
                           f"        merge_into(json, value.{d.embedded_member}.value());\n    }}\n")
            else:
                out.append(f"    merge_into(json, value.{d.embedded_member});\n")
        out.append("}\n\n")
        return "".join(out)

    @staticmethod
    def flags(f) -> str:
        parts = []
        if f.default_on_error:
            parts.append(".default_on_error = true")
        if f.skip_invalid_items:
            parts.append(".skip_invalid_items = true")
        if f.default_on_null:
            parts.append(".default_on_null = true")
        return "FieldFlags{" + ", ".join(parts) + "}"

    def unknown_codec(self, d: Def) -> str:
        key = self.unknown_key[d.name]
        return (f"bool decode_value(const Json& json, {d.name}& out, Decoder& d) {{\n"
                f"    const auto tag = json.is_object() ? json.find({lit(key)}) : json.end();\n"
                "    if (!json.is_object() || tag == json.end() || !tag->is_string()) {\n"
                "        return d.fail(\"esperado objeto com discriminador\");\n    }\n"
                "    out.tag = tag->get<std::string>();\n"
                "    out.raw = core::detail::RawJsonAccess::from_json(json);\n    return true;\n}\n\n"
                f"void encode_value(const {d.name}& value, Json& json) {{\n"
                "    json = core::detail::RawJsonAccess::to_json(value.raw);\n"
                "    if (!json.is_object()) {\n        json = Json::object();\n    }\n"
                f"    json[{lit(key)}] = value.tag;\n}}\n\n")

    def union_codec(self, d: Def) -> str:
        spec = d.union
        n = d.name
        key = spec.tag_key
        tagged = [a for a in spec.alts if a.tag is not None]
        untagged = [a for a in spec.alts if a.tag is None]
        out = [f"bool decode_value(const Json& json, {n}& out, Decoder& d) {{\n"]
        if key:
            out.append("    if (!json.is_object()) {\n        return d.fail(\"esperado objeto\");\n    }\n")
            out.append(f"    const auto tag_it = json.find({lit(key)});\n")
            out.append("    if (tag_it != json.end() && tag_it->is_string()) {\n"
                       "        const auto& tag = tag_it->get_ref<const std::string&>();\n")
            for a in tagged:
                t = cpp_type(a.type)
                out.append(f"        if (tag == {lit(a.tag)}) {{\n"
                           f"            {t} value{{}};\n"
                           "            if (!decode_value(json, value, d)) {\n                return false;\n            }\n"
                           f"            out.template emplace<{t}>(std::move(value));\n"
                           "            return true;\n        }\n")
            if spec.unknown_type:
                out.append(f"        {spec.unknown_type} unknown{{}};\n"
                           "        if (!decode_value(json, unknown, d)) {\n            return false;\n        }\n"
                           f"        out.template emplace<{spec.unknown_type}>(std::move(unknown));\n"
                           "        return true;\n")
            elif not untagged:
                out.append(f"        const PathScope scope{{d.ctx, {lit(key)}}};\n"
                           "        return d.fail(\"valor de discriminador desconhecido\");\n")
            out.append("    }\n")
        for a in untagged:
            t = cpp_type(a.type)
            out.append("    {\n        const auto mark = d.ctx.warning_count();\n"
                       f"        {t} value{{}};\n"
                       "        if (decode_value(json, value, d)) {\n"
                       f"            out.template emplace<{t}>(std::move(value));\n"
                       "            return true;\n        }\n"
                       "        d.error.reset();\n        d.ctx.drop_warnings_from(mark);\n    }\n")
        if untagged:
            out.append("    return d.fail(\"nenhuma alternativa da união corresponde\");\n}\n\n")
        else:
            out.append(f"    const PathScope scope{{d.ctx, {lit(key)}}};\n"
                       "    return d.fail(\"discriminador ausente\");\n}\n\n")
        # encode
        out.append(f"void encode_value(const {n}& value, Json& json) {{\n"
                   "    std::visit(\n        [&json](const auto& alt) {\n"
                   "            using A = std::decay_t<decltype(alt)>;\n")
        first = True
        for a in spec.alts:
            t = cpp_type(a.type)
            kw = "if" if first else "} else if"
            first = False
            out.append(f"            {kw} constexpr (std::is_same_v<A, {t}>) {{\n"
                       "                encode_value(alt, json);\n")
            if a.tag is not None:
                out.append(f"                json[{lit(key)}] = {lit(a.tag)};\n")
        if spec.unknown_type:
            out.append(f"            }} else if constexpr (std::is_same_v<A, {spec.unknown_type}>) {{\n"
                       "                encode_value(alt, json);\n")
        out.append("            }\n        },\n        value);\n}\n\n")
        return "".join(out)

    def prim_union_codec(self, d: Def) -> str:
        n = d.name
        checks = {
            "std::nullptr_t": "json.is_null()",
            "bool": "json.is_boolean()",
            "std::string": "json.is_string()",
            "double": "json.is_number()",
        }
        alts = [cpp_type(a.type) for a in d.union.alts]
        # inteiros antes de double: 1 é inteiro, 1.5 é double
        ordered = sorted(alts, key=lambda t: 0 if t.startswith("std::int") or t.startswith("std::uint") else 1)
        out = [f"bool decode_value(const Json& json, {n}& out, Decoder& d) {{\n"]
        for t in ordered:
            if t.startswith("std::vector"):
                cond = "json.is_array()"
            elif t.startswith("std::int") or t.startswith("std::uint"):
                cond = "json.is_number_integer()"
            else:
                cond = checks[t]
            out.append(f"    if ({cond}) {{\n        {t} value{{}};\n"
                       "        if (!decode_value(json, value, d)) {\n            return false;\n        }\n"
                       f"        out.template emplace<{t}>(std::move(value));\n        return true;\n    }}\n")
        out.append("    return d.fail(\"tipo JSON não corresponde a nenhuma alternativa\");\n}\n\n")
        out.append(f"void encode_value(const {n}& value, Json& json) {{\n"
                   "    std::visit([&json](const auto& alt) { encode_value(alt, json); }, value);\n}\n\n")
        return "".join(out)

    def codec_cpp_files(self, parts: int = 4) -> dict[str, str]:
        bodies: list[str] = []
        for n in self.order:
            d = self.defs[n]
            if d.kind == "struct":
                bodies.append(self.struct_codec(d))
            elif d.kind == "unknown":
                bodies.append(self.unknown_codec(d))
            elif d.kind == "union" and not d.alias_of:
                bodies.append(self.union_codec(d))
            elif d.kind == "prim_union":
                bodies.append(self.prim_union_codec(d))
        codec_names = self.codec_types()
        files = {}
        for i in range(parts):
            chunk = bodies[i::parts]
            publics = codec_names[i::parts]
            text = [banner(self.commit), '#include "schema/codec_support.hpp"\n\n',
                    "namespace acp::schema::detail {\n\n", *chunk,
                    "} // namespace acp::schema::detail\n\n"]
            for name in publics:
                text.append(f"ACP_SCHEMA_DEFINE_CODEC({NS}::{name})\n")
            files[f"src/schema/codecs_{i + 1}.cpp"] = "".join(text)
        return files

    # --- teste de round-trip ------------------------------------------------------------------

    def sample_expr(self, t: TypeRef) -> str:
        if isinstance(t, TPrim):
            if t.name == "string":
                return 'std::string{"s"}'
            if t.name == "bool":
                return "true"
            if t.name == "double":
                return "1.5"
            return f"static_cast<{INT_FORMATS[t.name]}>(7)"
        if isinstance(t, TRaw):
            return "raw_sample()"
        if isinstance(t, TNull):
            return "nullptr"
        if isinstance(t, TVector):
            return f"{cpp_type(t, True)}{{{self.sample_expr(t.item)}}}"
        if isinstance(t, TMap):
            return f"{cpp_type(t, True)}{{{{\"k\", {self.sample_expr(t.value)}}}}}"
        d = self.defs[t.name]
        q = f"{NS}::{d.name}"
        if d.kind == "id":
            return f'{q}{{"id-1"}}'
        if d.kind == "int_alias":
            return f"static_cast<{q}>(7)"
        if d.kind == "raw_alias":
            return "raw_sample()"
        if d.kind == "enum":
            if d.open:
                return f'{q}::from_wire("x_future")'
            return f"{q}::{d.values[-1][1]}"
        if d.kind in ("struct", "unknown"):
            return f"full_{d.name}()"
        if d.kind in ("union", "prim_union"):
            return f"all_{d.alias_of or d.name}().front()"
        raise TypeError(d.kind)

    def roundtrip_test(self) -> str:
        out = [banner(self.commit),
               "// T3.7: decode(encode(x)) == x para todos os tipos gerados (REQ-SCH-7).\n\n",
               '#include "acp/schema/schema.hpp"\n\n#include "core/json_impl.hpp"\n\n',
               "#include <catch2/catch_test_macros.hpp>\n\n#include <string>\n#include <vector>\n\n",
               "namespace {\n\n",
               "acp::core::RawJson raw_sample() {\n"
               "    return acp::core::RawJson::parse(R\"({\"k\":[1,\"v\",{\"n\":null}]})\").value();\n}\n\n",
               "template <class T>\nvoid check_roundtrip(const T& value) {\n"
               "    acp::rpc::JsonValue json;\n    acp::rpc::Codec<T>::encode(value, json);\n"
               "    acp::rpc::DecodeContext context;\n"
               "    auto back = acp::rpc::Codec<T>::decode(json, context);\n"
               "    INFO(json.json.dump());\n    REQUIRE(back.has_value());\n"
               "    CHECK(*back == value);\n    CHECK(context.warnings().empty());\n}\n\n"]
        # declarações
        for n in self.order:
            d = self.defs[n]
            if d.kind in ("struct", "unknown"):
                out.append(f"{NS}::{n} full_{n}();\n")
            elif (d.kind == "union" and not d.alias_of) or d.kind == "prim_union":
                out.append(f"std::vector<{NS}::{n}> all_{n}();\n")
        out.append("\n")
        for n in self.order:
            d = self.defs[n]
            q = f"{NS}::{n}"
            if d.kind == "struct":
                out.append(f"{q} full_{n}() {{\n    {q} value{{}};\n")
                if d.base:
                    out.append(f"    static_cast<{NS}::{d.base}&>(value) = full_{d.base}();\n")
                for f in d.fields:
                    out.append(f"    value.{f.cpp} = {self.sample_expr(f.type)};\n")
                if d.embedded:
                    target = d.embedded if not self.defs[d.embedded].alias_of else self.defs[d.embedded].alias_of
                    out.append(f"    value.{d.embedded_member} = all_{target}().front();\n")
                out.append("    return value;\n}\n\n")
            elif d.kind == "unknown":
                key = self.unknown_key[n]
                raw = json.dumps({key: "x_unknown", "extra": 1}, sort_keys=True)
                out.append(f"{q} full_{n}() {{\n    {q} value{{}};\n    value.tag = \"x_unknown\";\n"
                           f"    value.raw = acp::core::RawJson::parse({lit(raw)}).value();\n"
                           "    return value;\n}\n\n")
            elif (d.kind == "union" and not d.alias_of) or d.kind == "prim_union":
                items = []
                for a in d.union.alts:
                    t = cpp_type(a.type, True)
                    items.append(f"{q}{{std::in_place_type<{t}>, {self.sample_expr(a.type)}}}")
                if d.kind == "union" and d.union.unknown_type:
                    u = d.union.unknown_type
                    items.append(f"{q}{{std::in_place_type<{NS}::{u}>, full_{u}()}}")
                out.append(f"std::vector<{q}> all_{n}() {{\n    return {{\n")
                for it in items:
                    out.append(f"        {it},\n")
                out.append("    };\n}\n\n")
        out.append("} // namespace\n\n")
        for n in self.order:
            d = self.defs[n]
            if d.kind in ("struct", "unknown"):
                default_check = f"    check_roundtrip({NS}::{n}{{}});\n" if d.kind == "struct" else ""
                out.append(f'TEST_CASE("roundtrip {n}", "[schema][roundtrip]") {{\n'
                           f"    check_roundtrip(full_{n}());\n{default_check}}}\n\n")
            elif (d.kind == "union" and not d.alias_of) or d.kind == "prim_union":
                out.append(f'TEST_CASE("roundtrip {n}", "[schema][roundtrip]") {{\n'
                           f"    for (const auto& value : all_{n}()) {{\n        check_roundtrip(value);\n    }}\n}}\n\n")
        for d in self.kinds("enum"):
            q = f"{NS}::{d.name}"
            known = f"{NS}::{d.name}Known" if d.open else q
            out.append(f'TEST_CASE("roundtrip {d.name}", "[schema][roundtrip]") {{\n')
            for _, cpp in d.values:
                out.append(f"    check_roundtrip({q}{{{known}::{cpp}}});\n")
            if d.open:
                out.append(f'    check_roundtrip({q}::from_wire("x_future"));\n')
            out.append("}\n\n")
        return "".join(out).rstrip("\n") + "\n"

    def all_files(self) -> dict[str, str]:
        files = {
            "include/acp/schema/ids.hpp": self.ids_hpp(),
            "include/acp/schema/enums.hpp": self.enums_hpp(),
            "include/acp/schema/types.hpp": self.types_hpp(),
            "include/acp/schema/codecs.hpp": self.codecs_hpp(),
            "include/acp/schema/methods.hpp": self.methods_hpp(),
            "include/acp/schema/schema.hpp": self.schema_hpp(),
            "src/schema/codec_support.hpp": self.support_hpp(),
            "tests/unit/schema/roundtrip_test.cpp": self.roundtrip_test(),
        }
        files.update(self.codec_cpp_files())
        return files


SUPPORT_HEAD = r"""#pragma once

// Funções de codec dos tipos do schema. Privado de acp::protocol.

#include "acp/core/extensible_enum.hpp"
#include "acp/core/raw_json.hpp"
#include "acp/core/strong_id.hpp"
#include "acp/rpc/codec.hpp"
#include "acp/schema/codecs.hpp"
#include "acp/schema/types.hpp"

#include "core/json_impl.hpp"

#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

namespace acp::schema::detail {

using Json = core::detail::Json;

/// Estado de uma decodificação: o contexto público e o primeiro erro encontrado.
struct Decoder {
    rpc::DecodeContext& ctx;
    std::optional<core::Error> error;

    bool fail(std::string_view reason) {
        if (!error) {
            error = ctx.error(reason);
        }
        return false;
    }
};

/// Entra num campo ou item enquanto existir.
class PathScope {
public:
    PathScope(rpc::DecodeContext& ctx, std::string_view key) : ctx_(ctx) { ctx_.push(key); }
    PathScope(rpc::DecodeContext& ctx, std::size_t index) : ctx_(ctx) { ctx_.push(index); }
    PathScope(const PathScope&) = delete;
    PathScope(PathScope&&) = delete;
    PathScope& operator=(const PathScope&) = delete;
    PathScope& operator=(PathScope&&) = delete;
    ~PathScope() { ctx_.pop(); }

private:
    rpc::DecodeContext& ctx_;
};

/// Anotações x-deserialize-* de um campo (seção 7.1).
struct FieldFlags {
    bool default_on_error = false;
    bool skip_invalid_items = false;
    bool default_on_null = false;
};

// --- Primitivos ------------------------------------------------------------------------------

inline bool decode_value(const Json& json, std::string& out, Decoder& d) {
    if (!json.is_string()) {
        return d.fail("esperado string");
    }
    out = json.get<std::string>();
    return true;
}

inline bool decode_value(const Json& json, bool& out, Decoder& d) {
    if (!json.is_boolean()) {
        return d.fail("esperado booleano");
    }
    out = json.get<bool>();
    return true;
}

inline bool decode_value(const Json& json, double& out, Decoder& d) {
    if (!json.is_number()) {
        return d.fail("esperado número");
    }
    out = json.get<double>();
    return true;
}

inline bool decode_value(const Json& json, core::RawJson& out, Decoder& /*d*/) {
    out = core::detail::RawJsonAccess::from_json(json);
    return true;
}

inline bool decode_value(const Json& json, std::nullptr_t& out, Decoder& d) {
    if (!json.is_null()) {
        return d.fail("esperado null");
    }
    out = nullptr;
    return true;
}

inline void encode_value(const std::string& value, Json& json) {
    json = value;
}
inline void encode_value(bool value, Json& json) {
    json = value;
}
inline void encode_value(double value, Json& json) {
    json = value;
}
inline void encode_value(const core::RawJson& value, Json& json) {
    json = core::detail::RawJsonAccess::to_json(value);
}
inline void encode_value(std::nullptr_t /*value*/, Json& json) {
    json = nullptr;
}

// --- Tipos gerados ---------------------------------------------------------------------------

"""

SUPPORT_TAIL = r"""
// --- Templates -------------------------------------------------------------------------------

template <class I>
    requires(std::is_integral_v<I> && !std::is_same_v<I, bool>)
bool decode_value(const Json& json, I& out, Decoder& d);
template <class E>
    requires std::is_enum_v<E>
bool decode_value(const Json& json, E& out, Decoder& d);
template <class Tag>
bool decode_value(const Json& json, core::StrongId<Tag>& out, Decoder& d);
template <class E>
bool decode_value(const Json& json, core::ExtensibleEnum<E>& out, Decoder& d);
template <class T>
bool decode_value(const Json& json, std::vector<T>& out, Decoder& d);
template <class T>
bool decode_value(const Json& json, std::map<std::string, T>& out, Decoder& d);

template <class I>
    requires(std::is_integral_v<I> && !std::is_same_v<I, bool>)
void encode_value(I value, Json& json);
template <class E>
    requires std::is_enum_v<E>
void encode_value(E value, Json& json);
template <class Tag>
void encode_value(const core::StrongId<Tag>& value, Json& json);
template <class E>
void encode_value(const core::ExtensibleEnum<E>& value, Json& json);
template <class T>
void encode_value(const std::vector<T>& value, Json& json);
template <class T>
void encode_value(const std::map<std::string, T>& value, Json& json);

template <class I>
    requires(std::is_integral_v<I> && !std::is_same_v<I, bool>)
bool decode_value(const Json& json, I& out, Decoder& d) {
    if (json.is_number_unsigned()) {
        const auto value = json.get<std::uint64_t>();
        if (value > static_cast<std::uint64_t>(std::numeric_limits<I>::max())) {
            return d.fail("inteiro fora da faixa");
        }
        out = static_cast<I>(value);
        return true;
    }
    if (json.is_number_integer()) {
        const auto value = json.get<std::int64_t>();
        if constexpr (std::is_unsigned_v<I>) {
            if (value < 0 || static_cast<std::uint64_t>(value) > std::numeric_limits<I>::max()) {
                return d.fail("inteiro fora da faixa");
            }
        } else {
            if (value < static_cast<std::int64_t>(std::numeric_limits<I>::min())
                || value > static_cast<std::int64_t>(std::numeric_limits<I>::max())) {
                return d.fail("inteiro fora da faixa");
            }
        }
        out = static_cast<I>(value);
        return true;
    }
    return d.fail("esperado inteiro");
}

template <class E>
    requires std::is_enum_v<E>
bool decode_value(const Json& json, E& out, Decoder& d) {
    if (!json.is_string()) {
        return d.fail("esperado string");
    }
    const auto known = core::EnumTraits<E>::from_wire(json.get_ref<const std::string&>());
    if (!known.has_value()) {
        return d.fail("valor de enum desconhecido");
    }
    out = known.value();
    return true;
}

template <class Tag>
bool decode_value(const Json& json, core::StrongId<Tag>& out, Decoder& d) {
    if (!json.is_string()) {
        return d.fail("esperado string");
    }
    out = core::StrongId<Tag>{json.get<std::string>()};
    return true;
}

template <class E>
bool decode_value(const Json& json, core::ExtensibleEnum<E>& out, Decoder& d) {
    if (!json.is_string()) {
        return d.fail("esperado string");
    }
    out = core::ExtensibleEnum<E>::from_wire(json.get_ref<const std::string&>());
    return true;
}

template <class T>
bool decode_value(const Json& json, std::vector<T>& out, Decoder& d) {
    if (!json.is_array()) {
        return d.fail("esperado array");
    }
    out.clear();
    out.reserve(json.size());
    for (std::size_t i = 0; i < json.size(); ++i) {
        const PathScope scope{d.ctx, i};
        T item{};
        if (!decode_value(json[i], item, d)) {
            return false;
        }
        out.push_back(std::move(item));
    }
    return true;
}

/// x-deserialize-skip-invalid-items: item inválido é descartado com aviso.
template <class T>
bool decode_vector_skipping(const Json& json, std::vector<T>& out, Decoder& d) {
    if (!json.is_array()) {
        return d.fail("esperado array");
    }
    out.clear();
    for (std::size_t i = 0; i < json.size(); ++i) {
        const PathScope scope{d.ctx, i};
        const auto mark = d.ctx.warning_count();
        T item{};
        if (decode_value(json[i], item, d)) {
            out.push_back(std::move(item));
        } else {
            d.error.reset();
            d.ctx.drop_warnings_from(mark);
            d.ctx.warn("item inválido descartado (x-deserialize-skip-invalid-items)");
        }
    }
    return true;
}

template <class T>
bool decode_value(const Json& json, std::map<std::string, T>& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    out.clear();
    for (const auto& [key, item] : json.items()) {
        const PathScope scope{d.ctx, key};
        T value{};
        if (!decode_value(item, value, d)) {
            return false;
        }
        out.emplace(key, std::move(value));
    }
    return true;
}

template <class I>
    requires(std::is_integral_v<I> && !std::is_same_v<I, bool>)
void encode_value(I value, Json& json) {
    json = value;
}

template <class E>
    requires std::is_enum_v<E>
void encode_value(E value, Json& json) {
    json = core::EnumTraits<E>::to_wire(value);
}

template <class Tag>
void encode_value(const core::StrongId<Tag>& value, Json& json) {
    json = value.value();
}

template <class E>
void encode_value(const core::ExtensibleEnum<E>& value, Json& json) {
    json = value.wire();
}

template <class T>
void encode_value(const std::vector<T>& value, Json& json) {
    json = Json::array();
    for (const auto& item : value) {
        Json element;
        encode_value(item, element);
        json.push_back(std::move(element));
    }
}

template <class T>
void encode_value(const std::map<std::string, T>& value, Json& json) {
    json = Json::object();
    for (const auto& [key, item] : value) {
        encode_value(item, json[key]);
    }
}

// --- Campos ----------------------------------------------------------------------------------

template <class T>
struct is_vector : std::false_type {};
template <class T>
struct is_vector<std::vector<T>> : std::true_type {};

template <class T>
bool read_present(const Json& json, T& out, Decoder& d, FieldFlags flags) {
    const auto mark = d.ctx.warning_count();
    bool ok = false;
    if constexpr (is_vector<T>::value) {
        ok = flags.skip_invalid_items ? decode_vector_skipping(json, out, d)
                                      : decode_value(json, out, d);
    } else {
        ok = decode_value(json, out, d);
    }
    if (!ok && flags.default_on_error) {
        d.error.reset();
        d.ctx.drop_warnings_from(mark);
        d.ctx.warn("valor inválido substituído pelo padrão (x-deserialize-default-on-error)");
        out = T{};
        return true;
    }
    return ok;
}

template <class T>
bool read_required(const Json& object, std::string_view key, T& out, Decoder& d,
                   FieldFlags flags) {
    const PathScope scope{d.ctx, key};
    const auto it = object.find(key);
    if (it == object.end()) {
        if (flags.default_on_error) {
            d.ctx.warn("campo obrigatório ausente; usando o padrão (x-deserialize-default-on-error)");
            out = T{};
            return true;
        }
        return d.fail("campo obrigatório ausente");
    }
    if (it->is_null() && flags.default_on_null) {
        out = T{};
        return true;
    }
    return read_present(*it, out, d, flags);
}

template <class T>
bool read_optional(const Json& object, std::string_view key, std::optional<T>& out, Decoder& d,
                   FieldFlags flags) {
    const auto it = object.find(key);
    if (it == object.end() || it->is_null()) {
        out.reset();
        return true;
    }
    const PathScope scope{d.ctx, key};
    const auto mark = d.ctx.warning_count();
    T value{};
    if (read_present(*it, value, d, FieldFlags{.skip_invalid_items = flags.skip_invalid_items})) {
        out = std::move(value);
        return true;
    }
    if (flags.default_on_error) {
        d.error.reset();
        d.ctx.drop_warnings_from(mark);
        d.ctx.warn("valor inválido descartado (x-deserialize-default-on-error)");
        out.reset();
        return true;
    }
    return false;
}

/// União embutida opcional: ausente quando o discriminador está ausente ou é null.
template <class U>
bool read_embedded_optional(const Json& object, std::string_view key, std::optional<U>& out,
                            Decoder& d, FieldFlags flags) {
    const auto it = object.find(key);
    if (it == object.end() || it->is_null()) {
        out.reset();
        return true;
    }
    const auto mark = d.ctx.warning_count();
    U value{};
    if (decode_value(object, value, d)) {
        out = std::move(value);
        return true;
    }
    if (flags.default_on_error) {
        d.error.reset();
        d.ctx.drop_warnings_from(mark);
        const PathScope scope{d.ctx, key};
        d.ctx.warn("valor inválido descartado (x-deserialize-default-on-error)");
        out.reset();
        return true;
    }
    return false;
}

template <class T>
void write_field(Json& object, std::string_view key, const T& value) {
    encode_value(value, object[std::string{key}]);
}

/// Opcionais vazios são omitidos; nunca se emite null (REQ-SCH-6).
template <class T>
void write_optional(Json& object, std::string_view key, const std::optional<T>& value) {
    if (value.has_value()) {
        encode_value(value.value(), object[std::string{key}]);
    }
}

/// Codifica uma união embutida e copia seus campos para `object`.
template <class U>
void merge_into(Json& object, const U& value) {
    Json fields;
    encode_value(value, fields);
    if (fields.is_object()) {
        for (auto& [key, item] : fields.items()) {
            if (!object.contains(key)) {
                object[key] = std::move(item);
            }
        }
    }
}

} // namespace acp::schema::detail

// NOLINTNEXTLINE(cppcoreguidelines-macro-usage): definições repetitivas
#define ACP_SCHEMA_DEFINE_CODEC(T)                                                            \
    acp::core::Result<T> acp::rpc::Codec<T>::decode(const JsonValue& json,                     \
                                                    DecodeContext& context) {                  \
        T out{};                                                                               \
        acp::schema::detail::Decoder decoder{context, std::nullopt};                           \
        if (!acp::schema::detail::decode_value(json.json, out, decoder)) {                     \
            return std::unexpected(decoder.error.value_or(context.error("valor inválido")));   \
        }                                                                                      \
        return out;                                                                            \
    }                                                                                          \
    void acp::rpc::Codec<T>::encode(const T& value, JsonValue& json) {                         \
        acp::schema::detail::encode_value(value, json.json);                                   \
    }
"""
