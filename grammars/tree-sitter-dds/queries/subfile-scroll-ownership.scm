(record_format
  definition: (record_line specification: (record_specification name: (_) @scroll.control))
  entry: (field_definition definition: (field_line
    guard: (condition_prefix)? @scroll.field_guard
    condition: (condition)? @scroll.field_condition
    specification: (field_specification name: (_) @scroll.receiver)
    functions: (function_area (subfile_scroll_keyword) @scroll.keyword))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @scroll.control))
  entry: (field_definition
    definition: (field_line
      guard: (condition_prefix)? @scroll.field_guard
      condition: (condition)? @scroll.field_condition
      specification: (field_specification name: (_) @scroll.receiver))
    continuation: (keyword_line
      guard: (condition_prefix)? @scroll.keyword_guard
      condition: (condition)? @scroll.keyword_condition
      functions: (function_area (subfile_scroll_keyword) @scroll.keyword))))
