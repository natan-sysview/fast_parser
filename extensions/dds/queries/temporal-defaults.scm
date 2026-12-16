(field_definition
  definition: (field_line
    specification: (field_specification name: (_) @temporal.field
      type: (data_type kind: [(date_type) (time_type) (timestamp_type)] @temporal.type))
    functions: (function_area (default_keyword value: (default_text text: (default_text_literal) @temporal.default)))))

(field_definition
  definition: (field_line specification: (field_specification name: (_) @temporal.field
    type: (data_type kind: [(date_type) (time_type) (timestamp_type)] @temporal.type)))
  continuation: (keyword_line
    functions: (function_area (default_keyword value: (default_text text: (default_text_literal) @temporal.default)))))
