(check_message_id_keyword
  message_id: (_) @check.message_id
  file: (_) @check.file
  data: [
    (message_replacement_field name: (_) @check.data)
    (deferred_message_replacement_field name: (_) @check.deferred_data)
  ]?
  terminator: (trailing_semicolon)? @check.terminator)
