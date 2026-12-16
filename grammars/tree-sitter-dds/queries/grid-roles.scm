(grid_box_geometry
  size: (_)? @box.size
  row: (_) @box.row column: (_) @box.column depth: (_) @box.depth width: (_) @box.width)

(grid_line_geometry
  size: (_)? @line.size
  row: (_) @line.row column: (_) @line.column length: (_) @line.length)

(grid_box_type
  kind: (_) @box.kind horizontal_rule: (_)? @box.horizontal_rule vertical_rule: (_)? @box.vertical_rule)

(grid_line_type
  edge: (_) @line.edge repeat: (_)? @line.repeat interval: (_)? @line.interval)

(grid_fixed_extent value: (_) @grid.fixed)
(grid_program_extent source: (_) @grid.source)
(grid_color_clause value: (_) @grid.color)
(grid_line_style_clause value: (_) @grid.stroke)
(grid_control_clause field: (_) @grid.control)
(grid_box_keyword separator: (grid_clause_separator) @grid.separator)
(grid_line_keyword separator: (grid_clause_separator) @grid.separator)
(grid_box_positions direct: (grid_direct_position) @box.direct_position)
(grid_fixed_extent value: (continued_positive_integer) @grid.continued_fixed)
(grid_clear_keyword scope: (grid_clear_all) @clear.all)
(grid_clear_keyword scope: (grid_clear_region position: (grid_box_positions
  geometry: (grid_box_geometry size: (_)? @clear.size
    row: (_) @clear.row column: (_) @clear.column depth: (_) @clear.depth width: (_) @clear.width))))
