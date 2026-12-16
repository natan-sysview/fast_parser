(record_format
  definition: (record_line specification: (record_specification name: (_) @output.format))
  entry: (field_definition
    definition: (field_line condition: (condition)? @output.field_condition
      specification: (field_specification name: (_) @output.field)
      functions: (function_area
        (initial_output_keyword value: (initial_output_literal) @output.value)))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @output.format))
  entry: (field_definition
    definition: (field_line specification: (field_specification name: (_) @output.field))
    continuation: (keyword_line condition: (condition)? @output.keyword_condition
      functions: (function_area
        (initial_output_keyword value: (initial_output_literal) @output.value)))))

(initial_output_literal segment: (description_escaped_quote) @output.quote)
(initial_output_literal continuation: (description_strip_continuation) @output.strip)
(initial_output_literal continuation: (description_preserve_continuation) @output.preserve)
