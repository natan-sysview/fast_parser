(activity start: (ids2_card) @ids2.activity
  input: (ids2_dbacs_record
    command: (ids2_translate_schema
      target: (ids2_schema_target) @ids2.schema
      language: (ids2_dmcl_language) @ids2.dmcl
      mode: (ids2_schema_mode action: (ids2_alter_mode) @ids2.mode))
    terminator: (ids2_end) @ids2.terminator))
(activity start: (ids2_card) @ids2.activity
  input: (ids2_dbacs_record
    command: (ids2_validate_subschema
      language: (ids2_cobol_language) @ids2.cobol
      target: (ids2_subschema_target) @ids2.subschema)
    terminator: (ids2_end) @ids2.terminator))
(activity start: (ids2_card) @ids2.source_owner
  source_inclusion: (submission_select_card target: (catalog_path) @ids2.source))
(activity start: (ids2_card) @ids2.schema_owner
  card: (prmfl_card file_code: (file_code role: (ids_schema_file_code) @ids2.schema_code)
    (catalog_path) @ids2.schema_path))
