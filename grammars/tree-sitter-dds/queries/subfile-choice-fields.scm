(record_format
  definition: (record_line specification: (record_specification name: (_) @choice.detail))
  entry: (field_definition
    definition: (field_line specification: (field_specification name: (_) @choice.status_field)
      functions: (function_area (subfile_choice_control_keyword) @choice.status_keyword))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @choice.detail))
  entry: (field_definition
    definition: (field_line specification: (field_specification name: (_) @choice.status_field))
    continuation: (keyword_line functions: (function_area (subfile_choice_control_keyword) @choice.status_keyword))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @choice.control)
    functions: (function_area [
      (subfile_single_choice_keyword) @choice.single
      (subfile_multiple_choice_keyword
        selected_count: (subfile_selection_count_receiver name: (_) @choice.count_field)?) @choice.multiple
    ])))

(record_format
  definition: (record_line specification: (record_specification name: (_) @choice.control))
  record_keyword: (keyword_line functions: (function_area [
    (subfile_single_choice_keyword) @choice.single
    (subfile_multiple_choice_keyword
      selected_count: (subfile_selection_count_receiver name: (_) @choice.count_field)?) @choice.multiple
  ])))
