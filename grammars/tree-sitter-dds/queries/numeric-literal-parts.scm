(integer sign: (numeric_sign)? @number.sign whole: (whole_digits) @number.whole) @number.literal

(decimal sign: (numeric_sign)? @number.sign whole: (whole_digits)? @number.whole
  separator: (numeric_decimal_separator) @number.separator fraction: (fraction_digits) @number.fraction) @number.literal

(float_literal sign: (numeric_sign)? @number.sign whole: (whole_digits) @number.whole
  separator: (numeric_decimal_separator)? @number.separator fraction: (fraction_digits)? @number.fraction
  exponent: (numeric_exponent sign: (numeric_sign)? @number.exponent_sign digits: (exponent_digits) @number.exponent)) @number.literal
