(select_card
  target: (catalog_path (bsort_deck_path) @bsort.deck)
  command: (bsort_command) @bsort.command)
(bsort_deck_path) @bsort.reference
(bsort_batch
  selection: (select_card target: (catalog_path (bsort_deck_path) @bsort.local_deck))
  control: (file_card file_code: (file_code) @bsort.local_file_code) @bsort.local_file)
(bsort_batch
  selection: (select_card target: (catalog_path (bsort_deck_path) @bsort.local_deck))
  control: (limits_card) @bsort.local_limits)
(bsort_command
  input: (bsort_file) @bsort.input)
(bsort_command
  output: (bsort_file) @bsort.output)
(bsort_command
  input: (bsort_file file_code: (bsort_batch_file_code code: (file_code) @bsort.input_code)))
(bsort_command
  output: (bsort_file file_code: (bsort_batch_file_code code: (file_code) @bsort.output_code)))
(bsort_key_file file: (bsort_file) @bsort.key_file)
(bsort_reject_file file: (bsort_file) @bsort.reject_file)
(bsort_command option: (bsort_key_option) @bsort.key_option)
(bsort_key_option key: (bsort_key item: (_) @bsort.key_item))
(bsort_key_position
  name: (bsort_assignment_name) @bsort.key_position_kind
  position: (bsort_position) @bsort.key_position)
(bsort_position_part
  count: (bsort_position_count) @bsort.position_count
  unit: (bsort_position_unit) @bsort.position_unit)
(bsort_key_field ordinal: (integer) @bsort.field)
(bsort_key_direction sign: (bsort_sign)? @bsort.key_sign
  name: (bsort_option_name) @bsort.key_direction)
(bsort_collation kind: (bsort_collation_kind) @bsort.collation)
(bsort_scan_option name: (bsort_assignment_name) @bsort.scan_kind
  text: (bsort_scan_text) @bsort.scan_text)
(bsort_quantity_option name: (bsort_assignment_name) @bsort.quantity_kind
  value: (integer) @bsort.quantity)
[(bsort_direction sign: (bsort_sign) @bsort.sign name: (bsort_option_name) @bsort.switch)
 (bsort_switch sign: (bsort_sign) @bsort.sign name: (bsort_option_name) @bsort.switch)
 (bsort_key_switch sign: (bsort_sign) @bsort.sign name: (bsort_option_name) @bsort.switch)]
(bsort_error_option policy: (bsort_error_policy) @bsort.error_policy)
