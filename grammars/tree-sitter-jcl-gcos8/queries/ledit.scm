(activity
  start: (program_card target: (ledit_program_name) @ledit.program)
  input: (ledit_command_data
    header: (data_card file_code: (file_code role: (cz_file_code) @ledit.cz))
    command: (ledit_command) @ledit.command))
(ledit_command library: (ledit_file) @ledit.library)
(ledit_update library: (ledit_file) @ledit.update_library)
[(ledit_command library: (ledit_file reference: (ledit_batch_file_code code: (file_code) @ledit.library_code)))
 (ledit_update library: (ledit_file reference: (ledit_batch_file_code code: (file_code) @ledit.library_code)))]
(ledit_include file: (ledit_file) @ledit.include)
(ledit_positional_modules file: (ledit_file) @ledit.positional_include)
[(ledit_include file: (ledit_file reference: (ledit_batch_file_code code: (file_code) @ledit.include_code)))
 (ledit_positional_modules file: (ledit_file reference: (ledit_batch_file_code code: (file_code) @ledit.include_code)))]
(ledit_append file: (ledit_file) @ledit.append)
(ledit_replace file: (ledit_file) @ledit.replace)
(ledit_index file: (ledit_file) @ledit.index)
(ledit_delete symbol: (ledit_symbol) @ledit.deleted_symbol)
(ledit_extract_item symbol: (ledit_symbol) @ledit.extract_symbol
  destination: (ledit_file)? @ledit.extract_destination)
(ledit_switch sign: (ledit_sign) @ledit.sign name: (ledit_switch_name) @ledit.switch)
