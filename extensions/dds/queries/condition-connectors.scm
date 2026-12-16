(condition connector: (and_connector) @condition.and)
(condition connector: (or_connector) @condition.or)
(indicator_test negation: (negation)? @indicator.negation number: (indicator_number) @indicator.number)
(display_size_test negation: (display_size_negation)? @size.negation name: (display_size_name) @size.name)
