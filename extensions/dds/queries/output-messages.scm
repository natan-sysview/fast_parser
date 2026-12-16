[
  (error_message_keyword message: (output_message_text) @output.text
    indicator: (response_indicator)? @output.response)
  (subfile_message_keyword message: (output_message_text) @output.text
    indicator: (response_indicator)? @output.response)
] @output.keyword

[
  (error_message_id_keyword
    message_id: (_) @output.id file: (_) @output.file
    indicator: (response_indicator)? @output.response
    data: (message_replacement_field name: (_) @output.data)?
    terminator: (trailing_semicolon)? @output.terminator)
  (subfile_message_id_keyword
    message_id: (_) @output.id file: (_) @output.file
    indicator: (response_indicator)? @output.response
    data: (message_replacement_field name: (_) @output.data)?
    terminator: (trailing_semicolon)? @output.terminator)
] @output.keyword
