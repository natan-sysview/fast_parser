(dbcs_span shift_out: (dbcs_shift_out) @dbcs.open data: (dbcs_payload) @dbcs.data
  shift_in: (dbcs_shift_in) @dbcs.close)

(dbcs_graphic_literal graphic: (dbcs_span) @dbcs.graphic)

(default_keyword value: (default_graphic text: (dbcs_graphic_literal) @dbcs.default))

(comparison_keyword operand: (dbcs_graphic_literal) @dbcs.comparison)

(range_keyword lower: (dbcs_graphic_literal) @dbcs.lower)

(range_keyword upper: (dbcs_graphic_literal) @dbcs.upper)

(values_keyword value: (dbcs_graphic_literal) @dbcs.value)
