(record_format
  definition: (record_line specification: (record_specification name: (_) @field.format))
  entry: (field_definition
    definition: (field_line specification: (field_specification
      name: (_) @field.name
      reference: (_)? @field.reference
      length: (field_length (_)? @field.length_kind)?
      type: (data_type kind: (_) @field.type)?
      decimals: (decimal_positions (_)? @field.scale_kind)?
      usage: (field_usage direction: (_) @field.usage)?))))
