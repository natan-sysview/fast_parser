(select_card target: (catalog_path
  (c_toolchain_profile profile: (nsc_profile)) @nsc.profile_path))
(activity start: (run_card run_unit: (run_unit_specification
  path: (catalog_path (nsc_run_unit_path) @nsc.run_path))) @nsc.activity)
(nsc_command_data
  header: (data_card file_code: (file_code role: (cz_file_code) @nsc.cz))
  command: (nsc_command) @nsc.plain_command)
(nsc_command_data
  header: (data_card file_code: (file_code role: (cz_file_code) @nsc.cz))
  media: (nsc_ascii_command_block
    header: (ascii_card) @nsc.ascii
    command: (nsc_command) @nsc.ascii_command
    terminator: (enx_card)? @nsc.enx))
(nsc_command source: (nsc_file) @nsc.source)
(nsc_command continuation: (nsc_continuation) @nsc.continuation)
(nsc_output file: (nsc_file) @nsc.output)
(nsc_output file: (nsc_file reference: (nsc_batch_file_code code: (file_code) @nsc.output_code)))
(nsc_format kind: (nsc_format_kind) @nsc.format)
(nsc_define symbol: (nsc_macro_name) @nsc.macro value: (nsc_text) @nsc.macro_value)
(nsc_switch sign: (nsc_sign) @nsc.sign name: (nsc_switch_name) @nsc.switch)
(nsc_file_option name: (nsc_assignment_name) @nsc.file_option file: (nsc_file) @nsc.file_value)
(nsc_update_option file: (nsc_file) @nsc.nonbatch_update)
(nsc_size_option name: (nsc_assignment_name) @nsc.size_option
  size: (nsc_size number: (_) @nsc.size_number scale: (nsc_size_scale)? @nsc.size_scale))
(nsc_listing part: (nsc_listing_part) @nsc.listing_part)
(nsc_text_option name: (nsc_assignment_name) @nsc.text_option value: (nsc_text) @nsc.text_value)
