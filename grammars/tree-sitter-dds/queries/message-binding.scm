(constant_field_definition
  definition: (constant_field_line
    specification: (constant_field_specification location: (_) @message.location)
    functions: (function_area (message_constant_keyword
      length: (message_constant_length) @message.bytes
      message_id: (message_identifier) @message.id
      file: (_) @message.file))))

(constant_field_definition
  definition: (constant_field_line
    specification: (constant_field_specification location: (_) @message.location))
  continuation: (keyword_line functions: (function_area (message_constant_keyword
    length: (message_constant_length) @message.bytes
    message_id: (message_identifier) @message.id
    file: (_) @message.file))))

(message_id_keyword
  message_id: (dynamic_message_id
    prefix: (message_prefix)? @message.prefix
    field: (field_parameter) @message.id_field))

(message_id_keyword file: (message_file_reference
  library: (message_library_field) @message.library_field))
(message_id_keyword file: (message_file_reference
  name: (message_file_field) @message.file_field))
(message_id_keyword file: (message_file_reference
  name: (system36_message_file) @message.system36_file))
