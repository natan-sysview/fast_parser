(source_file file_keyword: (keyword_line
  functions: (function_area
    (reference_keyword file: (_) @reference.default_file format: (_)? @reference.default_format))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @format.name)
    functions: (function_area (format_keyword file: (_) @format.source))))
(record_format
  definition: (record_line specification: (record_specification name: (_) @format.name))
  record_keyword: (keyword_line functions: (function_area (format_keyword file: (_) @format.source))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @reference.owner))
  entry: (field_definition definition: (field_line
    specification: (field_specification name: (_) @reference.local reference: (_) @reference.flag)
    functions: (function_area (reference_field_keyword field: (_) @reference.target
      source: (_)? @reference.source)))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @reference.owner))
  entry: (field_definition
    definition: (field_line specification: (field_specification name: (_) @reference.local reference: (_) @reference.flag))
    continuation: (keyword_line functions: (function_area (reference_field_keyword
      field: (_) @reference.target source: (_)? @reference.source)))))
