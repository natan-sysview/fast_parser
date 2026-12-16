(record_format
  definition: (record_line
    specification: (record_specification name: (_) @logical.format)
    functions: (function_area (physical_file_keyword file: (_) @logical.source))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @logical.format))
  record_keyword: (keyword_line functions: (function_area
    (physical_file_keyword file: (_) @logical.source))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @logical.format))
  entry: (key_definition definition: (key_line specification: (key_specification
    name: (_) @logical.key))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @logical.format))
  entry: (key_definition definition: (key_line specification: (key_specification
    placeholder: (no_key_field) @logical.key_placeholder))))

(selection_clause definition: (select_line
  specification: (select_specification field: (_)? @logical.select) @logical.selection))
(omission_clause definition: (omit_line
  specification: (omit_specification field: (_)? @logical.omit) @logical.omission))

(selection_clause and: (filter_and_clause definition: (filter_and_line
  specification: (filter_and_specification field: (_) @logical.select_and))))
(omission_clause and: (filter_and_clause definition: (filter_and_line
  specification: (filter_and_specification field: (_) @logical.omit_and))))

(comparison_keyword operator: (comparison_operator) @logical.comparison_operator
  operand: (comparison_field_reference name: (_) @logical.comparison_field))
