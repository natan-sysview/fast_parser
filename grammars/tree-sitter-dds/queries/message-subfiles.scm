(record_format
  definition: (record_line
    specification: (record_specification name: (_) @message_subfile.format)
    functions: (function_area (subfile_message_record_keyword row: (message_subfile_start_row) @message_subfile.row))))
(record_format
  definition: (record_line specification: (record_specification name: (_) @message_subfile.format))
  record_keyword: (keyword_line
    functions: (function_area (subfile_message_record_keyword row: (message_subfile_start_row) @message_subfile.row))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @message_subfile.owner))
  entry: (field_definition definition: (field_line
    specification: (field_specification name: (_) @message_subfile.key)
    functions: (function_area (subfile_message_key_keyword)))))
(record_format
  definition: (record_line specification: (record_specification name: (_) @message_subfile.owner))
  entry: (field_definition
    definition: (field_line specification: (field_specification name: (_) @message_subfile.key))
    continuation: (keyword_line functions: (function_area (subfile_message_key_keyword)))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @message_subfile.owner))
  entry: (field_definition definition: (field_line
    specification: (field_specification name: (_) @message_subfile.queue)
    functions: (function_area (subfile_program_queue_keyword length: (_)? @message_subfile.queue_bytes)))))
(record_format
  definition: (record_line specification: (record_specification name: (_) @message_subfile.owner))
  entry: (field_definition
    definition: (field_line specification: (field_specification name: (_) @message_subfile.queue))
    continuation: (keyword_line
      functions: (function_area (subfile_program_queue_keyword length: (_)? @message_subfile.queue_bytes)))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @subfile_message.control))
  record_keyword: (keyword_line
    condition: (condition term: (condition_term
      (indicator_test negation: (_)? @subfile_message.negation number: (_) @subfile_message.activation)))?
    functions: (function_area (subfile_message_keyword
      message: (_) @subfile_message.text indicator: (_)? @subfile_message.response))))
