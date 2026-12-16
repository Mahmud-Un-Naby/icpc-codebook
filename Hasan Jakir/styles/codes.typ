// Formatter and coloring scheme for the `codes/` folder

#let default_ext = ".cpp"
#let lang = "cpp"
#let target_chars = 63     // Matches KACTL's ~58-60 char columns; update trd-format.config.jsonc & VS Code to match
#let max_code_size = 6.3pt // Keeps code in the 6.0pt-6.5pt sweet spot
#let tab_size = 2          // Matches codes/trd-format.config.jsonc & VS Code editor.tabSize
#let leading = 0.48em      // Slightly tighter line spacing (was 0.55em)

// Condensed monospace fonts scoped to code only so maths.typ & documents.typ stay unchanged
#let code_mono_fonts = (
  "Iosevka Fixed",
  // "Iosevka",
  // "Inconsolata",
  // "Consolas",
  // "Courier New",
  // "Liberation Mono",
  // "DejaVu Sans Mono",
)

// If template.cpp is NOT listed in order.txt, put its path here, e.g.:
// #let extra_type_files = ("codes/template.cpp",)
#let extra_type_files = ()

#let palette = (
  foreground: "#000000",
  delimiters: "#52525B",
  operators: "#854D0E",
  control: "#B91C1C",
  preprocessor: "#9D174D",
  types: "#1D4ED8",
  functions: "#000000",
  literals: "#166534",
  comments: "#6B7280",
)

#let colors = (
  heading_bg: black,
  heading_fg: white,
  toc_fg: black,
  foreground: rgb(palette.foreground),
  delimiters: rgb(palette.delimiters),
  operators: rgb(palette.operators),
  control: rgb(palette.control),
  preprocessor: rgb(palette.preprocessor),
  types: rgb(palette.types),
  functions: rgb(palette.functions),
  literals: rgb(palette.literals),
  comments: rgb(palette.comments),
)

#let theme = bytes(
  "<?xml version=\"1.0\" encoding=\"UTF-8\"?>
<!DOCTYPE plist PUBLIC \"-//Apple//DTD PLIST 1.0//EN\" \"http://www.apple.com/DTDs/PropertyList-1.0.dtd\">
<plist version=\"1.0\">
<dict>
  <key>name</key>
  <string>TRD Print Light</string>
  <key>settings</key>
  <array>
    <dict>
      <key>settings</key>
      <dict>
        <key>foreground</key>
        <string>" + palette.foreground + "</string>
      </dict>
    </dict>
    <dict>
      <key>name</key>
      <string>Delimiters</string>
      <key>scope</key>
      <string>punctuation</string>
      <key>settings</key>
      <dict>
        <key>foreground</key>
        <string>" + palette.delimiters + "</string>
      </dict>
    </dict>
    <dict>
      <key>name</key>
      <string>Operators</string>
      <key>scope</key>
      <string>keyword.operator, punctuation.accessor</string>
      <key>settings</key>
      <dict>
        <key>foreground</key>
        <string>" + palette.operators + "</string>
      </dict>
    </dict>
    <dict>
      <key>name</key>
      <string>Control Keywords</string>
      <key>scope</key>
      <string>keyword.control</string>
      <key>settings</key>
      <dict>
        <key>foreground</key>
        <string>" + palette.control + "</string>
      </dict>
    </dict>
    <dict>
      <key>name</key>
      <string>Preprocessor Directives</string>
      <key>scope</key>
      <string>keyword.control.directive, punctuation.definition.directive</string>
      <key>settings</key>
      <dict>
        <key>foreground</key>
        <string>" + palette.preprocessor + "</string>
      </dict>
    </dict>
    <dict>
      <key>name</key>
      <string>Data Types and Qualifiers</string>
      <key>scope</key>
      <string>storage.type, storage.modifier, keyword.declaration, keyword.other.using, keyword.other.typedef, keyword.other.namespace, support.type, support.class, support.struct, support.enum, entity.name.type, entity.name.class, entity.name.struct, entity.name.enum, entity.name.union, entity.other.inherited-class</string>
      <key>settings</key>
      <dict>
        <key>foreground</key>
        <string>" + palette.types + "</string>
      </dict>
    </dict>
    <dict>
      <key>name</key>
      <string>Functions and Methods</string>
      <key>scope</key>
      <string>entity.name.function, variable.function, support.function</string>
      <key>settings</key>
      <dict>
        <key>foreground</key>
        <string>" + palette.functions + "</string>
      </dict>
    </dict>
    <dict>
      <key>name</key>
      <string>All Literals</string>
      <key>scope</key>
      <string>constant.numeric, constant.language, constant.character, constant.character.escape, string, punctuation.definition.string, punctuation.separator.decimal, punctuation.separator.numeric</string>
      <key>settings</key>
      <dict>
        <key>foreground</key>
        <string>" + palette.literals + "</string>
      </dict>
    </dict>
    <dict>
      <key>name</key>
      <string>Comments</string>
      <key>scope</key>
      <string>comment, punctuation.definition.comment</string>
      <key>settings</key>
      <dict>
        <key>foreground</key>
        <string>" + palette.comments + "</string>
      </dict>
    </dict>
  </array>
</dict>
</plist>"
)

#let skip_colors = (
  colors.comments,
  colors.literals,
  colors.preprocessor,
  colors.control,
  colors.operators,
  colors.delimiters,
  colors.types,
)

// Extract structs/classes/enums/unions & type aliases (including from template.cpp)
#let cpp_reserved = (
  "alignas", "alignof", "and", "and_eq", "asm", "auto", "bitand", "bitor",
  "bool", "break", "case", "catch", "char", "char8_t", "char16_t", "char32_t",
  "class", "compl", "concept", "const", "consteval", "constexpr", "constinit",
  "const_cast", "continue", "co_await", "co_return", "co_yield", "decltype",
  "default", "delete", "do", "double", "dynamic_cast", "else", "enum",
  "explicit", "export", "extern", "false", "final", "float", "for", "friend",
  "goto", "if", "inline", "int", "long", "mutable", "namespace", "new",
  "noexcept", "not", "not_eq", "nullptr", "operator", "or", "or_eq",
  "override", "private", "protected", "public", "register", "reinterpret_cast",
  "requires", "return", "short", "signed", "sizeof", "static", "static_assert",
  "static_cast", "struct", "switch", "template", "this", "thread_local",
  "throw", "true", "try", "typedef", "typeid", "typename", "union", "unsigned",
  "using", "virtual", "void", "volatile", "wchar_t", "while", "xor", "xor_eq",
)

#let stl_types = (
  "vector", "array", "string", "wstring", "u16string", "u32string", "string_view",
  "pair", "tuple", "deque", "list", "forward_list",
  "set", "multiset", "unordered_set", "unordered_multiset",
  "map", "multimap", "unordered_map", "unordered_multimap",
  "stack", "queue", "priority_queue", "bitset", "complex", "valarray",
  "optional", "variant", "shared_ptr", "unique_ptr", "weak_ptr",
  "mt19937", "mt19937_64", "random_device",
  "uniform_int_distribution", "uniform_real_distribution",
  "stringstream", "istringstream", "ostringstream", "ifstream", "ofstream",
  "size_t", "ssize_t", "ptrdiff_t", "intptr_t", "uintptr_t",
  "int8_t", "int16_t", "int32_t", "int64_t",
  "uint8_t", "uint16_t", "uint32_t", "uint64_t",
  "__int128", "__int128_t", "__uint128_t", "__float128",
)

#let strip_cpp_noise(code) = {
  code
    .replace(regex("\\\\\r?\n"), " ")
    .replace(
      regex("(?s)/\\*.*?\\*/|//[^\n]*|\"(?:\\\\.|[^\"\\\\])*\"|'(?:\\\\.|[^'\\\\])*'"),
      m => if m.text.contains("\n") { "\n" } else { " " },
    )
}

#let extract_types(code, seed: (:)) = {
  let clean = strip_cpp_noise(code)
  let found = seed
  let candidates = ()

  // struct / class / enum / union declarations & C-style struct usages
  for m in clean.matches(regex("\\b(?:struct|union|enum(?:\\s+(?:class|struct))?|class)\\s+([A-Za-z_][A-Za-z0-9_]*)(?:\\s*(?:\\{|;|:|<|\\*|&|\\bfinal\\b)|\\s+[A-Za-z_])")) {
    candidates.push(m.captures.at(0))
  }

  // C++ `using Alias = ...;`
  for m in clean.matches(regex("\\busing\\s+([A-Za-z_][A-Za-z0-9_]*)\\s*=")) {
    candidates.push(m.captures.at(0))
  }

  // `typedef ... Alias;`
  for m in clean.matches(regex("\\btypedef\\s+[^;{}]+?\\b([A-Za-z_][A-Za-z0-9_]*)\\s*(?:\\[[^;\\]]*\\]\\s*)?;")) {
    candidates.push(m.captures.at(0))
  }

  // `typedef ... (*Alias)(...);`
  for m in clean.matches(regex("\\btypedef\\b[^;{}]*\\(\\s*\\*\\s*([A-Za-z_][A-Za-z0-9_]*)\\s*\\)\\s*\\([^;]*\\)\\s*;")) {
    candidates.push(m.captures.at(0))
  }

  // `typedef struct/enum/union { ... } Alias;`
  for m in clean.matches(regex("\\btypedef\\s+(?:struct|union|enum)\\b[^{;]*\\{[^}]*\\}\\s*([A-Za-z_][A-Za-z0-9_]*)\\s*;")) {
    candidates.push(m.captures.at(0))
  }

  for name in candidates {
    if name != none and name != "" and not (name in cpp_reserved) {
      found.insert(name, true)
    }
  }

  // `#define` type aliases (e.g., `#define ll long long`, `#define pii pair<int, int>`)
  let builtin_type_lead = regex("^(?:(?:const|volatile|unsigned|signed|long|short|struct|class|enum|union|typename)\\b|(?:void|bool|char|wchar_t|char8_t|char16_t|char32_t|int|float|double|auto|size_t|ssize_t|ptrdiff_t|int8_t|int16_t|int32_t|int64_t|uint8_t|uint16_t|uint32_t|uint64_t|__int128|__uint128_t|__int128_t|__float128)\\b|(?:std::)?(?:string|wstring|u16string|u32string|string_view|pair|tuple|vector|array|deque|list|forward_list|set|multiset|unordered_set|unordered_multiset|map|multimap|unordered_map|unordered_multimap|stack|queue|priority_queue|bitset|complex|valarray|function|optional|variant|any|span|shared_ptr|unique_ptr|weak_ptr)\\b)")
  let define_matches = clean.matches(regex("(?m)^\\s*#\\s*define\\s+([A-Za-z_][A-Za-z0-9_]*)[ \\t]+([^\\n]+)"))
  for _pass in range(3) {
    for m in define_matches {
      let macro = m.captures.at(0)
      let rhs = m.captures.at(1).trim()
      let is_type_alias = if rhs.match(builtin_type_lead) != none {
        true
      } else {
        let lead = rhs.match(regex("^([A-Za-z_][A-Za-z0-9_]*)"))
        lead != none and lead.captures.at(0) in found
      }
      if is_type_alias and macro != none and macro != "" and not (macro in cpp_reserved) {
        found.insert(macro, true)
      }
    }
  }

  found
}

#let extract_tparams(code) = {
  let clean = strip_cpp_noise(code)
  let found = (:)
  for m in clean.matches(regex("\\b(?:class|typename)\\s+([A-Za-z_][A-Za-z0-9_]*)\\s*(?:=|,|>)")) {
    let name = m.captures.at(0)
    if name != none and name != "" and not (name in cpp_reserved) {
      found.insert(name, true)
    }
  }
  found.keys()
}

#let collect_dep_ids(start_id, deps_by_id) = {
  let visited = (:)
  let queue = (start_id,)
  visited.insert(start_id, true)
  let i = 0
  while i < queue.len() {
    let cur = queue.at(i)
    i += 1
    for dep in deps_by_id.at(cur, default: ()) {
      if not (dep in visited) {
        visited.insert(dep, true)
        queue.push(dep)
      }
    }
  }
  visited.keys()
}

#let highlight_types(type_names, body) = {
  if type_names.len() == 0 {
    body
  } else {
    let sorted = type_names.sorted(key: s => -s.len())
    let pat = regex("\\b(?:" + sorted.join("|") + ")\\b")
    show pat: it => context {
      if text.fill in skip_colors {
        it
      } else {
        text(fill: colors.types, it)
      }
    }
    body
  }
}

#let toc_title(entry) = {
  if entry.clean_title.ends-with(".cpp") {
    entry.clean_title.slice(0, -4)
  } else {
    entry.clean_title
  }
}

#let prepare(folder_entries, all_entries, deps_by_id) = {
  let global_type_seed = (:)
  for t in stl_types {
    global_type_seed.insert(t, true)
  }
  for e in folder_entries {
    if lower(e.clean_title).contains("template") {
      global_type_seed = extract_types(e.content, seed: global_type_seed)
    }
  }
  for path in extra_type_files {
    let norm = if path.starts-with("/") { path } else { "/" + path }
    global_type_seed = extract_types(read(norm), seed: global_type_seed)
  }

  let types_by_id = (:)
  for e in folder_entries {
    types_by_id.insert(e.id, extract_types(e.content, seed: global_type_seed).keys())
  }

  (
    global_type_seed: global_type_seed,
    types_by_id: types_by_id,
    deps_by_id: deps_by_id,
  )
}

// KACTL-style Heading (Filename left, line count right, black pill)
#let render_heading(entry, heading_body, doc) = {
  let lc = str(entry.lines) + " lines"
  block(
    width: 100%,
    fill: colors.heading_bg,
    inset: (x: 3pt, y: 1.8pt),
    above: 2.5pt,
    below: 1.5pt,
    sticky: true,
    grid(
      columns: (1fr, auto),
      align: (left + horizon, right + horizon),
      text(font: doc.serif_fonts, fill: colors.heading_fg, weight: "bold", size: 8.5pt, heading_body),
      text(font: doc.mono_fonts, fill: colors.heading_fg, size: 6pt, lc),
    ),
  )
}

#let render(entry, state, doc) = {
  let base_title = entry.id + ". " + entry.clean_title
  let title = if entry.deps.len() > 0 {
    [#base_title \[#entry.deps.join(", ")\]]
  } else {
    [#base_title]
  }

  let merged_types = (:)
  for t in state.global_type_seed.keys() {
    merged_types.insert(t, true)
  }
  for dep_id in collect_dep_ids(entry.id, state.deps_by_id) {
    for t in state.types_by_id.at(dep_id, default: ()) {
      merged_types.insert(t, true)
    }
  }
  for t in extract_tparams(entry.content) {
    merged_types.insert(t, true)
  }

  show heading.where(level: 1): it => render_heading(entry, it.body, doc)
  set raw(tab-size: tab_size, theme: theme)
  show raw: set text(
    font: code_mono_fonts,
    weight: "regular", // KACTL code is standard weight
    ligatures: false,
  )
  // Exact character fit, capped at max_code_size, whitespace-only wrapping
  show raw.where(block: true): it => context {
    let char_w = measure(text(font: code_mono_fonts, size: 10pt, ligatures: false, "0")).width
    let fitted_size = 10pt * (doc.col_width / (target_chars * char_w)) * 0.995
    let code_size = calc.min(max_code_size, fitted_size)
    set text(size: code_size)
    set par(linebreaks: "simple")
    block(
      width: 100%,
      above: 1pt,
      below: 1pt,
      it,
    )
  }
  set par(leading: leading, justify: false)

  heading(level: 1, title)
  highlight_types(merged_types.keys(), raw(entry.content, lang: lang, block: true))
}

#let style = (
  name: "codes",
  default_ext: default_ext,
  colors: colors,
  theme: theme,
  toc_title: toc_title,
  prepare: prepare,
  render_heading: render_heading,
  render: render,
)