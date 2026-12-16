(record_line
  specification: (record_specification name: (_) @physical.format)
  functions: (function_area
    (physical_file_keyword file: (_) @physical.file)))

(record_line
  specification: (record_specification name: (_) @join.format)
  functions: (function_area
    (join_file_keyword file: (_) @join.file)))

(join_line
  functions: (function_area
    (join_sources_keyword from: (_) @join.from to: (_) @join.to)
    (join_pair_keyword left: (_) @join.left right: (_) @join.right)))

(field_definition
  definition: (field_line
    specification: (field_specification name: (_) @inherited.local)
    functions: (function_area
      (reference_field_keyword field: (_) @inherited.field source: (_)? @inherited.source))))

(field_definition
  definition: (field_line specification: (field_specification name: (_) @inherited.local))
  continuation: (keyword_line
    functions: (function_area
      (reference_field_keyword field: (_) @inherited.field source: (_)? @inherited.source))))

(field_line
  condition: (condition
    term: (condition_term (indicator_test negation: (_)? @screen.negation number: (_) @screen.indicator)))
  specification: (field_specification
    name: (_) @screen.field
    location: (display_location row: (_) @screen.row column: (_) @screen.column)))

(field_definition
  definition: (field_line specification: (field_specification name: (_) @attribute.field))
  continuation: (keyword_line
    condition: (condition
      term: (condition_term (indicator_test negation: (_)? @attribute.negation number: (_) @attribute.indicator)))
    functions: (function_area (display_attribute_keyword attribute: (_) @attribute.value))))

(selection_clause
  definition: (select_line specification: (select_specification field: (_) @selection.field)
    functions: (function_area (comparison_keyword operator: (_) @selection.operator operand: (_) @selection.operand))))

(field_definition
  definition: (field_line specification: (field_specification name: (_) @guard.field))
  continuation: (keyword_line
    guard: (condition_prefix
      line: (condition_line condition: (condition
        term: (condition_term (indicator_test number: (_) @guard.indicator)))))
    condition: (condition connector: (_) @guard.connector
      term: (condition_term (indicator_test number: (_) @guard.target_indicator)))
    functions: (function_area (display_attribute_keyword attribute: (_) @guard.attribute))))

(record_line
  specification: (record_specification name: (_) @subfile.control)
  functions: (function_area
    (subfile_control_keyword format: (_) @subfile.format)))
