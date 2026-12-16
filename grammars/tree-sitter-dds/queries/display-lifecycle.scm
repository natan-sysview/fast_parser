(source_file file_keyword: (keyword_line functions: (function_area
  (passed_record_keyword target: (passed_input_format name: (_) @pass.target)))))

(record_format definition: (record_line specification: (record_specification
  name: (specification_name) @format.definition)))

(record_format
  definition: (record_line
    specification: (record_specification name: (_) @stream.record)
    functions: (function_area (user_defined_format_keyword) @stream.keyword)))

(record_format
  definition: (record_line specification: (record_specification name: (_) @stream.record))
  record_keyword: (keyword_line functions: (function_area (user_defined_format_keyword) @stream.keyword)))

(record_format
  definition: (record_line
    condition: (condition)? @erase.condition
    specification: (record_specification name: (specification_name) @erase.owner)
    functions: (function_area (erase_records_keyword target: (_) @erase.target))))

(record_format
  definition: (record_line specification: (record_specification name: (specification_name) @erase.owner))
  record_keyword: (keyword_line
    condition: (condition)? @erase.condition
    functions: (function_area (erase_records_keyword target: (_) @erase.target))))

(record_format
  definition: (record_line specification: (record_specification name: (specification_name) @lifecycle.format))
  record_keyword: (keyword_line
    condition: (condition term: (condition_term (indicator_test number: (_) @lifecycle.indicator)))
    functions: (function_area (unlock_keyboard_keyword) @lifecycle.action)))

(record_format
  definition: (record_line specification: (record_specification name: (specification_name) @help.format))
  entry: (help_definition
    definition: (help_line functions: (function_area (help_area_keyword) @help.area))
    continuation: (keyword_line functions: (function_area (help_exclude_keyword) @help.item_only))))

(clear_lines_keyword mode: (clear_lines_mode kind: (_) @lines.mode))
(clear_lines_keyword lines: (_) @lines.count)
(erase_input_keyword scope: (erase_input_scope kind: (_) @input.scope))
(modified_data_tag_off_keyword scope: (modified_data_tag_scope kind: (_) @tags.scope))
