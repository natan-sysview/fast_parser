(record_format
  definition: (record_line
    specification: (record_specification name: (_) @display.format)
    condition: (condition)? @display.condition
    functions: (function_area [
      (assume_display_keyword) @display.open
      (keep_display_keyword) @display.close
      (overlay_display_keyword) @display.write
    ])))

(record_format
  definition: (record_line specification: (record_specification name: (_) @display.format))
  record_keyword: (keyword_line
    guard: (condition_prefix)? @display.guard
    condition: (condition)? @display.condition
    functions: (function_area [
      (assume_display_keyword) @display.open
      (keep_display_keyword) @display.close
      (overlay_display_keyword) @display.write
    ])))
