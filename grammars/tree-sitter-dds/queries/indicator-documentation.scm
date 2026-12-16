(indicator_text_keyword indicator: (indicator_reference) @documentation.indicator
  text: (indicator_documentation_literal) @documentation.literal)

(indicator_documentation_literal segment: (description_segment) @documentation.text)
(indicator_documentation_literal segment: (description_escaped_quote) @documentation.quote)
(indicator_documentation_literal continuation: (description_strip_continuation) @documentation.strip)
(indicator_documentation_literal continuation: (description_preserve_continuation) @documentation.preserve)
