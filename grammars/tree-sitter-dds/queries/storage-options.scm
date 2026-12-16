(field_definition
  definition: (field_line
    specification: (field_specification name: (_) @storage.field)
    functions: (function_area
      [(allow_null_keyword) (variable_length_keyword) (default_keyword)] @storage.option)))

(field_definition
  definition: (field_line specification: (field_specification name: (_) @storage.field))
  continuation: (keyword_line
    functions: (function_area
      [(allow_null_keyword) (variable_length_keyword) (default_keyword)] @storage.option)))
