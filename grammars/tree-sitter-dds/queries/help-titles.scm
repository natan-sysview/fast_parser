(source_file
  file_keyword: (keyword_line functions: (function_area
    (help_title_keyword title: (help_title_literal) @help.file_title))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @help.format)
    functions: (function_area (help_title_keyword title: (help_title_literal) @help.record_title))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @help.format))
  record_keyword: (keyword_line condition: (condition)? @help.condition
    functions: (function_area (help_title_keyword title: (help_title_literal) @help.record_title))))

(help_title_literal segment: (description_escaped_quote) @help.escaped_quote)
(help_title_literal continuation: (description_strip_continuation) @help.strip)
(help_title_literal continuation: (description_preserve_continuation) @help.preserve)
