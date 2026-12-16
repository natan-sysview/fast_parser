(display_size_keyword primary: (_) @display_size.primary)

(display_size_keyword secondary: (_) @display_size.secondary)

(display_size_test negation: (display_size_negation)? @display_size.negation
  name: (display_size_name) @display_size.condition)

(alternate_display_location negation: (display_size_negation)? @alternate.negation
  size: (display_size_name) @alternate.condition)
