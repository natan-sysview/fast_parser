(activity
  start: (program_card target: (q2util_program_name) @q2util.program)
  input: (data_block
    header: (data_card file_code: (file_code role: (istar_file_code) @q2util.input_code)) @q2util.header
    record: (q2util_initial_record action: (q2util_initialize) @q2util.action
      area: (q2util_initial_area file_code: (file_code) @q2util.area_code))))
(activity
  start: (program_card target: (q2util_program_name) @q2util.schema_owner)
  card: (prmfl_card file_code: (file_code role: (ids_schema_file_code))
    (catalog_path) @q2util.schema_path))
