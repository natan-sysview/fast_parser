(record_format
  definition: (record_line specification: (record_specification name: (_) @mapping.format))
  entry: (field_definition
    definition: (field_line
      specification: (field_specification name: (_) @mapping.field)
      functions: (function_area (map_display_values_keyword mapping: (display_value_mapping
        program: (_) @mapping.program system: (_) @mapping.system))))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @mapping.format))
  entry: (field_definition
    definition: (field_line specification: (field_specification name: (_) @mapping.field))
    continuation: (keyword_line
      functions: (function_area (map_display_values_keyword mapping: (display_value_mapping
        program: (_) @mapping.program system: (_) @mapping.system))))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @markup.format))
  entry: (constant_field_definition definition: (constant_field_line
    specification: (constant_field_specification location: (display_location
      row: (_) @markup.row column: (_) @markup.column))
    functions: (function_area (html_keyword source: (field_parameter) @markup.source)))))
