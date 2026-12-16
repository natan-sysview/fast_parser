(mouse_button_keyword
  event: (pointer_event) @mouse.event
  trailing_event: (pointer_event)? @mouse.trailing
  action: (_) @mouse.action)

(alternative_help_key_keyword key: (attention_key) @help.key)
(alternative_page_key_keyword
  direction: (alternative_page_direction) @page.direction
  key: (command_function_key) @page.key)

(record_format
  definition: (record_line specification: (record_specification name: (_) @cursor.format))
  entry: (field_definition definition: (field_line
    specification: (field_specification name: (_) @cursor.from)
    functions: (function_area (cursor_progression_field_keyword target: (cursor_progression_target) @cursor.to)))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @cursor.format))
  entry: (field_definition
    definition: (field_line specification: (field_specification name: (_) @cursor.from))
    continuation: (keyword_line
      functions: (function_area (cursor_progression_field_keyword target: (cursor_progression_target) @cursor.to)))))

(cursor_output_location_keyword
  row_field: (cursor_coordinate_source) @cursor.source_row
  column_field: (cursor_coordinate_source) @cursor.source_column)

(cursor_location_keyword
  record: (cursor_name_receiver) @cursor.record_receiver
  field: (cursor_name_receiver) @cursor.field_receiver
  position: (cursor_offset_receiver)? @cursor.offset_receiver)

(cursor_location_keyword
  mode: (window_cursor_mode)
  row: (cursor_display_receiver) @cursor.display_row
  column: (cursor_display_receiver) @cursor.display_column
  secondary_row: (cursor_window_receiver)? @cursor.window_row
  secondary_column: (cursor_window_receiver)? @cursor.window_column)

(cursor_location_keyword
  mode: (mouse_cursor_mode)
  row: (cursor_display_receiver) @cursor.display_row
  column: (cursor_display_receiver) @cursor.display_column
  secondary_row: (cursor_mouse_receiver)? @cursor.mouse_row
  secondary_column: (cursor_mouse_receiver)? @cursor.mouse_column)
