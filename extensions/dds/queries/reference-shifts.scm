(record_format
  definition: (record_line specification: (record_specification name: (_) @shift.record))
  entry: (field_definition
    definition: (field_line
      specification: (field_specification name: (_) @shift.field)
      functions: (function_area
        (reference_shift_keyword shift: (keyboard_shift kind: (_) @shift.kind) @shift.code)))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @shift.record))
  entry: (field_definition
    definition: (field_line specification: (field_specification name: (_) @shift.field))
    continuation: (keyword_line functions: (function_area
      (reference_shift_keyword shift: (keyboard_shift kind: (_) @shift.kind) @shift.code)))))
