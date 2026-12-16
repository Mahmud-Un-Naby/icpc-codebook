#import "layout.typ"

#let team_name = "MBSTU_Loss_Project"
#let order_file = "order.txt"
#set document(title: team_name)

// 1. Load each folder's style/colorer from `styles/<folder>.typ`
//    (compile error if any folder in order.txt has no style file)
#let load_folder_style(folder) = {
  import "styles/" + folder + ".typ" as mod
  mod.style
}

#let folders = layout.discover_folders(order_file, load_folder_style)

// 2. Apply global PDF layout (page geometry, 4 columns, header, dividers)
#show: layout.apply.with(team_name: team_name)

// 3. Parse entries, prepare per-folder state, and render TOC + sections
#let doc = layout.make_doc(team_name)
#let entries = layout.parse_entries(order_file, folders)
#let folder_states = layout.prepare_folders(entries, folders)

#layout.render_toc(entries, folders)
#layout.render_sections(entries, folders, folder_states, doc)
