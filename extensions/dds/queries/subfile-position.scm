(record_format
  definition: (record_line specification: (record_specification name: (_) @position.control))
  entry: (field_definition
    definition: (field_line specification: (field_specification name: (_) @position.field)
      functions: (function_area (subfile_record_number_keyword placement: [
        (subfile_page_containing_record) @position.default
        (subfile_explicit_record_placement cursor: (_)? @position.cursor top: (_)? @position.top)
      ])))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @position.control))
  entry: (field_definition
    definition: (field_line specification: (field_specification name: (_) @position.field))
    continuation: (keyword_line functions: (function_area (subfile_record_number_keyword placement: [
      (subfile_page_containing_record) @position.default
      (subfile_explicit_record_placement cursor: (_)? @position.cursor top: (_)? @position.top)
    ])))))
