(record_format
  definition: (record_line
    specification: (record_specification name: (_) @control)
    functions: (function_area (subfile_control_keyword format: (_) @subfile)))
  record_keyword: (keyword_line functions: (function_area [
    (subfile_size_keyword records: (_) @size)
    (subfile_page_keyword records: (_) @page)
    (subfile_mode_keyword mode_field: (_) @mode)
    (subfile_cursor_rrn_keyword record_number: (_) @cursor.rrn)
    (subfile_end_keyword mode: (_) @end.mode fallback: (_)? @end.fallback)
  ])))

(record_format
  definition: (record_line
    specification: (record_specification name: (_) @control)
    functions: (function_area (subfile_control_keyword format: (_) @subfile)))
  entry: (field_definition
    definition: (field_line
      condition: (condition term: (condition_term (indicator_test
        negation: (_)? @field.negation number: (_) @field.indicator)))?
      specification: (field_specification name: (_) @field)
      functions: (function_area [
        (subfile_scroll_keyword)
        (subfile_roll_value_keyword)
        (subfile_record_number_keyword)
      ] @field.role))))
