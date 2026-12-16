(record_format
  definition: (record_line specification: (record_specification name: (_) @message_area.format))
  record_keyword: (keyword_line
    condition: (condition term: (condition_term (display_size_test
      negation: (_)? @message_area.negation name: (_) @message_area.size)))
    functions: (function_area
      [(subfile_message_record_keyword row: (message_subfile_start_row) @message_area.first_row)
       (subfile_page_keyword records: (subfile_page_count) @message_area.page_size)])))
