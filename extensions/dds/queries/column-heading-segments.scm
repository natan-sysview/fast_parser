(column_heading_line segment: (heading_text_segment) @heading.text)

(column_heading_line segment: (heading_escaped_quote) @heading.quote)

(column_heading_line continuation: (heading_strip_continuation) @heading.continuation.strip)

(column_heading_line continuation: (heading_preserve_continuation) @heading.continuation.preserve)

(column_heading_line !segment !continuation) @heading.empty
