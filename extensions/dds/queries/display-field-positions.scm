(record_format
  definition: (record_line specification: (record_specification name: (_) @location.format))
  entry: (field_definition
    definition: (field_line specification: (field_specification name: (_) @location.field))
    alternate_location: (alternate_display_location negation: (_)? @location.negation size: (_)? @location.size
      location: (display_location row: (_) @location.row column: (_) @location.column))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @location.format))
  entry: (constant_field_definition
    definition: (constant_field_line specification: (constant_field_specification
      location: (display_location) @location.primary))
    alternate_location: (alternate_display_location negation: (_)? @location.negation size: (_)? @location.size
      location: (display_location row: (_) @location.row column: (_) @location.column))))

(implicit_display_default value: (display_constant_literal) @display.default)

(record_format
  definition: (record_line specification: (record_specification name: (_) @constant.format))
  entry: (constant_field_definition
    definition: (constant_field_line specification: (constant_field_specification location: (_) @constant.location))
    continuation: (keyword_line functions: (function_area
      [(implicit_display_default value: (_) @constant.value)
       (default_keyword value: (_) @constant.value)]))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @location.format))
  entry: (field_definition definition: (field_line specification: (field_specification
    name: (_) @location.field
    location: (relative_display_location row: (_)? @location.row gap: (_) @location.gap)))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @location.format))
  entry: (constant_field_definition definition: (constant_field_line
    specification: (constant_field_specification location: (relative_display_location
      row: (_)? @location.row gap: (_) @location.constant_gap)))))

(alternate_display_location negation: (_)? @location.negation size: (_)? @location.size
  location: (relative_display_location row: (_)? @location.row gap: (_) @location.alternate_gap))
