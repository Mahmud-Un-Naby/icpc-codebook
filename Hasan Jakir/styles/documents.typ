// Formatter and coloring scheme for the `documents/` folder

#let default_ext = ".txt"
#let target_chars = 48
#let leading = 0.62em
#let line_gap = 2.8pt
#let chunk_gap = 5.2pt

#let colors = (
  heading_bg: black,
  heading_fg: white,
  toc_fg: black,
  sub_bg: luma(210),
  sub_fg: black,
  key_fg: rgb("#0F766E"),
  warn_fg: rgb("#B91C1C"),
  warn_bg: rgb("#FEF2F2"),
  cmd_fg: rgb("#6B21A8"),
  code_bg: luma(245),
  note_fg: rgb("#6B7280"),
  marker_fg: luma(80),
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

#let is_code_line(trimmed) = {
  (
    trimmed.starts-with("$ ")
      or trimmed.starts-with("{")
      or trimmed.starts-with("}")
      or trimmed.starts-with("]")
      or (trimmed.starts-with("[") and not trimmed.starts-with("[ ]"))
      or trimmed.starts-with("\"")
      or trimmed.starts-with("#pragma")
      or trimmed.starts-with("-D")
      or trimmed.starts-with("-W")
      or trimmed.starts-with("-f")
      or trimmed.starts-with("./")
      or trimmed.starts-with("__builtin_")
      or trimmed.starts-with("__lg(")
      or trimmed == "done"
  )
}

#let marker_dot(fill) = {
  box(
    width: 3pt,
    height: 3pt,
    fill: fill,
    radius: 0.4pt,
    baseline: -0.6pt,
  )
}

#let hanging_item(marker, body) = {
  grid(
    columns: (auto, 1fr),
    column-gutter: 3.5pt,
    align: (top, top),
    marker,
    body,
  )
}

#let render_code_block(code_lines, end_gap) = {
  block(
    width: 100%,
    fill: colors.code_bg,
    stroke: (left: 1.8pt + colors.cmd_fg),
    inset: (x: 3pt, y: 2.2pt),
    radius: (right: 1.5pt),
    above: 1pt,
    below: end_gap,
    {
      for (i, ln) in code_lines.enumerate() {
        if i > 0 { linebreak() }
        let t = ln.trim()
        if t.starts-with("$ ") {
          [#text(fill: colors.cmd_fg, weight: "bold", raw("$ "))#text(fill: colors.foreground, raw(t.slice(2)))]
        } else {
          text(fill: colors.foreground, raw(ln))
        }
      }
    },
  )
}

#let render_prose_line(line) = {
  let trimmed = line.trim()
  if trimmed == "" {
    none
  } else if trimmed.starts-with("//") or trimmed.starts-with("# ") {
    text(fill: colors.note_fg, style: "italic", trimmed)
  } else if trimmed.starts-with("! ") {
    block(
      width: 100%,
      fill: colors.warn_bg,
      stroke: (left: 1.8pt + colors.warn_fg),
      inset: (x: 3pt, y: 1.6pt),
      radius: (right: 1.5pt),
      above: 0pt,
      below: 0pt,
      hanging_item(
        text(fill: colors.warn_fg, weight: "bold", "!"),
        text(fill: colors.warn_fg, trimmed.slice(2)),
      ),
    )
  } else if trimmed.starts-with("[ ] ") {
    let rest = trimmed.slice(4)
    hanging_item(
      box(
        width: 4.8pt,
        height: 4.8pt,
        stroke: 0.8pt + colors.key_fg,
        radius: 0.5pt,
        baseline: -0.4pt,
      ),
      text(fill: colors.foreground, rest),
    )
  } else {
    let colon_idx = line.position(":")
    let has_key = (
      colon_idx != none
        and colon_idx >= 1
        and colon_idx <= 24
        and not trimmed.starts-with("\"")
        and not line.starts-with(" ")
        and not line.slice(0, colon_idx).contains("http")
    )
    if has_key {
      let key_part = line.slice(0, colon_idx + 1)
      let rest_part = line.slice(colon_idx + 1).trim()
      if rest_part == "" {
        // Standalone mini-header (e.g. WA:, TLE:, Binary search:)
        block(
          width: 100%,
          above: 2pt,
          below: 0.5pt,
          inset: (bottom: 1pt),
          stroke: (bottom: 0.6pt + colors.key_fg),
          sticky: true,
          text(fill: colors.key_fg, weight: "bold", key_part),
        )
      } else if key_part.contains("(") {
        // Code 1-liner (e.g. floor_div(a,b): ...)
        hanging_item(
          marker_dot(colors.key_fg),
          [#text(fill: colors.key_fg, weight: "bold", raw(key_part)) #text(fill: colors.foreground, raw(rest_part))],
        )
      } else {
        hanging_item(
          marker_dot(colors.key_fg),
          [#text(fill: colors.key_fg, weight: "bold", key_part) #text(fill: colors.foreground, rest_part)],
        )
      }
    } else {
      hanging_item(
        marker_dot(colors.marker_fg),
        text(fill: colors.foreground, trimmed),
      )
    }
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

    let prose_size = fitted_size * 1.18
    let sub_heading_size = fitted_size * 1.32

    show raw: set text(font: doc.mono_fonts, size: fitted_size * 0.96, ligatures: false)
    set text(
      font: doc.serif_fonts,
      size: prose_size,
      fill: colors.foreground,
      top-edge: "ascender",
      bottom-edge: "descender",
    )
    set par(leading: leading, justify: false, linebreaks: "simple")

    let lines = entry.content.split("\n")
    let code_buf = ()

    for line in lines {
      let trimmed = line.trim()

      if is_section_header(trimmed) {
        if code_buf.len() > 0 {
          render_code_block(code_buf, line_gap)
          code_buf = ()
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
        if code_buf.len() > 0 {
          render_code_block(code_buf, chunk_gap)
          code_buf = ()
        } else {
          v(chunk_gap - line_gap)
        }
      } else if is_code_line(trimmed) {
        code_buf.push(line)
      } else {
        if code_buf.len() > 0 {
          render_code_block(code_buf, line_gap)
          code_buf = ()
        }
        let rendered = render_prose_line(line)
        if rendered != none {
          block(width: 100%, above: 0pt, below: line_gap, rendered)
        }
      }
    }

    if code_buf.len() > 0 {
      render_code_block(code_buf, chunk_gap)
    }
  }
}

#let style = (
  name: "documents",
  default_ext: default_ext,
  colors: colors,
  toc_title: toc_title,
  prepare: none,
  render_heading: render_heading,
  render: render,
)