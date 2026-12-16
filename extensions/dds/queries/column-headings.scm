(record_format
  definition: (record_line specification: (record_specification name: (_) @format))
  entry: (field_definition definition: (field_line
    specification: (field_specification name: (_) @field)
    functions: (function_area (column_heading_keyword
      heading: (first_column_heading value: (_) @line.first)
      heading: (second_column_heading value: (_) @line.second)?
      heading: (third_column_heading value: (_) @line.third)?)))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @format))
  entry: (field_definition
    definition: (field_line specification: (field_specification name: (_) @field))
    continuation: (keyword_line functions: (function_area (column_heading_keyword
      heading: (first_column_heading value: (_) @line.first)
      heading: (second_column_heading value: (_) @line.second)?
      heading: (third_column_heading value: (_) @line.third)?)))))
