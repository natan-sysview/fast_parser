(record_format
  definition: (record_line
    specification: (record_specification name: (_) @mode.record)
    functions: (function_area
      (display_mode_keyword size: (display_mode_target name: (_) @mode.target)))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @mode.record))
  record_keyword: (keyword_line
    guard: (condition_prefix)? @mode.guard
    condition: (condition)? @mode.condition
    functions: (function_area
      (display_mode_keyword size: (display_mode_target name: (_) @mode.target)))))
