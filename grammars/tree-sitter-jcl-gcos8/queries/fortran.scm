(compile_card compiler: (compiler_directive kind: (fortran_compiler_directive)) @fortran.compiler
  option: (fortran_source_form)? @fortran.source_form)
(compile_card option: (fortran_line_numbers) @fortran.line_numbers)
(compile_card option: (fortran_execution_charset) @fortran.execution_charset)
(compile_card option: (fortran_storage_map) @fortran.storage_map)
(compile_card option: (fortran_cross_reference) @fortran.cross_reference)
(compile_card option: (fortran_optimization) @fortran.optimization)
(compile_card option: (fortran_warning_policy) @fortran.warning_policy)
(compile_card option: (fortran_debugging_system) @fortran.debugging_system)
(compile_card option: (fortran_database_interface) @fortran.database_interface)
(compile_card option: (fortran_subschema_listing) @fortran.subschema_listing)
(compile_card compiler: (compiler_directive kind: (fortran_compiler_directive))
  option: (input_listing) @fortran.input_listing)
(compile_card compiler: (compiler_directive kind: (fortran_compiler_directive))
  option: (output_listing) @fortran.output_listing)

(activity start: (compile_card compiler: (compiler_directive kind: (fortran_compiler_directive))) @fortran.source_owner
  source_inclusion: (submission_select_card target: (catalog_path) @fortran.source_include) @fortran.source_include_card)
(activity start: (compile_card compiler: (compiler_directive kind: (fortran_compiler_directive))) @fortran.source_owner
  input: (compiler_source_block) @fortran.inline_source)
(activity start: (compile_card compiler: (compiler_directive kind: (fortran_compiler_directive))) @fortran.source_owner
  card: (prmfl_card file_code: (file_code role: (sstar_file_code) @fortran.source_code)
    path: (catalog_path) @fortran.source_path) @fortran.source_prmfl)

; Written adjacency only: an external submission may expand to arbitrary cards.
(job
  [
    (activity start: (compile_card compiler: (compiler_directive kind: (fortran_compiler_directive))))
    (configured_activity activity: (activity
      start: (compile_card compiler: (compiler_directive kind: (fortran_compiler_directive)))))
  ]
  . (activity start: (execute_card) @fortran.execute)
  . (submission_select_card target: (catalog_path) @fortran.after_execute_include) @fortran.after_execute_card)
