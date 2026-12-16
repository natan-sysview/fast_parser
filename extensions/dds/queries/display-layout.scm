(record_format
  definition: (record_line specification: (record_specification name: (_) @window.owner)
    functions: (function_area (window_keyword reference: (window_reference format: (_) @window.reference)))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @window.owner))
  record_keyword: (keyword_line functions: (function_area
    (window_keyword reference: (window_reference format: (_) @window.reference)))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @menu.source))
  entry: (field_definition
    definition: (field_line specification: (field_specification name: (_) @menu.field))
    continuation: (keyword_line functions: (function_area
      (menu_choice_keyword number: (_) @menu.number format: (_) @menu.target)))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @grid.record)
    functions: (function_area (grid_record_keyword)))
  record_keyword: (keyword_line functions: (function_area (grid_line_keyword
    position: (grid_line_positions geometry: (grid_line_geometry
      size: (_)? @grid.size row: (_) @grid.row column: (_) @grid.column length: (_) @grid.length))))))
