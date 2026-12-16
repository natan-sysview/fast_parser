(source_file file_keyword: (keyword_line functions: (function_area
  (ccsid_keyword value: (_) @encoding.value) @encoding.file)))

(record_format
  definition: (record_line specification: (record_specification name: (_) @encoding.format)
    functions: (function_area (ccsid_keyword value: (_) @encoding.value) @encoding.record)))

(record_format
  definition: (record_line specification: (record_specification name: (_) @encoding.format))
  record_keyword: (keyword_line functions: (function_area
    (ccsid_keyword value: (_) @encoding.value) @encoding.record)))

(field_definition
  definition: (field_line specification: (field_specification name: (_) @encoding.field)
    functions: (function_area [
      (ccsid_keyword value: (_) @encoding.value display_length: (_)? @encoding.length) @encoding.unicode
      (character_identifier_keyword) @encoding.device
      (suppress_ccsid_keyword) @encoding.suppression
    ])))

(field_definition
  definition: (field_line specification: (field_specification name: (_) @encoding.field))
  continuation: (keyword_line functions: (function_area [
    (ccsid_keyword value: (_) @encoding.value display_length: (_)? @encoding.length) @encoding.unicode
    (character_identifier_keyword) @encoding.device
    (suppress_ccsid_keyword) @encoding.suppression
  ])))
