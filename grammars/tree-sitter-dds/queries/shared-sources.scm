(source_file file_keyword: (keyword_line functions: (function_area
  (reference_access_path_keyword file: (access_path_file_reference object: (_) @path.file)))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @format.name)
    functions: (function_area (format_keyword file: (shared_format_file_reference object: (_) @format.file)))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @format.name))
  record_keyword: (keyword_line functions: (function_area
    (format_keyword file: (shared_format_file_reference object: (_) @format.file)))))
