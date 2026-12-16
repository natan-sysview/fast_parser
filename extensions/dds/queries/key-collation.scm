(alternate_collation_keyword table: (collation_table_reference object: (_) @collation.table))

(key_definition
  definition: (key_line specification: (key_specification name: (_) @sequence.key)
    functions: (function_area (key_order_keyword [
      sign: (key_sign_mode kind: (_) @sequence.sign)
      portion: (key_sort_portion kind: (_) @sequence.byte_portion)
      collation: (_) @sequence.collation_override
    ]))))

(key_definition
  definition: (key_line specification: (key_specification name: (_) @sequence.key))
  continuation: (keyword_line functions: (function_area (key_order_keyword [
    sign: (key_sign_mode kind: (_) @sequence.sign)
    portion: (key_sort_portion kind: (_) @sequence.byte_portion)
    collation: (_) @sequence.collation_override
  ]))))

(field_definition
  definition: (field_line specification: (field_specification name: (_) @translation.field)
    functions: (function_area (translation_table_keyword table: (translation_table_reference object: (_) @translation.table)))))

(field_definition
  definition: (field_line specification: (field_specification name: (_) @translation.field))
  continuation: (keyword_line functions: (function_area (translation_table_keyword
    table: (translation_table_reference object: (_) @translation.table)))))
