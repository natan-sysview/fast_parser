(record_format
  definition: (record_line
    specification: (record_specification name: (_) @end.control)
    guard: (condition_prefix)? @end.guard
    condition: (condition)? @end.condition
    functions: (function_area (subfile_end_keyword
      mode: (_)? @end.mode fallback: (_)? @end.fallback) @end.keyword)))

(record_format
  definition: (record_line specification: (record_specification name: (_) @end.control))
  record_keyword: (keyword_line
    guard: (condition_prefix)? @end.guard
    condition: (condition)? @end.condition
    functions: (function_area (subfile_end_keyword
      mode: (_)? @end.mode fallback: (_)? @end.fallback) @end.keyword)))
