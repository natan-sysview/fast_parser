(activity
  start: (lked_card) @native.linkage
  card: (prmfl_card
    file_code: (file_code role: (vstar_file_code) @native.output_code)
    access: (access_mode permission: (write_permission))
    organization: (random_organization)
    path: (catalog_path) @native.output_path)) @native.output_activity

(activity
  start: (lked_card) @native.linkage
  input: [
    (linkage_input_block directive: (linkage_generate output_file: (file_code) @native.generated_code) @native.generator)
    (linkage_ascii_block directive: (linkage_generate output_file: (file_code) @native.generated_code) @native.generator)
    (linkage_data_block directive: (linkage_generate output_file: (file_code) @native.generated_code) @native.generator)
    (linkage_data_block media: (linkage_ascii_block
      directive: (linkage_generate output_file: (file_code) @native.generated_code) @native.generator))
  ]) @native.generator_activity

(linkage_include file_code: (file_code role: (ostar_file_code)) @native.include_object_code)

(activity start: (run_card
  run_unit: (run_unit_specification path: (catalog_path) @native.run_path)) @native.run)

; The anchor compares siblings, not arbitrary activities elsewhere in the deck.
(_
  (activity
    start: (lked_card) @native.preceding_linkage
    input: [
      (linkage_input_block directive: (linkage_generate) @native.preceding_generator)
      (linkage_ascii_block directive: (linkage_generate) @native.preceding_generator)
      (linkage_data_block directive: (linkage_generate) @native.preceding_generator)
      (linkage_data_block media: (linkage_ascii_block directive: (linkage_generate) @native.preceding_generator))
    ]) @native.preceding_linkage_activity
  .
  (activity start: (run_card !run_unit) @native.following_bare_run))

(linkage_generate form: (linkage_generate_short) @native.short_generate)

(activity
  start: (run_card) @native.cz_run
  input: (data_block header: (data_card file_code: (file_code role: (cz_file_code) @native.cz_code)) @native.cz_header
    record: (data_record) @native.cz_record))
