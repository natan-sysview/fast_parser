(record_format
  definition: (record_line specification: (record_specification name: (_) @format))
  entry: (help_definition
    definition: (help_line functions: (function_area
      (help_area_keyword area: (help_constant_area identifier: (_) @area.id))))
    continuation: (keyword_line functions: (function_area
      (help_record_keyword format: (_) @help.record)))))

(record_format
  definition: (record_line specification: (record_specification name: (_) @format))
  entry: (constant_field_definition
    definition: (constant_field_line
      specification: (constant_field_specification location: (display_location row: (_) @constant.row column: (_) @constant.column))
      functions: (function_area (help_identifier_keyword identifier: (_) @constant.id)))))

(help_area_keyword area: (help_rectangle
  top: (_) @area.top left: (_) @area.left bottom: (_) @area.bottom right: (_) @area.right))
(help_area_keyword area: (help_field_area field: (_) @area.field choice: (_)? @area.choice))
(help_area_keyword area: (help_area_mode kind: (_) @area.mode))

(help_document_keyword label: (_) @document.label document: (_) @document.name folder: (_) @document.path)
(help_folder_path folder: (_) @document.folder)
(help_panel_group_keyword module: (_) @panel.module group: (_) @panel.group)
