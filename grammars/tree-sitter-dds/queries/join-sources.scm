(record_format
  definition: (record_line
    specification: (record_specification name: (_) @join.format)
    functions: (function_area (join_file_keyword file: (_) @join.slot))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @join.format))
  record_keyword: (keyword_line
    functions: (function_area (join_file_keyword file: (_) @join.slot))))

(join_definition definition: (join_line
  specification: (join_specification) @join.section
  functions: (function_area (join_sources_keyword from: (_) @join.from to: (_) @join.to))))

(join_definition
  definition: (join_line specification: (join_specification) @join.section)
  continuation: (keyword_line functions: (function_area
    (join_sources_keyword from: (_) @join.from to: (_) @join.to))))

(join_definition definition: (join_line
  specification: (join_specification) @join.section
  functions: (function_area (join_pair_keyword left: (_) @join.left right: (_) @join.right))))

(join_definition
  definition: (join_line specification: (join_specification) @join.section)
  continuation: (keyword_line functions: (function_area
    (join_pair_keyword left: (_) @join.left right: (_) @join.right))))

(join_definition definition: (join_line
  specification: (join_specification) @join.section
  functions: (function_area
    (join_duplicate_order_keyword field: (_) @join.order.field order: (_)? @join.order.direction))))

(join_definition
  definition: (join_line specification: (join_specification) @join.section)
  continuation: (keyword_line functions: (function_area
    (join_duplicate_order_keyword field: (_) @join.order.field order: (_)? @join.order.direction))))

(field_definition definition: (field_line
  specification: (field_specification name: (_) @join.field)
  functions: (function_area (join_reference_keyword source: (_) @join.field_source))))

(field_definition
  definition: (field_line specification: (field_specification name: (_) @join.field))
  continuation: (keyword_line functions: (function_area
    (join_reference_keyword source: (_) @join.field_source))))
