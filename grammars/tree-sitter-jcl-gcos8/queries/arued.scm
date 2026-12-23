(activity start: (program_card target: (arued_program_name) @arued.program) @arued.owner
  input: (implicit_input_block record: (arued_gate path: (catalog_path) @arued.gate_path) @arued.gate))
(activity start: (program_card target: (arued_program_name)) @arued.owner
  input: (implicit_input_block record: (arued_primary path: (catalog_path) @arued.primary_path
    newest: (arued_newest)? @arued.primary_newest) @arued.primary))
(activity start: (program_card target: (arued_program_name)) @arued.owner
  input: (implicit_input_block record: (arued_secondary path: (catalog_path) @arued.secondary_path
    newest: (arued_newest)? @arued.secondary_newest) @arued.secondary))
(activity start: (program_card target: (arued_program_name)) @arued.owner
  input: (implicit_input_block record: (arued_table order: (arued_date_order)? @arued.table_order) @arued.table))
; A complete pair is written in order in the same implicit input block.
(activity start: (program_card target: (arued_program_name)) @arued.pair_owner
  input: (implicit_input_block
    record: (arued_primary path: (catalog_path) @arued.pair_primary)
    .
    record: (arued_secondary path: (catalog_path) @arued.pair_secondary)))
(activity start: (program_card target: (arued_program_name)) @arued.owner
  input: (implicit_input_block record: (_ ignored_suffix: (vendor_ignored_suffix) @arued.ignored_suffix)))

(activity start: (program_card target: (arued_program_name)) @arued.owner
  card: (file_card file_code: (file_code role: (v1_file_code) @arued.update_code)
    logical_unit: (logical_unit
      identifier: (unit_identifier role: (v1_unit_code) @arued.update_unit)
      disposition: (save_disposition) @arued.update_save)) @arued.update_file)

; An external procedure is a written selection, not a resolved or executed activity.
(_
  (activity start: (program_card target: (arued_program_name)) @arued.rued_owner)
  .
  (configured_activity setup: (execution_setup
    .
    card: (select_card target: (catalog_path
      part: (path_component name: (rued_procedure_member) @arued.rued_member)) @arued.rued_path) @arued.rued_select)))

(activity start: (program_card target: (arued_program_name)) @arued.rued_owner
  inclusion: (select_card target: (catalog_path
    part: (path_component name: (rued_procedure_member) @arued.rued_member)) @arued.rued_path) @arued.rued_select)
