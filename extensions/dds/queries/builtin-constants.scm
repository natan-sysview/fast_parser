(constant_field_definition
  definition: (constant_field_line
    specification: (constant_field_specification location: (_) @builtin.location)
    functions: (function_area [
      (date_keyword
        source: (date_source clock: (_) @builtin.clock)?
        year_width: (date_year_width digits: (_) @builtin.year)?)
      (time_keyword)
      (user_name_keyword)
      (system_name_keyword)
    ] @builtin.keyword)))

(constant_field_definition
  definition: (constant_field_line
    specification: (constant_field_specification location: (_) @builtin.location))
  continuation: (keyword_line
    functions: (function_area [
      (date_keyword
        source: (date_source clock: (_) @builtin.clock)?
        year_width: (date_year_width digits: (_) @builtin.year)?)
      (time_keyword)
      (user_name_keyword)
      (system_name_keyword)
    ] @builtin.keyword)))
