(hexadecimal_literal) @hex.literal

(hexadecimal_literal byte: (hexadecimal_byte) @hex.byte)

(hexadecimal_byte (continued_hexadecimal_byte) @hex.split_byte)

(hexadecimal_literal continuation: (hexadecimal_continuation) @hex.continuation)

(hexadecimal_literal continued_open: (continued_hexadecimal_open) @hex.split_open)

(default_keyword value: (default_hexadecimal bytes: (hexadecimal_literal) @hex.default))

(comparison_keyword operand: (hexadecimal_literal) @hex.comparison)

(range_keyword lower: (hexadecimal_literal) @hex.lower)

(range_keyword upper: (hexadecimal_literal) @hex.upper)

(values_keyword value: (hexadecimal_literal) @hex.value)
