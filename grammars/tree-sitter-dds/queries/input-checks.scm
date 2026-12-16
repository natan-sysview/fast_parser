(source_file file_keyword: (keyword_line
  functions: (function_area (check_keyword option: (_) @check.option) @check.file_keyword)))

(record_format
  definition: (record_line specification: (record_specification name: (specification_name) @check.record)
    functions: (function_area (check_keyword option: (_) @check.option))))

(record_format
  definition: (record_line specification: (record_specification name: (specification_name) @check.record))
  record_keyword: (keyword_line functions: (function_area (check_keyword option: (_) @check.option))))

(field_definition
  definition: (field_line specification: (field_specification name: (specification_name) @check.field)
    functions: (function_area (check_keyword option: (_) @check.option))))

(field_definition
  definition: (field_line specification: (field_specification name: (specification_name) @check.field))
  (keyword_line functions: (function_area (check_keyword option: (_) @check.option))))

(check_keyword option: (validity_check_option kind: (modulus_check
  on_submit: (_) @check.on_submit)))

(check_keyword option: (validity_check_option kind: (modulus_check
  while_typing: (_) @check.while_typing)))
