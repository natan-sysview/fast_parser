(library_card file_code: (file_code) @library.code) @library.card
(use_card routine: (routine_name) @loader.routine)
(lowload_card) @loader.lowload
(lowload_card increment: (integer) @loader.increment)
(use_card region: (common_region name: (routine_name) @loader.region words: (integer) @loader.region_words))
(common_region name: (routine_name) @loader.low_region placement: (low_common_placement) @loader.placement)
(loader_link header: (link_card name: (overlay_name) @loader.link_name)
             card: (loader_dump_card symbol: (routine_name) @loader.debug_symbol))
(compile_card compiler: (compiler_directive) @compiler.card
              option: (copy_expansion) @compiler.copy_policy)
(compile_card compiler: (compiler_directive) @compiler.card
              option: (object_machine) @compiler.object_machine)
(compiler_option (load_language_option) @loader.language)
(load_language_option profile: (_) @loader.language_profile)
(load_language_option profile: (loader_cbl74_profile) @loader.cbl74_profile)
(compiler_option (load_map_option) @loader.map_policy)
(compiler_option (load_execution_option) @loader.execution_policy)
(load_map_option policy: (load_map_enabled) @loader.map_enabled)
(load_map_option policy: (load_map_disabled) @loader.map_disabled)
(load_execution_option policy: (load_run_if_no_errors) @loader.run_if_no_errors)
(load_execution_option policy: (load_run_if_no_fatal_errors) @loader.run_if_no_fatal_errors)
(load_execution_option policy: (load_without_run) @loader.load_without_run)
(loader_symbol_option policy: (loader_list_symbol_references) @loader.list_symbol_references)
(loader_symbol_option policy: (loader_omit_symbol_references) @loader.omit_symbol_references)
(loader_suppress_missing_routine_notice) @loader.suppress_missing_routine_notice
(loader_memory_release) @loader.memory_release
(loader_low_common) @loader.low_common
(loader_skip_setup) @loader.skip_setup
(generate_fcb_option) @loader.generate_fcb
(no_fcb_option) @loader.skip_fcb
(unclassified_loader_option name: (word) @loader.unclassified_name) @loader.unclassified
(unclassified_loader_option arguments: (argument_group) @loader.unclassified_arguments)
(unclassified_loader_option target: (catalog_path) @loader.unclassified_target)
(compiler_option (save_image_option name: (image_name) @loader.saved_image))

(configured_activity
  setup: (execution_setup card: (option_card option: (compiler_option
    [(unclassified_loader_option name: (word) @loader.configured_unclassified)
     (loader_memory_release) @loader.configured_memory_release])) @loader.configured_option_card)
  activity: (activity start: (execute_card) @loader.configured_execute))

(configured_activity
  setup: (execution_setup
    card: (option_card option: (compiler_option
      (save_image_option name: (image_name) @image.output_name))))
  activity: (activity
    start: (execute_card) @image.output_activity
    card: (prmfl_card file_code: (file_code role: (hstar_file_code) @image.output_file_code)
      access: (access_mode permission: (write_permission))
      organization: (random_organization)
      path: (catalog_path) @image.output_file)))

(_
  (configured_activity
    setup: (execution_setup
      card: (option_card option: (compiler_option
        (save_image_option name: (image_name) @image.output_name))) @image.output_option_card)
    activity: (activity
      start: (compile_card) @image.output_compilation))
  .
  (activity
    start: (execute_card) @image.output_activity
    card: (prmfl_card file_code: (file_code role: (hstar_file_code) @image.output_file_code)
      access: (access_mode permission: (write_permission))
      organization: (random_organization)
      path: (catalog_path) @image.output_file)))

(activity
  start: (program_card target: (word) @image.input_name) @image.input_activity
  card: (prmfl_card file_code: (file_code role: (double_star_file_code) @image.input_file_code)
    organization: (random_organization)
    path: (catalog_path) @image.input_file))

(activity
  start: (execute_card) @loader.override_activity
  card: (prmfl_card file_code: (file_code role: (double_star_file_code) @loader.override_code)
    organization: (random_organization)
    path: (catalog_path) @loader.override_path))

(activity
  start: (program_card target: (rlhs_program_name) @image.reload_command
    image: (core_image_selection name: (image_name) @image.reload_name)?) @image.reload_activity
  card: (prmfl_card file_code: (file_code role: (hstar_file_code) @image.reload_file_code)
    organization: (random_organization)
    path: (catalog_path) @image.reload_file))

(loader_fill_option pattern: (loader_octal_word) @loader.fill_pattern)
(loader_error_limit_option limit: (integer) @loader.error_limit)
(loader_overlay_save_option name: (routine_name) @loader.saved_overlay)
(relcom_card increment: (integer) @loader.common_increment)
(loader_link header: (link_card name: (overlay_name) @loader.link_name
                                origin: (overlay_name) @loader.link_origin))
(link_card name: (overlay_name prefix: (overlay_dot_prefix) @loader.link_name_prefix
                              identifier: (overlay_identifier) @loader.link_name_symbol))
(link_card origin: (overlay_name prefix: (overlay_dot_prefix) @loader.link_origin_prefix
                                identifier: (overlay_identifier) @loader.link_origin_symbol))
(loader_link header: (link_card name: (overlay_name) @loader.link_name)
             card: (nload_card excluded: (routine_name) @loader.link_exclusion))
(nload_card excluded: (routine_name) @loader.excluded_symbol)
(nolib_card !file_code) @loader.exclude_all_libraries
(nolib_card file_code: (file_code role: (site_library_file_code) @loader.exclude_site_library))
(nolib_card file_code: (file_code role: (system_library_file_code) @loader.exclude_system_library))
(loader_link header: (link_card name: (overlay_name) @loader.link_name)
             card: (nolib_card !file_code) @loader.link_exclude_all_libraries)
(loader_link header: (link_card name: (overlay_name) @loader.link_name)
             card: (nolib_card file_code: (file_code) @loader.link_excluded_library))
(loader_link header: (link_card name: (overlay_name) @loader.link_name)
             card: (nolib_card file_code: (file_code role: (site_library_file_code) @loader.link_exclude_site_library)))
(loader_link header: (link_card name: (overlay_name) @loader.link_name)
             card: (nolib_card file_code: (file_code role: (system_library_file_code) @loader.link_exclude_system_library)))
(loader_link header: (link_card name: (overlay_name) @loader.link_name)
             deck: (object_deck) @loader.link_deck)
(loader_equate base: (_) @loader.equate_base symbol: (routine_name) @loader.equate_symbol)
(loader_equate base: (_) @loader.relative_base increment: (integer) @loader.equate_increment)
(loader_equate base: (loader_blank_common) @loader.blank_common)
(program_card target: [(word) (rlhs_program_name)] @program.target
              image: (core_image_selection name: (image_name) @program.image))
(activity
  start: (_) @logical_unit.activity
  card: (ffile_card file_code: (file_code) @logical_unit.code
                   association: (logical_unit_association unit: (integer) @logical_unit.number)))
