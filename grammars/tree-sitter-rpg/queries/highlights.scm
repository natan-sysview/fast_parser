[(line_comment) (fixed_comment)] @comment
(fully_free) @keyword.directive
(include_directive_kind) @keyword.directive
[(string_literal) (sql_string)] @string
[(number_literal) (sql_number)] @number
(special_value) @constant.builtin
(builtin_name) @function.builtin
[(data_type_name) (data_type_code)] @type
[(definition_name) (name_fragment)] @variable
