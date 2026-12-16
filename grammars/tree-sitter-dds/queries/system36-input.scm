(source_file file_keyword: (keyword_line
  functions: (function_area (user_display_management_keyword) @system36.display_management)))

(record_line specification: (record_specification name: (_) @system36.record)
  functions: (function_area (input_changed_keyword mode: (system36_changed_record) @system36.changed_record)))

(record_format
  definition: (record_line specification: (record_specification name: (_) @system36.record))
  record_keyword: (keyword_line
    functions: (function_area (input_changed_keyword mode: (system36_changed_record) @system36.changed_record))))

(input_changed_keyword indicator: (response_indicator) @change.indicator)

(retain_keys_keyword kind: (retained_key_family kind: (retained_function_keys) @system36.retain_function_keys))
(retain_keys_keyword kind: (retained_key_family kind: (retained_command_keys) @system36.retain_command_keys))
