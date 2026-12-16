(record_format
  definition: (record_line
    guard: (condition_prefix)? @paging.guard
    condition: (condition)? @paging.condition
    specification: (record_specification name: (_) @paging.format)
    functions: (function_area [
      (subfile_page_keyword records: (subfile_page_count) @paging.page)
      (subfile_size_keyword records: (subfile_capacity_count) @paging.fixed_capacity)
      (subfile_size_keyword records: (subfile_capacity_source name: (_) @paging.capacity_field)
        terminator: (_)? @paging.terminator)
    ])))

(record_format
  definition: (record_line specification: (record_specification name: (_) @paging.format))
  record_keyword: (keyword_line
    guard: (condition_prefix)? @paging.guard
    condition: (condition)? @paging.condition
    functions: (function_area [
      (subfile_page_keyword records: (subfile_page_count) @paging.page)
      (subfile_size_keyword records: (subfile_capacity_count) @paging.fixed_capacity)
      (subfile_size_keyword records: (subfile_capacity_source name: (_) @paging.capacity_field)
        terminator: (_)? @paging.terminator)
    ])))
