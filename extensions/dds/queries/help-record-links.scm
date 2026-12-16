(source_file file_keyword: (keyword_line
  condition: (condition)? @help.condition
  functions: (function_area
    (help_record_keyword format: (_) @help.target file: (_)? @help.file) @help.default)))

(record_format
  definition: (record_line specification: (record_specification name: (_) @help.owner))
  entry: (help_definition
    definition: (help_line condition: (condition)? @help.condition
      functions: (function_area
        (help_record_keyword format: (_) @help.target file: (_)? @help.file) @help.area))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @help.owner))
  entry: (help_definition
    continuation: (keyword_line guard: (condition_prefix)? @help.guard
      condition: (condition)? @help.condition
      functions: (function_area
        (help_record_keyword format: (_) @help.target file: (_)? @help.file) @help.area))))
