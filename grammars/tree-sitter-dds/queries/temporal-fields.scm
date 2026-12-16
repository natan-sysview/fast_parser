(field_definition
  definition: (field_line
    specification: (field_specification name: (_) @temporal.field type: (_)? @temporal.type)
    functions: (function_area [
      (date_format_keyword format: (_) @temporal.date_format)
      (date_separator_keyword separator: (_) @temporal.date_separator)
      (time_format_keyword format: (_) @temporal.time_format)
      (time_separator_keyword separator: (_) @temporal.time_separator)
    ])))

(field_definition
  definition: (field_line
    specification: (field_specification name: (_) @temporal.field type: (_)? @temporal.type))
  continuation: (keyword_line functions: (function_area [
    (date_format_keyword format: (_) @temporal.date_format)
    (date_separator_keyword separator: (_) @temporal.date_separator)
    (time_format_keyword format: (_) @temporal.time_format)
    (time_separator_keyword separator: (_) @temporal.time_separator)
  ])))
