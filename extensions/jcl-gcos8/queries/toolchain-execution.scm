(toolchain_execution
  selection: (select_card target: (catalog_path
    (b_toolchain_select stage: (toolchain_execute_stage)) @runtime.b_deck)))
(toolchain_execution
  selection: (select_card target: (catalog_path
    (pascal_toolchain_select stage: (toolchain_execute_stage)) @runtime.pascal_deck)))
(toolchain_execution
  setup: (execution_setup) @runtime.setup
  selection: (select_card target: (catalog_path) @runtime.deck))
(toolchain_execution
  selection: (select_card target: (catalog_path) @runtime.deck)
  card: (prmfl_card file_code: (file_code) @runtime.permanent_code
    path: (catalog_path) @runtime.permanent_path))
(toolchain_execution
  selection: (select_card target: (catalog_path) @runtime.deck)
  card: (file_card file_code: (file_code) @runtime.file_code) @runtime.file)
(toolchain_execution
  selection: (select_card target: (catalog_path) @runtime.deck)
  card: (limits_card) @runtime.limits)
(toolchain_execution
  selection: (select_card target: (catalog_path) @runtime.deck)
  input: (implicit_input_block record: (implicit_input_record) @runtime.implicit_record))
(toolchain_execution
  selection: (select_card target: (catalog_path) @runtime.deck)
  input: (data_block header: (data_card file_code: (file_code) @runtime.data_code)
    record: (data_record) @runtime.data_record))
(toolchain_execution
  selection: (select_card target: (catalog_path) @runtime.deck)
  input: (ascii_input_block record: (ascii_input_record) @runtime.ascii_record))
(toolchain_execution
  selection: (select_card target: (catalog_path) @runtime.deck)
  input: (copy_data_block header: (copy_data_card) @runtime.copy_header))
