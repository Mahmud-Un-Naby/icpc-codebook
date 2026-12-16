// Formatter and coloring scheme for the `maths/` folder

#let default_ext = ".txt"
#let target_chars = 48
#let leading = 0.8em        // gap between wrapped lines of the same formula
#let line_gap = 3pt         // gap between consecutive formula lines
#let chunk_gap = 5pt        // extra gap after blank lines in the .txt file

// Thicker math fonts first (if installed), with Typst's built-in fallback
#let math_fonts = (
  "Libertinus Math",
  "STIX Two Math",
  "New Computer Modern Math",
)

#let colors = (
  heading_bg: black,
  heading_fg: white,
  toc_fg: black,
  sub_bg: luma(210),
  sub_fg: black,
  key_fg: rgb("#1D4ED8"),
  note_fg: rgb("#6B7280"),
  accent_fg: rgb("#9D174D"),
  foreground: black,
)

#let toc_title(entry) = {
  if entry.clean_title.ends-with(".txt") {
    entry.clean_title.slice(0, -4)
  } else {
    entry.clean_title
  }
}

#let render_heading(entry, heading_body, doc) = {
  let lc = str(entry.lines) + " lines"
  block(
    width: 100%,
    fill: colors.heading_bg,
    inset: (x: 3pt, y: 2pt),
    above: 3pt,
    below: 2pt,
    sticky: true,
    grid(
      columns: (1fr, auto),
      align: (left + horizon, right + horizon),
      text(font: doc.serif_fonts, fill: colors.heading_fg, weight: "bold", size: 9pt, heading_body),
      text(font: doc.mono_fonts, fill: colors.heading_fg, size: 6pt, lc),
    ),
  )
}

#let is_section_header(trimmed) = {
  trimmed.starts-with("===") and trimmed.ends-with("===") and trimmed.len() >= 6
}

#let math_scope = (
  mod: math.op("mod"),
  lcm: math.op("lcm"),
  mex: math.op("mex"),
  ord: math.op("ord"),
)

#let render_line(line) = {
  let trimmed = line.trim()
  if trimmed == "" {
    none
  } else if trimmed.starts-with("//") or trimmed.starts-with("# ") {
    text(fill: colors.note_fg, raw(line))
  } else {
    let colon_idx = line.position(":")
    let has_key = (
      colon_idx != none
        and colon_idx >= 1
        and colon_idx <= 22
        and not trimmed.starts-with("\"")
        and not line.starts-with(" ")
        and not line.slice(0, colon_idx).contains("http")
        and not line.slice(0, colon_idx).contains("$")
    )
    if has_key {
      let key_part = line.slice(0, colon_idx + 1)
      let rest_part = line.slice(colon_idx + 1)
      if rest_part.contains("$") {
        [#text(fill: colors.key_fg, weight: "bold", key_part) #eval(rest_part.trim(), mode: "markup", scope: math_scope)]
      } else {
        [#text(fill: colors.key_fg, weight: "bold", raw(key_part))#text(fill: colors.foreground, raw(rest_part))]
      }
    } else if line.contains("$") {
      eval(trimmed, mode: "markup", scope: math_scope)
    } else {
      text(fill: colors.foreground, raw(line))
    }
  }
}

#let render_chunk(chunk, end_gap) = {
  for (i, item) in chunk.enumerate() {
    let is_last = i == chunk.len() - 1
    block(
      width: 100%,
      above: 0pt,
      below: if is_last { end_gap } else { line_gap },
      item,
    )
  }
}

#let render(entry, state, doc) = {
  let base_title = entry.id + ". " + entry.clean_title
  let title = if entry.deps.len() > 0 {
    [#base_title \[#entry.deps.join(", ")\]]
  } else {
    [#base_title]
  }

  show heading.where(level: 1): it => render_heading(entry, it.body, doc)
  heading(level: 1, title)

  context {
    let char_w = measure(text(font: doc.mono_fonts, size: 10pt, ligatures: false, "0")).width
    let fitted_size = 10pt * (doc.col_width / (target_chars * char_w)) * 0.995

    // Guarantee 1st-level sub/superscripts (70% scale) >= fitted_size
    let math_eq_size = fitted_size / 0.70
    let math_text_size = fitted_size * 1.25
    let sub_heading_size = fitted_size * 1.35

    show raw: set text(font: doc.mono_fonts, size: fitted_size, ligatures: false)
    set text(
      font: doc.serif_fonts,
      size: math_text_size,
      fill: colors.foreground,
      top-edge: "ascender",
      bottom-edge: "descender",
    )
    show math.equation: set text(
      font: math_fonts,
      size: math_eq_size,
      top-edge: "bounds",
      bottom-edge: "bounds",
    )
    show math.equation.where(block: true): set block(above: 3.5pt, below: 3.5pt)
    set par(leading: leading, justify: false, linebreaks: "simple")

    let lines = entry.content.split("\n")
    let chunk = ()

    for line in lines {
      let trimmed = line.trim()
      if is_section_header(trimmed) {
        if chunk.len() > 0 {
          render_chunk(chunk, line_gap)
          chunk = ()
        }
        let sec_title = trimmed.trim("=").trim()
        block(
          width: 100%,
          fill: colors.sub_bg,
          inset: (x: 2.5pt, y: 1.5pt),
          above: 3.5pt,
          below: 2.5pt,
          sticky: true,
          text(
            font: doc.serif_fonts,
            size: sub_heading_size,
            fill: colors.sub_fg,
            weight: "bold",
            sec_title,
          ),
        )
      } else if trimmed == "" {
        if chunk.len() > 0 {
          render_chunk(chunk, chunk_gap)
          chunk = ()
        }
      } else {
        let rendered = render_line(line)
        if rendered != none {
          chunk.push(rendered)
        }
      }
    }

    if chunk.len() > 0 {
      render_chunk(chunk, chunk_gap)
    }
  }
}

#let style = (
  name: "maths",
  default_ext: default_ext,
  colors: colors,
  toc_title: toc_title,
  prepare: none,
  render_heading: render_heading,
  render: render,
)