// Formatter and coloring scheme for the `contest/` folder

#let default_ext = ".sh"
#let target_chars = 63
#let max_code_size = 6.3pt
#let tab_size = 2
#let leading = 0.48em

#let code_mono_fonts = (
  "Iosevka Fixed",
)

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

// Keep extensions visible in the TOC so `cf.sh` and `cf.bat` remain distinct
#let toc_title(entry) = entry.clean_title

#let detect_lang(filename) = {
  let name = lower(filename)
  if name.ends-with(".sh") { "bash" }
  else if name.ends-with(".bat") or name.ends-with(".cmd") { "bat" }
  else if name.ends-with(".h") or name.ends-with(".hpp") or name.ends-with(".cpp") { "cpp" }
  else if name.ends-with(".tex") { "tex" }
  else if name.ends-with(".py") { "python" }
  else { "txt" }
}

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

  show heading.where(level: 1): it => render_heading(entry, it.body, doc)
  set raw(tab-size: tab_size, theme: theme)
  show raw: set text(
    font: code_mono_fonts,
    weight: "regular",
    ligatures: false,
  )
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
  raw(entry.content, lang: detect_lang(entry.clean_title), block: true)
}

#let style = (
  name: "contest",
  default_ext: default_ext,
  colors: colors,
  theme: theme,
  toc_title: toc_title,
  prepare: none,
  render_heading: render_heading,
  render: render,
)