(source_file file_keyword: (keyword_line functions: (function_area
  (reference_keyword file: (_) @default.file format: (_)? @default.format))))

(field_definition
  definition: (field_line
    specification: (field_specification name: (_) @inherit.local reference: (_) @inherit.flag)
    functions: (function_area
      (reference_field_keyword
        field: (record_qualified_field format: (_) @inherit.format name: (_) @inherit.field)
        source: (_)? @inherit.source))))

(field_definition
  definition: (field_line
    specification: (field_specification name: (_) @inherit.local reference: (_) @inherit.flag))
  continuation: (keyword_line functions: (function_area
    (reference_field_keyword
      field: (record_qualified_field format: (_) @inherit.format name: (_) @inherit.field)
      source: (_)? @inherit.source))))

(field_definition
  definition: (field_line specification: (field_specification name: (_) @derive.target)
    functions: (function_area
      (substring_keyword source: (_) @derive.source start: (_) @derive.start length: (_)? @derive.length))))

(join_definition
  definition: (join_line functions: (function_area (join_sources_keyword from: (_) @join.from to: (_) @join.to)))
  continuation: (keyword_line functions: (function_area (join_pair_keyword left: (_) @join.left right: (_) @join.right))))

(join_definition
  definition: (join_line functions: (function_area (join_sources_keyword from: (_) @join.from to: (_) @join.to)))
  continuation: (keyword_line functions: (function_area
    (join_duplicate_order_keyword field: (_) @join.order.field order: (_)? @join.order.direction))))
