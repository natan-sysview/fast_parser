(record_format
  definition: (record_line
    specification: (record_specification name: (_) @start.record)
    functions: (function_area
      (starting_line_keyword start: [
        (fixed_starting_line row: (_) @start.fixed)
        (variable_starting_line) @start.variable
      ]))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @start.record))
  record_keyword: (keyword_line
    functions: (function_area
      (starting_line_keyword start: [
        (fixed_starting_line row: (_) @start.fixed)
        (variable_starting_line) @start.variable
      ]))))
