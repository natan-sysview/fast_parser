(record_format
  definition: (record_line specification: (record_specification name: (_) @display.owner)
    functions: (function_area (menu_display_keyword mode: (referenced_menu_display
      format: (_) @display.target choice_field: (_) @display.selection input_field: (_)? @display.input)))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @display.owner))
  record_keyword: (keyword_line functions: (function_area (menu_display_keyword mode: (referenced_menu_display
    format: (_) @display.target choice_field: (_) @display.selection input_field: (_)? @display.input)))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @display.owner)
    functions: (function_area (menu_display_keyword
      mode: (local_menu_display input_field: (_)? @display.input) @display.local))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @display.owner))
  record_keyword: (keyword_line functions: (function_area (menu_display_keyword
    mode: (local_menu_display input_field: (_)? @display.input) @display.local))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @choice.owner))
  entry: (field_definition
    definition: (field_line specification: (field_specification name: (_) @choice.field)
      functions: (function_area (menu_choice_keyword
        number: (_) @choice.number format: (_) @choice.target
        text: [(menu_literal_label literal: (_) @choice.label_literal)
               (menu_dynamic_label source: (_) @choice.label_field)]
        return_field: (_)? @choice.return
        terminator: (_)? @choice.terminator)))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @choice.owner))
  entry: (field_definition
    definition: (field_line specification: (field_specification name: (_) @choice.field))
    continuation: (keyword_line functions: (function_area (menu_choice_keyword
      number: (_) @choice.number format: (_) @choice.target
      text: [(menu_literal_label literal: (_) @choice.label_literal)
             (menu_dynamic_label source: (_) @choice.label_field)]
      return_field: (_)? @choice.return
      terminator: (_)? @choice.terminator)))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @pulldown.format)
    functions: (function_area (pull_down_keyword
      indicator: (pull_down_indicators mode: (_) @pulldown.indicators)?
      cursor: (pull_down_cursor mode: (_) @pulldown.cursor)?))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @pulldown.format))
  record_keyword: (keyword_line functions: (function_area (pull_down_keyword
    indicator: (pull_down_indicators mode: (_) @pulldown.indicators)?
    cursor: (pull_down_cursor mode: (_) @pulldown.cursor)?))))
