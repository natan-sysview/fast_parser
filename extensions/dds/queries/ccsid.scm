(ccsid_keyword
  value: (program_supplied_ccsid field: (ccsid_source_field) @ccsid.runtime_field))

(ccsid_keyword value: [(ccsid_number) (continued_ccsid_number)] @ccsid.literal)

(ccsid_keyword value: (referenced_ccsid) @ccsid.inherited)

(ccsid_keyword display_length: (ccsid_code_unit_length units: (_) @ccsid.code_units))

(ccsid_keyword display_length: (minimum_display_length) @ccsid.minimum_length)

(ccsid_keyword display_length: (explicit_display_length positions: (_) @ccsid.screen_positions))

(ccsid_keyword display_length: (explicit_display_length mode: (explicit_display_length_mode) @ccsid.explicit_length))

(ccsid_keyword conversion: (ccsid_conversion mode: (_) @ccsid.print_conversion))

(ccsid_keyword normalization: (ccsid_normalization) @ccsid.normalize)
