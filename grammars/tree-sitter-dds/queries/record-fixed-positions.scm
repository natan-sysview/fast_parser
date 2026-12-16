(record_format
  definition: (record_line specification: (record_specification name: (_) @position.format))
  entry: (field_definition
    definition: (field_line
      condition: (condition)? @position.condition
      specification: (field_specification name: (_) @position.field
        length: (field_length)? @position.length
        location: (display_location row: (_) @position.row column: (_) @position.column)))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @position.format))
  entry: (constant_field_definition
    definition: (constant_field_line
      condition: (condition)? @position.condition
      specification: (constant_field_specification
        location: (display_location row: (_) @position.row column: (_) @position.column)))))
