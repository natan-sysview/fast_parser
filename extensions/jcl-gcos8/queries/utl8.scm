(activity start: (utility_card) @utility.activity
          input: (utility_read_record source: (file_code) @utility.source))
(activity start: (utility_card) @utility.activity
          input: (utility_write_record target: (file_code) @utility.target))
(activity start: (utility_card) @utility.activity
          input: (utility_split_transfer read: (utility_read_record source: (file_code) @utility.source)))
(activity start: (utility_card) @utility.activity
          input: (utility_split_transfer write: (utility_write_record target: (file_code) @utility.target)))
(activity start: (utility_card) @utility.activity
          input: (utility_read_record write: (utility_write_clause target: (file_code) @utility.target)))
(activity start: (utility_card) @utility.allocation_activity
  card: [
    (file_card file_code: (file_code) @utility.allocation_code)
    (prmfl_card file_code: (_) @utility.allocation_code)
  ] @utility.allocation_card)
(activity start: (utility_card) @utility.activity
          input: (utility_file_definition file_code: (_) @utility.defined_file format: (_) @utility.format))
(utility_file_definition file_code: (_) @utility.defined_file
  option: (utility_control_interval_size value: (_) @utility.ci_size))
(utility_file_definition file_code: (_) @utility.defined_file
  option: (utility_fixed_record_length value: (_) @utility.fixed_record_length))
(utility_file_definition file_code: (_) @utility.defined_file
  option: (utility_variable_record_length value: (_) @utility.variable_record_length))
(utility_file_definition file_code: (_) @utility.defined_file
  format: (utility_indexed_format index: (file_code) @utility.index_file))
(utility_file_definition file_code: (_) @utility.defined_file
  option: (utility_key position: (integer) @utility.key_position length: (integer) @utility.key_length))
(utility_file_definition file_code: (_) @utility.defined_file
  option: (utility_dkey position: (integer) @utility.dkey_position length: (integer) @utility.dkey_length))
(utility_file_definition file_code: (_) @utility.defined_file
  option: (utility_fill_parameter value: (integer) @utility.fill_parameter))
(utility_file_definition file_code: (_) @utility.defined_file
  option: (utility_local_overflow value: (integer) @utility.local_overflow))
(utility_file_definition file_code: (_) @utility.defined_file
  option: (utility_general_overflow value: (integer) @utility.general_overflow))
(utility_file_definition file_code: (_) @utility.defined_file
  continuation: (utility_definition_continuation) @utility.definition_continuation)
(activity start: (utility_card) @utility.transfer_activity
  input: (utility_read_record source: (file_code) @utility.transfer_source
    write: (utility_write_clause target: (file_code) @utility.transfer_target
      terminator: (utility_statement_end) @utility.transfer_end) @utility.transfer_write) @utility.transfer_read)
(utility_read_record source: (file_code) @utility.dump_source
                     dump: (utility_dump_clause format: (_) @utility.dump_format))
(activity start: (utility_card) @utility.activity
          input: (utility_dump_record format: (_) @utility.standalone_dump_format))
(activity start: (utility_card) @utility.activity
          input: (utility_index_load file: (file_code) @utility.index_load_file))
(utility_rewind_record verb: (_) @utility.rewind_verb file: (file_code) @utility.rewind_file)
(activity start: (utility_card) @utility.activity
  input: (utility_procedure header: (utility_procedure_header) @utility.procedure))
(utility_buffer_size size: (integer) @utility.buffer_size)
(utility_move fill: (utility_move_all) @utility.fill_all source: (quoted_value) @utility.fill_value)
(utility_move source: (_) @utility.move_source destination: (utility_record_slice
  position: (integer) @utility.move_position length: (integer) @utility.move_length))
(utility_print file: (file_code) @utility.print_file advance: (_) @utility.print_advance)
(utility_procedure_label name: (_) @utility.label)
(utility_procedure_if branch: (utility_go_clause target: (_) @utility.condition_target))
(utility_comparison left: (utility_record_slice) @utility.condition_left
  operator: (_) @utility.condition_operator right: (_) @utility.condition_right)
(utility_boolean_clause operator: (_) @utility.boolean_operator)
(utility_procedure_read file: (file_code) @utility.procedure_read_file)
(utility_procedure_write file: (file_code) @utility.procedure_write_file)
(utility_procedure_write file: (file_code) @utility.branched_write_file
  branch: (utility_go_clause target: (_) @utility.write_target))
(utility_print file: (file_code) @utility.print_file
  branch: (utility_go_clause target: (_) @utility.print_target))
(activity
  start: (utility_card) @utility.transfer_activity
  input: (utility_split_transfer
    read: (utility_read_record source: (file_code) @utility.transfer_source) @utility.transfer_read
    write: (utility_write_record target: (file_code) @utility.transfer_target
      terminator: (utility_statement_end) @utility.transfer_end) @utility.transfer_write) @utility.split_transfer)
