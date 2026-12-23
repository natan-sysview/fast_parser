(compile_card compiler: (compiler_directive kind: (gmap_assembler_directive)) @gmap.compiler)
(compile_card compiler: (compiler_directive kind: (gmap_assembler_directive)) @gmap.option_owner
  option: (gmap_alter_number_listing) @gmap.alter_number_listing)
(compile_card compiler: (compiler_directive kind: (gmap_assembler_directive)) @gmap.option_owner
  option: (gmap_nsaf_option) @gmap.nsaf)
(compile_card compiler: (compiler_directive kind: (gmap_assembler_directive))
  option: (gmap_macros) @gmap.macros)
(compile_card compiler: (compiler_directive kind: (gmap_assembler_directive))
  option: (input_listing) @gmap.input_listing)
(compile_card compiler: (compiler_directive kind: (gmap_assembler_directive))
  option: (output_listing) @gmap.output_listing)
(compile_card compiler: (compiler_directive kind: (gmap_assembler_directive))
  option: (source_compression state: (compress_source_deck) @gmap.compression_enabled)) @gmap.compression_owner
(compile_card compiler: (compiler_directive kind: (gmap_assembler_directive))
  option: (source_compression state: (no_compress_source_deck) @gmap.compression_disabled)) @gmap.compression_owner
(compile_card compiler: (compiler_directive kind: (gmap_assembler_directive))
  (continuation_marker) @gmap.continuation)
(activity start: (compile_card compiler: (compiler_directive kind: (gmap_assembler_directive))) @gmap.source_owner
  source_inclusion: (submission_select_card target: (catalog_path) @gmap.source_include))
(activity start: (compile_card compiler: (compiler_directive kind: (gmap_assembler_directive)) @gmap.resource_owner)
  loader_control: (lowload_card) @gmap.local_lowload)
(activity start: (compile_card compiler: (compiler_directive kind: (gmap_assembler_directive)) @gmap.resource_owner)
  card: (prmfl_card file_code: (file_code role: (gstar_file_code) @gmap.source_code)
    path: (catalog_path) @gmap.source_path))
(activity start: (compile_card compiler: (compiler_directive kind: (gmap_assembler_directive)) @gmap.resource_owner)
  card: (file_card file_code: (file_code role: (cstar_file_code) @gmap.object_code)
    logical_unit: [
      (logical_unit identifier: (unit_identifier) @gmap.object_unit
        disposition: (save_disposition)? @gmap.object_saved)
      (file_extended_unit identifier: (unit_identifier) @gmap.object_unit
        disposition: (save_disposition)? @gmap.object_saved on_abort: (_)? @gmap.object_on_abort)
    ]?
    allocation: (allocation)? @gmap.object_size) @gmap.object_allocation)
(activity start: (compile_card compiler: (compiler_directive kind: (gmap_assembler_directive)) @gmap.resource_owner)
  card: (prmfl_card file_code: (file_code role: (cstar_file_code) @gmap.object_code)
    access: (access_mode permission: (write_permission))
    path: (catalog_path) @gmap.object_path))

; Declarations only; neither allocation nor actual output is inferred.
(activity start: (compile_card compiler: (compiler_directive kind: (gmap_assembler_directive))) @gmap.compressed_owner
  card: (file_card file_code: (file_code role: (compressed_deck_file_code) @gmap.compressed_code)
    allocation: (allocation)? @gmap.compressed_file_size) @gmap.compressed_file)
(activity start: (compile_card compiler: (compiler_directive kind: (gmap_assembler_directive))) @gmap.compressed_owner
  card: (tape_card operation: (tape_operation) @gmap.compressed_tape_operation
    file_code: (file_code role: (compressed_deck_file_code) @gmap.compressed_code)
    file_name: (tape_file_name)? @gmap.compressed_tape_name
    density: (tape_density)? @gmap.compressed_tape_density) @gmap.compressed_tape)
(activity start: (compile_card compiler: (compiler_directive kind: (gmap_assembler_directive))) @gmap.compressed_owner
  card: (punch_card file_code: (file_code role: (compressed_deck_file_code) @gmap.compressed_code)
    punch: (punch_model)? @gmap.compressed_punch_model) @gmap.compressed_punch)
