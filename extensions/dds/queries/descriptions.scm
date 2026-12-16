(text_keyword text: (description_literal) @description.literal)

(description_literal segment: (description_segment) @description.text)

(description_literal segment: (description_escaped_quote) @description.quote)

(description_literal continuation: (description_strip_continuation) @description.continuation.strip)

(description_literal continuation: (description_preserve_continuation) @description.continuation.preserve)
