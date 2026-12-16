(dbcs_type kind: (dbcs_only_type) @dbcs.only)
(dbcs_type kind: (dbcs_either_type) @dbcs.either)
(dbcs_type kind: (dbcs_open_type) @dbcs.open)
(dbcs_type kind: (dbcs_graphic_type) @dbcs.graphic)

(dbcs_conversion_keyword key: (_) @conversion.key prompt_line: (dbcs_prompt_line) @conversion.line)

(field_definition
  definition: (field_line specification: (field_specification name: (_) @segment.field)
    functions: (function_area (continued_entry_field_keyword width: (_) @segment.width))))

(field_definition
  definition: (field_line specification: (field_specification name: (_) @segment.field))
  continuation: (keyword_line functions: (function_area (continued_entry_field_keyword width: (_) @segment.width))))

(field_definition
  definition: (field_line specification: (field_specification name: (_) @alternate.field)
    functions: (function_area (alternate_dbcs_type_keyword) @alternate.mode)))

(field_definition
  definition: (field_line specification: (field_specification name: (_) @alternate.field))
  continuation: (keyword_line functions: (function_area (alternate_dbcs_type_keyword) @alternate.mode)))
