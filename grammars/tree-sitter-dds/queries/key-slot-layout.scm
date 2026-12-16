(record_format
  definition: (record_line specification: (record_specification name: (_) @key_slot.format))
  entry: (key_definition definition: (key_line
    specification: (key_specification name: (specification_name) @key_slot.field))) @key_slot.entry)

(record_format
  definition: (record_line specification: (record_specification name: (_) @key_slot.format))
  entry: (key_definition definition: (key_line
    specification: (key_specification placeholder: (no_key_field) @key_slot.placeholder))) @key_slot.entry)
