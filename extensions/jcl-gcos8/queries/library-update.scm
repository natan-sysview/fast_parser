(activity start: (program_card target: (sl_upd_program_name) @sl_upd.program)
  input: (implicit_input_block record: (sl_upd_table verb: (sl_upd_table_verb) @sl_upd.table)))
(activity start: (program_card target: (lodl_program_name) @lodl.program)
  input: (data_block header: (data_card file_code: (file_code role: (cz_file_code) @lodl.channel))
    record: (lodl_command verb: (lodl_verb) @lodl.verb)))
(lodl_command update: (lodl_update name: (_) @lodl.update
  file: (lodl_file_reference prefix: (_) @lodl.update_prefix code: (_) @lodl.update_code))
  include: (lodl_include name: (_) @lodl.include
    file: (lodl_file_reference prefix: (_) @lodl.include_prefix code: (_) @lodl.include_code)))
(lodl_verbose sign: (_) @lodl.verbose_sign name: (_) @lodl.verbose)
