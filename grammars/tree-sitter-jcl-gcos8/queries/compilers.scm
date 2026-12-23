(compile_card compiler: (compiler_directive) @compiler.directive)
(program_card target: (b_program_name) @b.invocation
  option: (b_program_option (_) @b.option))
(b_debug_tables policy: (_) @b.debug_tables_policy)
(b_source_form policy: (_) @b.source_form_policy)
(b_source_listing policy: (_) @b.source_listing_policy)
(select_card target: (catalog_path (b_toolchain_select stage: (_) @b.deck_stage) @b.deck_path))
(select_card target: (catalog_path (pascal_toolchain_select stage: (_) @pascal.deck_stage) @pascal.deck_path))
(select_card target: (catalog_path (c_toolchain_profile profile: (c_ssc_profile)) @c.profile_path))
(select_card target: (catalog_path
  (c_toolchain_compile_select stage: (toolchain_compile_stage) @c.compile_stage) @c.compile_path)
  command: (c_batch_command_line)? @c.command_line)
(select_card target: (catalog_path
  (c_toolchain_load_select stage: (_) @c.load_stage) @c.load_path))
(c_toolchain_load
  setup: (execution_setup card: (library_card file_code: (file_code) @c.requested_library_code))
  selection: (select_card target: (catalog_path (c_toolchain_load_select) @c.local_load)))
(c_toolchain_load
  selection: (select_card target: (catalog_path (c_toolchain_load_select) @c.local_load))
  card: (prmfl_card file_code: (file_code) @c.local_load_code path: (catalog_path) @c.local_load_file))
(c_toolchain_load
  setup: (execution_setup card: (option_card option: (compiler_option
    (load_execution_option policy: (load_without_run) @c.load_without_run))))
  selection: (select_card target: (catalog_path (c_toolchain_load_select) @c.local_load)))
(c_toolchain_load
  setup: (execution_setup card: (option_card option: (compiler_option
    (save_image_option name: (image_name) @c.saved_image_name))))
  selection: (select_card target: (catalog_path (c_toolchain_load_select) @c.local_load))
  card: (prmfl_card file_code: (file_code role: (hstar_file_code) @c.saved_image_code)
    access: [(access_mode permission: (write_permission))
             (access_mode additional_permission: (write_permission))]
    organization: (random_organization)
    path: (catalog_path) @c.saved_image_path))
(c_toolchain_compilation
  selection: (select_card !command target: (catalog_path (c_toolchain_compile_select)) @c.cz_compile_path)
  input: (ssc_command_data
    header: (data_card file_code: (file_code role: (cz_file_code) @c.cz_file_code)) @c.cz_header
    . record: [(ssc_command_record) (data_record)] @c.cz_bcd_command))
(c_toolchain_compilation
  selection: (select_card !command target: (catalog_path (c_toolchain_compile_select)) @c.cz_compile_path)
  input: (ssc_command_data
    header: (data_card file_code: (file_code role: (cz_file_code) @c.cz_file_code)) @c.cz_header
    . media: (ssc_ascii_command_block header: (ascii_card) @c.cz_ascii_header .
      record: [(ssc_command_record) (ascii_input_record)] @c.cz_ascii_command
      terminator: (enx_card) @c.cz_ascii_end)))
(ssc_command source: (ssc_file) @ssc.source)
(ssc_define symbol: (ssc_macro_name) @ssc.macro value: (ssc_macro_value)? @ssc.value)
(ssc_listing part: (ssc_listing_part) @ssc.listing_part)
(ssc_file_option name: (ssc_assignment_name) @ssc.file_option file: (ssc_file) @ssc.file)
(ssc_quantity_option name: (ssc_assignment_name) @ssc.quantity_kind count: (integer) @ssc.quantity)
(ssc_text_option name: (ssc_assignment_name) @ssc.text_option value: (ssc_text) @ssc.text)
(ssc_switch sign: (ssc_sign) @ssc.sign name: (ssc_switch_name) @ssc.switch)
(ssc_switch sign: (ssc_sign) @ssc.sign name: (ssc_unverified_switch_name) @ssc.unverified_switch)
(ssc_use symbol: (ssc_use_symbol) @ssc.use)
(activity start: (program_card target: (b_program_name) @b.compile_program)
  . inclusion: (select_card target: (catalog_path (b_toolchain_select stage: (toolchain_compile_stage)))) @b.compile_select)
(activity start: (program_card target: (pascal_program_name) @pascal.compile_program)
  . inclusion: (select_card target: (catalog_path
    (pascal_toolchain_select stage: (toolchain_compile_stage)))) @pascal.compile_select)
(activity start: (program_card target: (b_program_name) @b.source_owner)
  . inclusion: (select_card target: (catalog_path (b_toolchain_select stage: (toolchain_compile_stage))))
  . card: (prmfl_card file_code: (file_code role: (sstar_file_code) @b.source_code)
    (catalog_path) @b.source_path))
(activity start: (program_card target: (pascal_program_name) @pascal.source_owner)
  . inclusion: (select_card target: (catalog_path (pascal_toolchain_select stage: (toolchain_compile_stage))))
  . card: (prmfl_card file_code: (file_code role: (sstar_file_code) @pascal.source_code)
    (catalog_path) @pascal.source_path))
(activity start: (program_card target: (b_program_name) @b.inline_owner)
  . inclusion: (select_card target: (catalog_path (b_toolchain_select stage: (toolchain_compile_stage))))
  input: (compiler_source_block record: (compiler_source_record) @b.inline_source))
(activity start: (program_card target: (b_program_name) @b.ascii_owner)
  . inclusion: (select_card target: (catalog_path (b_toolchain_select stage: (toolchain_compile_stage))))
  input: (ascii_input_block header: (ascii_card) @b.ascii_header
    record: (ascii_input_record) @b.ascii_source))
(activity start: (program_card target: (b_program_name) @b.jrn_owner)
  . inclusion: (select_card target: (catalog_path (b_toolchain_select stage: (toolchain_compile_stage))))
  source_inclusion: (submission_select_card target: (catalog_path) @b.jrn_source))
(activity start: (program_card target: (pascal_program_name) @pascal.inline_owner)
  . inclusion: (select_card target: (catalog_path (pascal_toolchain_select stage: (toolchain_compile_stage))))
  input: (compiler_source_block record: (compiler_source_record) @pascal.inline_source))
(activity start: (program_card target: (pascal_program_name) @pascal.ascii_owner)
  . inclusion: (select_card target: (catalog_path (pascal_toolchain_select stage: (toolchain_compile_stage))))
  input: (ascii_input_block header: (ascii_card) @pascal.ascii_header
    record: (ascii_input_record) @pascal.ascii_source))
(activity start: (program_card target: (pascal_program_name) @pascal.jrn_owner)
  . inclusion: (select_card target: (catalog_path (pascal_toolchain_select stage: (toolchain_compile_stage))))
  source_inclusion: (submission_select_card target: (catalog_path) @pascal.jrn_source))
(program_card target: (pascal_program_name) @pascal.invocation
  option: (pascal_program_option (_) @pascal.option))
(pascal_escape character: (pascal_escape_character) @pascal.escape_character)
(pascal_escape !character) @pascal.disable_escape
(pascal_stack words: (integer) @pascal.stack_words)
(pascal_tables policy: (_) @pascal.tables_policy)
(program_card target: (pascal_program_name)
  option: (pascal_program_option (pascal_no_extensions) @pascal.incompatible_extensions)
  option: (pascal_program_option (pascal_escape) @pascal.incompatible_escape))
(program_card target: (pascal_program_name)
  option: (pascal_program_option (pascal_escape) @pascal.incompatible_escape)
  option: (pascal_program_option (pascal_no_extensions) @pascal.incompatible_extensions))
(activity
  start: (compile_card compiler: (compiler_directive) @compiler.source_directive)
  card: (prmfl_card file_code: (file_code role: (sstar_file_code) @compiler.source_code)
    (catalog_path) @compiler.source_path))
(activity
  start: (compile_card compiler: (compiler_directive kind: (gmap_assembler_directive)) @compiler.source_directive)
  card: (prmfl_card file_code: (file_code role: (gstar_file_code) @compiler.source_code)
    (catalog_path) @compiler.source_path))
(compile_card compiler: (compiler_directive) @compiler.policy_owner
  option: (compile_dump policy: (_) @compiler.dump_policy))
(compile_card compiler: (compiler_directive) @compiler.policy_owner
  option: (compile_restart policy: (_) @compiler.restart_policy))

(compile_card option: (cbl85_subprogram) @cbl85.subprogram)
(compile_card option: (cbl85_statistics) @cbl85.statistics)
(compile_card option: (cbl85_clist) @cbl85.clist)
(compile_card option: (cbl85_print_encoding) @cbl85.print_encoding)
(compile_card option: (cbl85_map) @cbl85.map)
(compile_card option: (cbl85_procedure_map) @cbl85.procedure_map)
(compile_card option: (cbl85_cross_reference) @cbl85.cross_reference)
(compile_card option: (cbl85_search directory: (cbl85_search_directory) @cbl85.search_directory))

(compile_card compiler: (_) @ids.directive
  option: (ids_symbol_reference_generation) @ids.symbol_reference_generation)
(compile_card compiler: (_) @ids.directive
  option: (ids_segment_option) @ids.segment_option)

(activity
  start: (compile_card compiler: (compiler_directive) @compiler.ascii_owner)
  input: (ascii_input_block
    header: (ascii_card) @compiler.ascii_header
    record: (ascii_input_record) @compiler.ascii_record))
