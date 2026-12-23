(activity start: (program_card target: (tsyst_program_name) @tsyst.program)
  input: (implicit_input_block record: (tsyst_tape_entry
    source: (tsyst_source_path) @tsyst.source
    edit_label: (tsyst_edit_label) @tsyst.label) @tsyst.entry))
(tsyst_source_path root: (catalog_root_marker) @tsyst.source_root)
(tsyst_source_path part: (path_component name: (path_name) @tsyst.source_part))

(activity start: (program_card target: (tsyst_program_name) @tsyst.program)
  card: (tape_card file_code: (file_code) @tsyst.tape_code) @tsyst.tape)
(activity start: (program_card target: (tsyst_program_name) @tsyst.program)
  card: (prmfl_card file_code: (file_code role: (double_star_file_code) @tsyst.image_code)
    path: (catalog_path) @tsyst.image_path))
