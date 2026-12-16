(_ indicator: (response_indicator) @response.indicator
  text: (response_indicator_comment) @response.comment)

(response_indicator_comment segment: (description_segment) @response.text)

(response_indicator_comment segment: (description_escaped_quote) @response.quote)

(response_indicator_comment continuation: (description_strip_continuation) @response.continuation.strip)

(response_indicator_comment continuation: (description_preserve_continuation) @response.continuation.preserve)
