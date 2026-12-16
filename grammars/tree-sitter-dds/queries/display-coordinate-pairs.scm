(record_format
  definition: (record_line specification: (record_specification name: (_) @format))
  entry: (field_definition
    definition: (field_line specification: (field_specification name: (_) @field
      location: (display_location row: (_) @primary.row column: (_) @primary.column)))
    alternate_location: (alternate_display_location
      negation: (_)? @secondary.negation size: (_)? @secondary.size
      location: (display_location row: (_) @secondary.row column: (_) @secondary.column))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @format))
  entry: (constant_field_definition
    definition: (constant_field_line specification: (constant_field_specification
      location: (display_location row: (_) @primary.row column: (_) @primary.column)))
    alternate_location: (alternate_display_location
      negation: (_)? @secondary.negation size: (_)? @secondary.size
      location: (display_location row: (_) @secondary.row column: (_) @secondary.column))))
