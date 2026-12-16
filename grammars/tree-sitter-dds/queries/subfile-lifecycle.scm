(record_format
  definition: (record_line
    guard: (condition_prefix)? @subfile_action.guard
    condition: (condition)? @subfile_action.condition
    specification: (record_specification name: (_) @subfile_action.format)
    functions: (function_area (subfile_switch kind: (_) @subfile_action.kind))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @subfile_action.format))
  record_keyword: (keyword_line
    guard: (condition_prefix)? @subfile_action.guard
    condition: (condition)? @subfile_action.condition
    functions: (function_area (subfile_switch kind: (_) @subfile_action.kind))))
