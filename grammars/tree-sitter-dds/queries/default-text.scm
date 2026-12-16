(implicit_display_default value: (display_constant_literal) @default.implicit)

(default_keyword value: (default_text text: (default_text_literal) @default.explicit))

(default_keyword value: (default_empty_string) @default.empty)

[(default_text_literal segment: (description_segment) @default.text)
 (display_constant_literal segment: (description_segment) @default.text)]

[(default_text_literal segment: (description_escaped_quote) @default.quote)
 (display_constant_literal segment: (description_escaped_quote) @default.quote)]

[(default_text_literal continuation: (description_strip_continuation) @default.continuation.strip)
 (display_constant_literal continuation: (description_strip_continuation) @default.continuation.strip)]

[(default_text_literal continuation: (description_preserve_continuation) @default.continuation.preserve)
 (display_constant_literal continuation: (description_preserve_continuation) @default.continuation.preserve)]
