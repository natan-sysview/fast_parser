(source_file file_keyword: (keyword_line functions: (function_area
  (response_key_keyword key: (response_key family: (_) @key.family number: (_) @key.number)
    indicator: (response_indicator)? @key.response_indicator
    text: (_)? @key.text))))

(record_format definition: (record_line
  specification: (record_specification name: (_) @key.format)
  functions: (function_area
    (response_key_keyword key: (response_key family: (_) @key.family number: (_) @key.number)
      indicator: (response_indicator)? @key.response_indicator
      text: (_)? @key.text))))

(record_format definition: (record_line specification: (record_specification name: (_) @key.format))
  record_keyword: (keyword_line functions: (function_area
    (response_key_keyword key: (response_key family: (_) @key.family number: (_) @key.number)
      indicator: (response_indicator)? @key.response_indicator
      text: (_)? @key.text))))
