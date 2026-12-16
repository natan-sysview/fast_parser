(field_definition definition: (field_line
  specification: (field_specification name: (_) @storage.field)
  functions: (function_area (default_keyword value: (_) @storage.default))))
(field_definition
  definition: (field_line specification: (field_specification name: (_) @storage.field))
  continuation: (keyword_line functions: (function_area (default_keyword value: (_) @storage.default))))

(field_definition definition: (field_line
  specification: (field_specification name: (_) @storage.field)
  functions: (function_area (allow_null_keyword) @storage.nullable)))
(field_definition
  definition: (field_line specification: (field_specification name: (_) @storage.field))
  continuation: (keyword_line functions: (function_area (allow_null_keyword) @storage.nullable)))

(field_definition definition: (field_line
  specification: (field_specification name: (_) @storage.field)
  functions: (function_area
    (variable_length_keyword allocated_length: (_)? @storage.allocated_length) @storage.variable)))
(field_definition
  definition: (field_line specification: (field_specification name: (_) @storage.field))
  continuation: (keyword_line functions: (function_area
    (variable_length_keyword allocated_length: (_)? @storage.allocated_length) @storage.variable)))
