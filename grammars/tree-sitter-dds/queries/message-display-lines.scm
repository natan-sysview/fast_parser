(source_file file_keyword: (keyword_line
  functions: (function_area (message_location_keyword row: (message_display_row) @message.row))))

(source_file file_keyword: (keyword_line
  condition: (condition term: (condition_term (display_size_test
    negation: (_)? @message.size_negation name: (_) @message.size)))
  functions: (function_area (message_location_keyword row: (message_display_row) @message.qualified_row))))
