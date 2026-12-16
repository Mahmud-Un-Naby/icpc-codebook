// Global PDF structure, page geometry, entry parsing, TOC, and section dispatch

// Standard CP monospace fonts matching the reference image
#let mono_fonts = (
  "Consolas",
  "Courier New",
  "Liberation Mono",
  "DejaVu Sans Mono",
)

// Standard KACTL serif font for headers/titles
#let serif_fonts = ("Linux Libertine O", "Times New Roman")

// Page geometry for dense 4-column A4 Landscape (297mm x 210mm)
#let margin_x = 4.5mm
#let margin_top = 9.8mm
#let margin_bottom = 4.5mm
#let col_gutter = 2.4mm
#let col_width = (297mm - 2 * margin_x - 3 * col_gutter) / 4

#let make_doc(team_name) = (
  team_name: team_name,
  mono_fonts: mono_fonts,
  serif_fonts: serif_fonts,
  col_width: col_width,
)

// 1. Landscape A4, 4 columns, crisp vertical column dividers & base text
#let apply(team_name: "", body) = {
  set page(
    paper: "a4",
    flipped: true,
    columns: 4,
    margin: (top: margin_top, bottom: margin_bottom, x: margin_x),
    header-ascent: 1.2mm,
    header: context {
      set text(font: serif_fonts, size: 8pt, fill: white)
      let page_num = counter(page).display("1")

      stack(
        spacing: 1pt,
        block(
          width: 100%,
          fill: black,
          inset: (x: 3pt, y: 1.5pt),
          grid(
            columns: (1fr, auto),
            align: (left + horizon, right + horizon),
            text(weight: "bold", team_name),
            text(weight: "bold", page_num),
          ),
        ),
        line(length: 100%, stroke: 0.5pt + black),
      )
    },
    background: {
      let line_h = 210mm - margin_top - margin_bottom
      let x1 = margin_x + col_width + col_gutter / 2
      let x2 = margin_x + 2 * col_width + 3 * col_gutter / 2
      let x3 = margin_x + 3 * col_width + 5 * col_gutter / 2

      place(
        top + left,
        dx: x1,
        dy: margin_top,
        line(angle: 90deg, length: line_h, stroke: 0.5pt + luma(150)),
      )
      place(
        top + left,
        dx: x2,
        dy: margin_top,
        line(angle: 90deg, length: line_h, stroke: 0.5pt + luma(150)),
      )
      place(
        top + left,
        dx: x3,
        dy: margin_top,
        line(angle: 90deg, length: line_h, stroke: 0.5pt + luma(150)),
      )
    },
  )

  set columns(gutter: col_gutter)
  set text(
    font: serif_fonts,
    size: 8pt,
    fill: black,
  )
  set par(leading: 0.55em, justify: false)
  set heading(numbering: none)

  body
}

// 2. Discover folders referenced in order.txt and load their style modules
#let discover_folders(order_path, loader) = {
  let folders = (:)
  for raw_line in read(order_path).split("\n") {
    let line = raw_line.trim()
    if line == "" or line.starts-with("//") or line.starts-with("#") { continue }
    let file = line.split(regex("[\\s,]+")).filter(p => p != "").first()
    assert(
      file.contains("/"),
      message: order_path + " entry '" + file + "' must include a folder prefix (e.g. codes/<file>)",
    )
    let folder = file.split("/").first()
    if not (folder in folders) {
      folders.insert(folder, loader(folder))
    }
  }
  folders
}

// 3. Read order.txt & resolve multi-folder paths, line counts, and dependency IDs
#let make_title(filename) = {
  filename.split("/").last()
}

#let resolve_dep(dep, entry_folder, own_ext, folders, id_map, folder_id_map) = {
  if dep.contains("/") {
    let dep_folder = dep.split("/").first()
    let dep_ext = if dep_folder in folders {
      folders.at(dep_folder).at("default_ext", default: none)
    } else {
      none
    }
    let with_ext = if dep_ext != none and not dep.split("/").last().contains(".") {
      dep + dep_ext
    } else {
      dep
    }
    id_map.at(dep, default: id_map.at(with_ext, default: dep))
  } else {
    let fkey = entry_folder + ":" + dep
    let fkey_ext = if own_ext != none and not dep.contains(".") {
      entry_folder + ":" + dep + own_ext
    } else {
      fkey
    }
    let g_ext = if own_ext != none and not dep.contains(".") {
      dep + own_ext
    } else {
      dep
    }
    folder_id_map.at(
      fkey,
      default: folder_id_map.at(
        fkey_ext,
        default: id_map.at(dep, default: id_map.at(g_ext, default: dep)),
      ),
    )
  }
}

#let parse_entries(order_path, folders) = {
  let raw_list = ()
  let id_map = (:)
  let folder_id_map = (:)

  for raw_line in read(order_path).split("\n") {
    let line = raw_line.trim()
    if line == "" or line.starts-with("//") or line.starts-with("#") { continue }
    let parts = line.split(regex("[\\s,]+")).filter(p => p != "")
    let file = parts.first()
    let raw_deps = parts.slice(1)

    assert(
      file.contains("/"),
      message: order_path + " entry '" + file + "' must include a folder prefix (e.g. codes/<file>)",
    )
    let slash_parts = file.split("/")
    let folder = slash_parts.first()
    let raw_rel = slash_parts.slice(1).join("/")

    assert(
      folder in folders,
      message: "Unknown folder '" + folder + "' in " + order_path + " entry '" + file + "'.",
    )

    let style = folders.at(folder)
    let default_ext = style.at("default_ext", default: none)
    let raw_last = raw_rel.split("/").last()
    let rel_path = if default_ext != none and not raw_last.contains(".") {
      raw_rel + default_ext
    } else {
      raw_rel
    }
    let full_path = folder + "/" + rel_path
    let clean_title = make_title(rel_path)
    let stem = clean_title.split(".").first()
    let rel_no_ext = if raw_last.contains(".") {
      let stem_parts = raw_last.split(".")
      let base_no_ext = stem_parts.slice(0, -1).join(".")
      let prefix_parts = raw_rel.split("/").slice(0, -1)
      if prefix_parts.len() > 0 {
        prefix_parts.join("/") + "/" + base_no_ext
      } else {
        base_no_ext
      }
    } else {
      raw_rel
    }

    let idx = raw_list.len() + 1
    let id = if idx < 10 { "0" + str(idx) } else { str(idx) }
    let file_text = read(full_path).trim(at: end)
    let line_cnt = if file_text == "" { 0 } else { file_text.split("\n").len() }

    // Exact path & numeric ID mappings (always authoritative)
    id_map.insert(full_path, id)
    id_map.insert(folder + "/" + rel_no_ext, id)
    id_map.insert(file, id)
    id_map.insert(str(idx), id)
    id_map.insert(id, id)

    // Non-clobbering global fallbacks for bare names
    for k in (rel_path, clean_title, stem) {
      if not (k in id_map) {
        id_map.insert(k, id)
      }
    }

    // Per-folder mappings for bare dependency names
    for k in (rel_path, clean_title, stem, raw_rel) {
      folder_id_map.insert(folder + ":" + k, id)
    }

    raw_list.push((
      id: id,
      folder: folder,
      rel_path: rel_path,
      path: full_path,
      clean_title: clean_title,
      raw_deps: raw_deps,
      content: file_text,
      lines: line_cnt,
    ))
  }

  raw_list.map(e => {
    let own_ext = folders.at(e.folder).at("default_ext", default: none)
    let deps = e.raw_deps.map(d => resolve_dep(d, e.folder, own_ext, folders, id_map, folder_id_map))
    (..e, deps: deps)
  })
}

// 4. Per-folder preparation pass
#let prepare_folders(entries, folders) = {
  let deps_by_id = (:)
  for e in entries {
    deps_by_id.insert(e.id, e.deps)
  }

  let states = (:)
  for (name, style) in folders {
    let folder_entries = entries.filter(e => e.folder == name)
    let prepare_fn = style.at("prepare", default: none)
    let st = if prepare_fn != none {
      prepare_fn(folder_entries, entries, deps_by_id)
    } else {
      (:)
    }
    states.insert(name, st)
  }
  states
}

// 5. Compact 2-Column Table of Contents
// TITLE BANNER REMOVED
#let render_toc(entries, folders) = context {
  set text(font: serif_fonts, size: 6.3pt, weight: "bold", fill: black)
  let headings = query(heading.where(level: 1))
  let items = ()
  for (i, entry) in entries.enumerate() {
    let style = folders.at(entry.folder)
    let toc_title_fn = style.at("toc_title", default: e => e.clean_title)
    let toc_fg = style.at("colors", default: (:)).at("toc_fg", default: black)
    let page_num = if i < headings.len() {
      str(headings.at(i).location().page())
    } else {
      "?"
    }
    let toc_title = toc_title_fn(entry)
    let line_item = box(
      width: 100%,
      text(fill: toc_fg, [#(entry.id + ". " + toc_title) #box(width: 1fr, repeat[.]) #page_num]),
    )
    if i < headings.len() {
      items.push(link(headings.at(i).location(), line_item))
    } else {
      items.push(line_item)
    }
  }

  // Cast float to integer so slicing works without compilation errors
  let half = int(calc.ceil(items.len() / 2))
  let left_items = items.slice(0, half)
  let right_items = items.slice(half)

  table(
    columns: (1fr, 1fr),
    stroke: none,
    inset: (x: 2pt, y: 2pt),
    table.vline(x: 1, start: 0, stroke: 0.5pt + black),
    stack(dir: ttb, spacing: 0.44em, ..left_items),
    stack(dir: ttb, spacing: 0.44em, ..right_items),
  )
}

// 6. Auto-generate sections using each folder's style/colorer module
#let render_sections(entries, folders, folder_states, doc) = {
  for entry in entries {
    let style = folders.at(entry.folder)
    let state = folder_states.at(entry.folder)
    let render_fn = style.render
    render_fn(entry, state, doc)
  }
}