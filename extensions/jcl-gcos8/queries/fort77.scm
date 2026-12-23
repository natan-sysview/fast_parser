(compile_card compiler: (compiler_directive kind: (fort77_compiler_directive)) @fort77.compiler)
(compile_card
  compiler: (compiler_directive kind: (fort77_compiler_directive)) @fort77.option_owner
  option: [
    (fort77_ansi_diagnostics) @fort77.ansi
    (fort77_implicit_conversion) @fort77.implicit_conversion
    (fort77_implicit_declaration) @fort77.implicit_declaration
    (fort77_common_reference_policy) @fort77.common_reference
    (fort77_format_encoding) @fort77.format_encoding
    (fort77_parameter_checks) @fort77.parameter_checks
    (fort77_subscript_policy) @fort77.subscript_policy
  ] @fort77.option)
(compile_card compiler: (compiler_directive kind: (fort77_compiler_directive))
  (continuation_marker) @fort77.continuation)
(compile_card compiler: (compiler_directive kind: (fort77_compiler_directive))
  option: (input_listing) @fort77.input_listing)
(compile_card compiler: (compiler_directive kind: (fort77_compiler_directive))
  option: (output_listing) @fort77.output_listing)
(activity start: (compile_card compiler: (compiler_directive kind: (fort77_compiler_directive))) @fort77.source_owner
  source_inclusion: (submission_select_card target: (catalog_path) @fort77.source_include))
