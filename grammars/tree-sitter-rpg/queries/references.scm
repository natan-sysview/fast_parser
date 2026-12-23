(fixed_calculation
  factor_1: (factor_1) @io.key
  operation: (fixed_keyed_io
    opcode: (keyed_opcode) @io.opcode
    file: (factor_2) @io.file))

(fixed_file_io
  opcode: (file_io_opcode) @io.opcode
  target: (factor_2) @io.target)

(fixed_record_output
  opcode: (record_output_opcode) @io.opcode
  format: (factor_2) @io.target)

(_ opcode: (_) @io.opcode not_found: (file_not_found_indicator) @io.not_found)
(_ opcode: (_) @io.opcode error: (file_error_indicator) @io.error)
(_ opcode: (_) @io.opcode equal: (file_equal_indicator) @io.equal)
(_ opcode: (_) @io.opcode eof: (file_end_indicator) @io.eof)
(_ opcode: (_) @io.opcode bof: (file_beginning_indicator) @io.bof)

(free_keyed_read opcode: (_) @io.opcode
  (operation_extender flags: (extender_flags) @io.extender)?
  key: (_) @io.key target: (_) @io.file result: (_)? @io.result)
(free_file_position opcode: (_) @io.opcode
  (operation_extender flags: (extender_flags) @io.extender)?
  key: (_) @io.key target: (_) @io.file)
(free_delete opcode: "delete" @io.opcode
  (operation_extender flags: (extender_flags) @io.extender)?
  key: (_)? @io.key target: (_) @io.file)
(_ opcode: _ @io.opcode
  key: (key_data_structure structure: (_) @io.key_structure count: (_)? @io.key_count)
  target: (_) @io.file)
(_ opcode: _ @io.opcode
  key: (free_composite_key part: (_) @io.key_part)
  target: (_) @io.file)
(free_keyed_read opcode: (_) @io.opcode
  key: (current_file_key) @io.current_key target: (_) @io.file)
(free_file_position opcode: (_) @io.opcode
  key: (file_position_boundary kind: _ @io.boundary) target: (_) @io.file)

(fixed_call
  opcode: [(program_call_opcode) (bound_call_opcode)] @call.opcode
  target: (factor_2) @call.target)
(fixed_call opcode: (program_call_opcode) @call.opcode
  target: (factor_2) @call.program)
(fixed_call opcode: (bound_call_opcode) @call.opcode
  target: (factor_2) @call.bound_target)
(fixed_call opcode: (_) @call.opcode
  target: (_) @call.target parameter_list: (_) @call.parameter_list)
(fixed_call opcode: (_) @call.opcode
  target: (_) @call.target error: (call_error_indicator) @call.error)
(fixed_call opcode: (_) @call.opcode
  target: (_) @call.target last_record: (call_last_record_indicator) @call.last_record)
(fixed_procedure_call opcode: (procedure_call_opcode) @call.opcode
  invocation: (invocation target: (identifier) @call.prototype))
(free_call opcode: (free_procedure_call_opcode)? @call.opcode
  invocation: (invocation target: (identifier) @call.prototype))
(invocation target: (identifier) @call.prototype
  arguments: (argument_list omitted: (omitted_call_argument) @call.omitted))
[(free_call invocation: (invocation target: (identifier) @call.invoked
   arguments: (argument_list)? @call.arguments))
 (fixed_procedure_call invocation: (invocation target: (identifier) @call.invoked
   arguments: (argument_list)? @call.arguments))]

(fixed_transaction boundary: (_)? @transaction.boundary
  opcode: (_) @transaction.opcode error: (_)? @transaction.error)
[(fixed_post device: (_)? @feedback.device opcode: (_) @feedback.opcode
   file: (_)? @feedback.file feedback: (_)? @feedback.destination error: (_)? @feedback.error)
 (fixed_next device: (_) @feedback.device opcode: (_) @feedback.opcode
   file: (_) @feedback.file error: (_)? @feedback.error)
 (fixed_force opcode: (_) @feedback.opcode file: (_) @feedback.file)]

(include_directive kind: (include_directive_kind) @copy.kind
  target: (include_member
    library: (_)? @copy.library source_file: (_) @copy.source_file member: (_) @copy.member))
(include_directive kind: (include_directive_kind) @copy.kind
  target: (include_unqualified_name name: (_) @copy.unqualified_name))
(include_directive kind: (include_directive_kind) @copy.kind
  target: (include_path path: (_) @copy.path))
(include_directive kind: (include_directive_kind) @copy.kind
  target: (include_path path: (include_relative_path segment: (_) @copy.segment) @copy.path))
(include_directive target: (_) @copy.target comment: (include_trailing_comment) @copy.comment)

(compiler_if_header sequence: (sequence_area)? @compiler.sequence
  condition: (compiler_defined_condition negation: (compiler_condition_not)? @compiler.negation
    symbol: (_) @compiler.symbol))
(compiler_elseif_header
  condition: (compiler_defined_condition negation: (compiler_condition_not)? @compiler.negation
    symbol: (_) @compiler.elseif_symbol))
(conditional_directive kind: (compiler_symbol_action) @compiler.symbol_action
  symbol: (identifier) @compiler.mutated_symbol)
(compiler_if_group
  branch: (compiler_if_branch
    header: (compiler_if_header condition: (compiler_defined_condition symbol: (_) @compiler.guard))
    body: (compiler_branch_body
      (fixed_key_list name: (factor_1) @compiler.key_list))) end: (compiler_endif) @compiler.end)
(compiler_if_branch
  header: (compiler_if_header condition: (compiler_defined_condition symbol: (_) @compiler.guard))
  body: (compiler_branch_body
    (compiler_directive (include_directive target: (_) @compiler.guarded_include))))
(compiler_elseif_branch
  header: (compiler_elseif_header condition: (compiler_defined_condition symbol: (_) @compiler.guard))
  body: (compiler_branch_body
    (compiler_directive (include_directive target: (_) @compiler.guarded_include))))
(compiler_else_branch body: (compiler_branch_body (compiler_directive (compiler_eof) @compiler.stop)))
(free_control attribute: (control_conditional branch: (control_if_branch
  condition: (compiler_defined_condition symbol: (_) @compiler.control_condition)
  attribute: (control_activation_group) @compiler.control_option)))

(exec_sql begin: (_) @sql.begin statement: (_) @sql.statement end: (sql_end) @sql.end)
(sql_select from: (sql_from source: (sql_source relation: (sql_object_name) @sql.read_table)))
(sql_join kind: (sql_join_kind)? @sql.join_kind source: (sql_source relation: (sql_object_name) @sql.join_table))
(sql_host_variable name: (sql_host_name) @sql.host
  indicator: (sql_indicator name: (sql_host_name) @sql.indicator))
(sql_host_variable name: (sql_host_name) @sql.host)
(sql_into variable: (sql_host_variable name: (sql_host_name) @sql.receiving_host))
(sql_insert target: (sql_object_name) @sql.write_table
  columns: (sql_insert_columns column: (_) @sql.insert_column))
(sql_insert target: (sql_object_name) @sql.write_table !columns)
(sql_update target: (sql_source relation: (sql_object_name) @sql.write_table)
  assignment: (sql_assignment column: (sql_object_name) @sql.column
    value: (sql_scalar_fragment (sql_host_variable name: (sql_host_name) @sql.input_host))))
(sql_update target: (sql_source relation: (sql_object_name) @sql.write_table))
(sql_delete target: (sql_source relation: (sql_object_name) @sql.write_table)
  where: (sql_where cursor: (_) @sql.cursor))
(sql_delete target: (sql_source relation: (sql_object_name) @sql.write_table) !where)
(sql_delete target: (sql_source relation: (sql_object_name) @sql.write_table)
  where: (sql_where predicate: (_)))
(sql_merge target: (sql_source relation: (sql_object_name) @sql.write_table)
  source: (sql_source relation: (sql_object_name) @sql.read_table))
(sql_call procedure: (sql_object_name) @sql.procedure)
(sql_call procedure: (sql_object_name) @sql.call_target
  arguments: (sql_call_arguments argument: (_) @sql.call_argument))
(sql_cursor_declaration cursor: (_) @sql.cursor
  query: (sql_select from: (sql_from source: (sql_source relation: (sql_object_name) @sql.read_table))))
(sql_fetch cursor: (_) @sql.cursor rows: (sql_row_count count: (_) @sql.rows)
  into: (sql_into variable: (sql_host_variable name: (sql_host_name) @sql.receiving_host)))
(sql_fetch orientation: (sql_fetch_orientation kind: _ @sql.orientation position: (_) @sql.position)
  cursor: (_) @sql.cursor)
(sql_prepare name: (_) @sql.prepared_name
  source: (sql_fragment (sql_host_variable name: (sql_host_name) @sql.sql_text_host)))
(sql_execute name: (_) @sql.prepared_name using: (sql_using descriptor: (sql_descriptor name: (_) @sql.descriptor)))
(sql_option name: (identifier) @sql.option value: (_) @sql.option_value)
(sql_include member: (_) @sql.include)
(sql_subquery query: (_) @sql.nested_query)
(sql_exists_predicate query: (_) @sql.exists_query)
(sql_in_predicate set: (_) @sql.in_set)
(sql_cte name: (_) @sql.cte_name)
(sql_source relation: (sql_derived_values values: (_) @sql.derived_values)
  alias: (_)? @sql.derived_alias)
(sql_whenever condition: (_) @sql.whenever_condition
  action: (sql_whenever_action (sql_whenever_do subroutine: (_) @sql.whenever_subroutine)))
(sql_whenever condition: (_) @sql.whenever_condition
  action: (sql_whenever_action (sql_whenever_do procedure: (_) @sql.whenever_procedure)))
(sql_set_operation operator: _ @sql.set_operator right: (_) @sql.set_operand)
(sql_merge target: (sql_source relation: (sql_object_name) @sql.write_table)
  source: (sql_source relation: (sql_subquery)))
(sql_merge_branch match: (_) @sql.merge_match action: (_) @sql.merge_action)
(sql_array_values count: (_) @sql.rows)
(sql_descriptor name: (_) @sql.descriptor_name)
(sql_declare_procedure external_name: (_) @sql.external_procedure)
(sql_associate_locators procedure: (_) @sql.procedure)
(sql_create_view view: (_) @sql.created_object)
(sql_create_table table: (_) @sql.created_object)
(sql_alter_table table: (_) @sql.ddl_target)
(sql_create_alias target: (_) @sql.ddl_target)
(sql_create_index table: (_) @sql.ddl_target)
(sql_create_trigger table: (_) @sql.trigger_table body: (_) @sql.trigger_body)
(sql_ddl action: _ @sql.ddl_action kind: (_) @sql.ddl_kind object: (_) @sql.ddl_object)
[(sql_create_mask table: (_) @sql.policy_table)
 (sql_create_permission table: (_) @sql.policy_table)]
(compiler_if_branch
  header: (compiler_if_header condition: (compiler_defined_condition symbol: (_) @sql.compiler_guard))
  body: (compiler_branch_body (exec_sql statement: (sql_select
    from: (sql_from source: (sql_source relation: (sql_object_name) @sql.read_table))))))

(fixed_file_spec name: (file_name) @file.name device: (device) @file.device)

(fixed_subroutine
  header: (fixed_subroutine_header name: (factor_1) @subroutine.name)
  body: (fixed_subroutine_body
    (fixed_call_statement operation: (fixed_call target: (factor_2) @subroutine.call))))

(fixed_loop
  header: (fixed_loop_header expression: (_) @loop.condition)
  body: (fixed_body
    (fixed_calculation operation: (fixed_keyed_io file: (factor_2) @loop.file))))

[
  (fixed_select selector: (_) @select.selector case: (fixed_when_is value: (_) @select.equal))
  (free_select selector: (_) @select.selector case: (free_when_is value: (_) @select.equal))
]
[
  (fixed_select selector: (_) @select.selector case: (fixed_when_in collection: (_) @select.collection))
  (free_select selector: (_) @select.selector case: (free_when_in collection: (_) @select.collection))
]
(membership_range lower: (_) @select.lower upper: (_) @select.upper)
(membership_list item: (_) @select.item)
(membership_subarray array: (_) @select.array start: (_) @select.start count: (_)? @select.count)
(free_select case: (free_when condition: (_) @select.condition))

(membership_expression element: (_) @membership.element operator: "in" @membership.operator
  collection: (_) @membership.collection)
(membership_expression element: (_) @membership.element
  collection: (membership_range lower: (_) @membership.lower upper: (_) @membership.upper))
(unary_expression operator: "not" @membership.negation
  operand: (grouped_expression expression: (membership_expression
    element: (_) @membership.element collection: (_) @membership.collection)))
(free_for_each element: (_) @iteration.element collection: (_) @iteration.collection)
(free_for_each (operation_extender flags: (extender_flags) @iteration.flags)
  element: (indexed_assignment_target array: (identifier) @iteration.destination_array index: (_) @iteration.index)
  collection: (membership_list item: (_) @iteration.item))
(fixed_for_each header: (fixed_for_each_header opcode: (for_each_opcode) @iteration.opcode
  (operation_extender flags: (extender_flags) @iteration.flags)
  element: (_) @iteration.element collection: (membership_subarray
    array: (_) @iteration.array start: (_) @iteration.start count: (_)? @iteration.count))
  body: (fixed_body (fixed_calculation
    operation: (fixed_assignment target: (_) @iteration.body_target)))
  end: (fixed_for_each_end opcode: (endfor_opcode) @iteration.end))
(free_for_each element: (_) @iteration.element collection: (split_collection arguments: (split_arguments
  source: (_) @iteration.source separators: (_)? @iteration.separators
  all_separators: (split_all_separators)? @iteration.all_separators
  mode: (builtin_character_mode)? @iteration.mode)))
(free_assignment target: (_) @array_value.destination
  value: (membership_list item: (_) @array_value.item))
(free_assignment target: (_) @array_value.destination value: (split_collection
  arguments: (split_arguments source: (_) @array_value.source mode: (builtin_character_mode)? @array_value.mode)))
(free_assignment target: (_) @array_value.destination value: (membership_subarray
  array: (_) @array_value.array start: (_) @array_value.start count: (_)? @array_value.count))

(fixed_call_statement
  operation: (fixed_call target: (factor_2) @call.target)
  argument: (fixed_parameter_line from_parameter: (factor_1)? @call.copy_back
    to_parameter: (factor_2)? @call.copy_in parameter: (result_field) @call.argument))
(fixed_call_statement
  operation: (fixed_call opcode: (bound_call_opcode) target: (factor_2) @call.target)
  argument: (fixed_parameter_line omitted: (fixed_omitted_argument) @call.omitted))
(fixed_parameter_list
  name: (factor_1 value: (entry_parameter_marker) @entry.marker)
  parameter: (fixed_parameter_line from_parameter: (factor_1)? @entry.copy_in_to
    to_parameter: (factor_2)? @entry.copy_out_from parameter: (result_field) @entry.parameter))
(fixed_parameter_list
  name: (factor_1 value: (fixed_operand_name) @plist.name)
  parameter: (fixed_parameter_line parameter: (result_field) @plist.parameter))
(fixed_parameter_list
  name: (factor_1 value: (fixed_operand_name) @plist.name)
  parameter: (fixed_parameter_line omitted: (fixed_omitted_argument) @plist.omitted))

(fixed_key_list
  name: (factor_1) @key.list
  part: (fixed_key_field key: (result_field) @key.part))
(fixed_calculation
  factor_1: (factor_1 value: (fixed_qualified_operand
    object: (fixed_operand_name) @operand.left_object member: (fixed_operand_name) @operand.left_member))
  operation: (fixed_numeric
    operand: (factor_2 value: (fixed_indexed_operand
      array: (fixed_operand_name) @operand.array index: (_) @operand.index))
    destination: (result_field value: (fixed_qualified_operand
      object: (fixed_operand_name) @operand.destination_object member: (_) @operand.destination_member))))
(fixed_call target: (factor_2 value: (fixed_library_reference
  library: (_) @operand.library object: (fixed_operand_name) @operand.object)))
(fixed_move source: (factor_2 value: (fixed_figurative_fill pattern: (fixed_operand_string) @operand.fill))
  destination: (result_field value: (fixed_operand_name) @operand.destination))
(fixed_move destination: (result_field value: (fixed_indicator_reference
  array: (fixed_indicator_array) @operand.indicator_array index: (_) @operand.indicator_index)))
(fixed_string_scan
  comparator: (factor_1_left value: (fixed_operand_string) @operand.comparator)
  comparator_length: (factor_1_right value: (fixed_operand_number) @operand.comparator_length)
  base: (factor_2_left value: (fixed_indexed_operand
    array: (fixed_operand_name) @operand.array index: (_) @operand.index))
  start: (factor_2_right value: (fixed_operand_number) @operand.scan_start))

(fixed_initialization
  preserve_keys: (fixed_preserve_keys) @clear.preserve_keys
  operation: (fixed_clear target: (result_field) @clear.target))

(fixed_occurrence_set
  occurrence: (factor_1) @occur.value
  structure: (factor_2) @occur.structure)

(fixed_like_definition
  source: (factor_2) @define.source
  name: (result_field) @define.name)

(fixed_input_field
  from: (input_from_position) @input.from
  to: (input_to_position) @input.to
  name: (input_field_name) @input.field)

(fixed_input_field
  external_name: (input_external_field) @input.external
  name: (input_field_name) @input.field)

(fixed_output_record
  target: (output_record_name) @output.record
  action: (output_record_action)? @output.action
  exception: (output_exception_name) @output.exception)

(fixed_output_field
  name: (output_field_name) @output.field
  end_position: (output_end_position) @output.end_position)

(fixed_exception_output name: (factor_2) @output.exception_trigger)
(fixed_clock destination: (result_field) @clock.destination)
(fixed_data_area_write area: (factor_2) @area.write error: (low_indicator) @area.error)
(fixed_date_difference_operands
  subtrahend: (factor_2_left) @duration.subtrahend
  destination: (result_left) @duration.destination
  unit: (result_duration_unit) @duration.unit)
(fixed_lookup key: (factor_1) @lookup.key collection: (factor_2) @lookup.collection equal: (equal_indicator) @lookup.equal)

(free_keyed_read
  key: (free_composite_key part: (_) @modern.key_part)
  target: (_) @modern.file
  result: (_) @modern.read_buffer)
(free_update target: (_) @modern.file fields: (free_update_fields field: (_) @modern.updated_field))
(free_delete key: (free_composite_key part: (_) @modern.delete_key) target: (_) @modern.delete_target)

(free_data_into
  handler: (document_handler procedure: (_) @document.handler context: (_) @document.context)
  document: (data_clause value: (_) @document.value)
  parser: (parser_clause implementation: (_) @document.parser))
(free_data_gen
  phase: (data_generation_phase) @generation.phase
  document: (data_transfer_clause options: (_) @generation.options)
  generator: (generator_clause implementation: (_) @generation.generator))
(free_correlation target: (_) @correlation.target source: (_) @correlation.source)
(free_sort keyed_array: (sort_keyed_array array: (_) @sort.array key: (_) @sort.key))
(free_procedure name: (identifier) @cleanup.procedure
  on_exit: (free_on_exit status: (_) @cleanup.status
    body: (free_body (free_deallocation pointer: (_) @cleanup.pointer))))
(free_assignment target: (_) @assignment.target
  value: (binary_expression left: (_) @assignment.left right: (_) @assignment.right))
(free_assignment
  target: (indexed_assignment_target array: (identifier) @assignment.array index: (_) @assignment.index)
  value: (invocation target: (identifier) @assignment.value_call))
(fixed_assignment opcode: (assignment_opcode) @assignment.opcode
  target: (qualified_reference
    object: (indexed_assignment_target array: (identifier) @assignment.array index: (_) @assignment.index)
    member: (_) @assignment.member)
  value: (invocation target: (identifier) @assignment.value_call))
(fixed_assignment opcode: (assignment_opcode) @assignment.opcode
  target: (substring_target storage: (_) @assignment.storage
    start: (_) @assignment.start length: (_) @assignment.length))
(free_assignment target: (array_elements_target array: (_) @assignment.array mode: (array_resize_mode) @assignment.resize))
(free_assignment target: (null_indicator_target storage: (_) @assignment.null_storage))
(free_assignment target: (c_string_target pointer: (_) @assignment.pointer max_length: (_) @assignment.max_length))
(free_assignment target: (indicator_target name: (indicator_target_name) @assignment.indicator))
(free_assignment target: (identifier) @assignment.result
  value: (invocation target: (builtin_name) @assignment.read_builtin))
(free_assignment target: (qualified_reference member: (indexed_assignment_target
  array: (identifier) @assignment.all_target index: (all_array_elements)))
  value: (whole_array_reference array: (_) @assignment.all_source index: (all_array_elements)))
(free_call invocation: (invocation target: (identifier) @assignment.statement_call))

(invocation target: (builtin_name) @builtin.trim
  arguments: (trim_arguments source: (_) @builtin.source
    characters: (_)? @builtin.characters mode: (builtin_character_mode)? @builtin.mode))
(invocation target: (builtin_name) @builtin.substring
  arguments: (substring_arguments source: (_) @builtin.source start: (_) @builtin.start
    length: (_)? @builtin.length mode: (builtin_character_mode)? @builtin.mode))
(invocation target: (builtin_name) @builtin.scan
  arguments: (scan_arguments search: (_) @builtin.search source: (_) @builtin.source
    start: (_)? @builtin.start length: (_)? @builtin.length
    mode: (builtin_character_mode)? @builtin.mode))
(invocation target: (builtin_name) @builtin.edit
  arguments: (edit_code_arguments number: (_) @builtin.number edit_code: (_) @builtin.code
    fill: (edit_asterisk_fill)? @builtin.fill currency_mode: (edit_default_currency)? @builtin.currency_mode
    currency_symbol: (_)? @builtin.currency_symbol))
(invocation target: (builtin_name) @builtin.edit
  arguments: (edit_word_arguments number: (_) @builtin.number edit_word: (_) @builtin.word))
(invocation target: (parameter_count_builtin) @interface.count) @interface.count_expression
(invocation target: (builtin_name) @interface.query
  arguments: (parameter_query_arguments parameter: (identifier) @interface.parameter))
(invocation target: (procedure_identity_builtin) @interface.procedure
  arguments: (procedure_query_arguments scope: (procedure_query_scope) @interface.scope)?)
(invocation target: (builtin_name) @address.builtin
  arguments: (address_arguments storage: (_) @address.storage mode: (address_data_mode)? @address.mode))
(constant_builtin function: (builtin_name) @address.constant
  arguments: (address_arguments storage: (_) @address.storage mode: (address_data_mode)? @address.mode))
(invocation target: (builtin_name) @address.builtin
  arguments: (procedure_address_arguments reference: (_)? @address.reference entry_point: (string_literal)? @address.entry_point))
(constant_builtin function: (builtin_name) @address.constant
  arguments: (procedure_address_arguments reference: (_)? @address.reference entry_point: (string_literal)? @address.entry_point))
(invocation target: (builtin_name) @null_indicator.builtin
  arguments: (null_indicator_arguments storage: (_) @null_indicator.read_storage))
(null_indicator_target storage: (_) @null_indicator.write_storage)
(fixed_assignment target: (_) @builtin.result
  value: (invocation target: (builtin_name) @builtin.trim arguments: (trim_arguments
    source: (invocation target: (builtin_name) @builtin.edit arguments: (edit_code_arguments
      number: (_) @builtin.number edit_code: (_) @builtin.code)))))

(free_variable_declaration
  name: (identifier) @variable.name
  type: (free_data_type kind: (data_type_name) @variable.type
    digits: (_) @variable.digits decimals: (_) @variable.decimals)
  attribute: (definition_initialization value: (_) @variable.initial_value))
(free_variable_declaration
  name: (identifier) @variable.name
  type: (definition_like source: (_) @variable.like length_adjustment: (_) @variable.adjustment))
(free_variable_declaration name: (identifier) @conditional.name
  type: (definition_type_conditional
    branch: (declaration_if_branch condition: (compiler_defined_condition symbol: (_) @conditional.symbol)
      type: (free_data_type kind: (data_type_name) @conditional.type length: (_) @conditional.length)
      attribute: (definition_initialization value: (_) @conditional.initial))
    branch: (declaration_else_branch type: (definition_like source: (_) @conditional.fallback_like))))
(free_constant_declaration name: (identifier) @conditional.name
  value: (constant_value_conditional
    branch: (declaration_if_branch condition: (compiler_defined_condition symbol: (_) @conditional.symbol)
      value: (constant_clause value: (_) @conditional.constant))
    branch: (declaration_else_branch value: (_) @conditional.fallback_value)))
(free_variable_declaration name: (identifier) @conditional.name
  type: (free_data_type kind: (data_type_name) @conditional.type
    digits: (type_number_conditional
      branch: (declaration_if_branch condition: (compiler_defined_condition symbol: (_) @conditional.symbol)
        value: (_) @conditional.digits)
      branch: (declaration_else_branch value: (_) @conditional.fallback_digits))))
(free_variable_declaration name: (identifier) @conditional.name
  type: (free_data_type
    decimals: (type_number_conditional
      branch: (declaration_if_branch condition: (compiler_defined_condition symbol: (_) @conditional.symbol)
        value: (_) @conditional.decimals)
      branch: (declaration_else_branch value: (_) @conditional.fallback_decimals))))
(free_variable_declaration name: (identifier) @conditional.name
  type: (free_data_type prefix_size: (type_prefix_conditional
    branch: (declaration_if_branch condition: (compiler_defined_condition symbol: (_) @conditional.symbol)
      value: (varying_prefix_size) @conditional.prefix)
    branch: (declaration_else_branch value: (varying_prefix_size) @conditional.fallback_prefix))))
(free_prototype name: (identifier) @conditional.name
  return_type: (return_type_conditional
    branch: (declaration_if_branch condition: (compiler_defined_condition symbol: (_) @conditional.symbol)
      return_type: (free_data_type kind: (data_type_name) @conditional.return_type)
      binding: (prototype_procedure_binding procedure: (_) @conditional.procedure))
    branch: (declaration_else_branch
      return_type: (free_data_type kind: (data_type_name) @conditional.fallback_return_type)
      binding: (prototype_procedure_binding procedure: (_) @conditional.fallback_procedure))))
(free_parameter name: (identifier) @conditional.parameter
  type: (parameter_type_conditional
    branch: (declaration_if_branch condition: (compiler_defined_condition symbol: (_) @conditional.symbol)
      type: (free_data_type kind: (data_type_name) @conditional.type)
      passing_mode: (parameter_passing_mode) @conditional.passing
      options: (parameter_options option: (parameter_option) @conditional.option))
    branch: (declaration_else_branch type: (definition_like_structure structure: (_) @conditional.fallback_template))))
(free_subfield name: (identifier) @conditional.member
  attribute: (subfield_option_conditional
    branch: (declaration_if_branch condition: (compiler_defined_condition symbol: (_) @conditional.symbol)
      attribute: (subfield_position start: (_) @conditional.position))
    branch: (declaration_else_branch attribute: (subfield_position start: (_) @conditional.fallback_position))))
(free_data_structure name: (identifier) @conditional.name
  template: (structure_template_conditional
    branch: (declaration_if_branch condition: (compiler_defined_condition symbol: (_) @conditional.symbol)
      template: (definition_like_record record: (_) @conditional.record extraction: (record_extraction) @conditional.extraction)
      attribute: (definition_dimension elements: (_) @conditional.elements))
    branch: (declaration_else_branch
      template: (definition_like_structure structure: (_) @conditional.fallback_template)
      attribute: (definition_dimension elements: (_) @conditional.fallback_elements))))
(free_prototype name: (identifier) @conditional.name
  attribute: (signature_option_conditional
    branch: (declaration_if_branch condition: (compiler_defined_condition symbol: (_) @conditional.symbol)
      binding: (prototype_procedure_binding procedure: (_) @conditional.procedure))
    branch: (declaration_else_branch binding: (prototype_program_binding program: (_) @conditional.fallback_program))))
(free_file_declaration name: (identifier) @conditional.name
  attribute: (file_conditional
    branch: (file_if_branch condition: (compiler_defined_condition symbol: (_) @conditional.symbol)
      (free_file_device kind: (file_device_name) @conditional.device))
    branch: (file_else_branch
      (free_file_device kind: (file_device_name) @conditional.fallback_device record_length: (_) @conditional.record_length)
      attribute: (file_usage mode: (file_usage_mode) @conditional.usage))))
(free_constant_declaration
  name: (identifier) @constant.name value: (constant_clause value: (_) @constant.value))
(free_file_declaration
  name: (identifier) @declared_file.name
  device: (free_file_device kind: (file_device_name) @declared_file.device)
  attribute: (file_format_rename external: (identifier) @declared_file.external_format
    local: (identifier) @declared_file.local_format))
(free_file_declaration
  name: (identifier) @declared_file.name
  attribute: (file_conditional branch: (file_if_branch condition: (_) @declared_file.condition
    attribute: (file_external_binding file: (_) @declared_file.conditional_external))))
(free_file_declaration
  name: (identifier) @declared_file.name attribute: (file_open_access
    target: (_) @declared_file.handler communication_area: (_) @declared_file.communication_area))
(free_variable_declaration
  name: (identifier) @variable.name attribute: (definition_compile_time_dimension
    count_from: (compile_time_dimension_source) @variable.dimension_source))
(free_prototype
  name: (identifier) @signature.name
  return_type: (free_data_type kind: (data_type_name) @signature.return_type)
  binding: (prototype_procedure_binding convention: (native_call_convention) @signature.convention
    procedure: (_) @signature.external_name))
(free_prototype
  name: (identifier) @signature.name
  parameter: (free_parameter name: (identifier) @parameter.name
    type: (free_data_type kind: (data_type_name) @parameter.type)
    passing_mode: (parameter_passing_mode) @parameter.passing_mode
    options: (parameter_options option: (parameter_option) @parameter.option)))
(free_interface
  name: (anonymous_definition_name) @signature.name
  return_type: (definition_like_structure structure: (_) @signature.return_like))

(fixed_data_structure
  header: (fixed_structure_header name: (definition_name) @layout.name)
  member: (fixed_structure_member name: (definition_name) @layout.member
    from: (from_position) @layout.start length_or_end: (to_position_or_length) @layout.end))
(fixed_data_structure
  header: (fixed_structure_header structure: (data_structure_type) @layout.fixed_kind)
  member: (fixed_structure_member name: (definition_name) @layout.member
    predefined: (fixed_predefined_subfield) @layout.feedback))
(free_data_structure
  name: (identifier) @layout.name
  external: (structure_external_name file: (_) @layout.external_file format: (_) @layout.external_format
    extraction: (record_extraction) @layout.extraction)
  member: (free_subfield name: (identifier) @layout.member
    type: (external_subfield external_name: (_) @layout.external_field)))
(free_data_structure
  name: (identifier) @layout.name
  member: (free_nested_structure name: (identifier) @layout.nested
    member: (free_subfield name: (identifier) @layout.member
      type: (free_data_type kind: (data_type_name) @layout.datatype)
      attribute: (subfield_position start: (_) @layout.start))))
(free_subfield name: (identifier) @layout.member
  attribute: (subfield_overlay base: (identifier) @layout.overlay
    offset: (_) @layout.offset))

(fixed_control_spec attribute: (control_date_edit format: (control_date_edit_format) @control.date_format))
(fixed_file_spec name: (file_name) @file.name
  attribute: (file_format_rename external: (identifier) @file.external_format local: (identifier) @file.local_format))
(fixed_file_spec name: (file_name) @file.name attribute: (file_prefix prefix: (_) @file.prefix))
(fixed_file_spec name: (file_name) @file.name
  attribute: (file_subfile format: (identifier) @file.subfile rrn: (_) @file.relative_record))
(fixed_structure_member name: (definition_name) @definition.member
  attribute: (definition_initialization value: (_) @definition.initial_value))
(fixed_structure_member name: (definition_name) @definition.member
  continuation: (fixed_definition_keyword_line attribute: (definition_dimension elements: (_) @definition.elements)))
(fixed_structure_header name: (definition_name) @definition.layout
  attribute: (structure_external_name file: (_) @definition.external_file))
(free_data_structure name: (identifier) @structure.name
  attribute: (structure_conditional branch: (structure_if_branch
    sequence: (sequence_area)? @structure.sequence
    condition: (compiler_defined_condition negation: (compiler_condition_not)? @structure.negation
      symbol: (_) @structure.condition_symbol)
    attribute: (structure_length length: (_) @structure.conditional_length))))
(free_data_structure name: (identifier) @structure.name
  attribute: (structure_conditional branch: (structure_else_branch
    attribute: (structure_length length: (_) @structure.fallback_length))))
(free_data_structure name: (identifier) @structure.name
  member: (free_nested_structure name: (identifier) @structure.nested
    attribute: (nested_structure_conditional branch: (nested_structure_if_branch
      condition: (compiler_defined_condition symbol: (compile_target_release) @structure.target_release)
      attribute: (definition_dimension elements: (_) @structure.conditional_elements)))))
(free_data_structure name: (identifier) @structure.name
  external: (structure_origin_conditional branch: (structure_origin_if_branch
    condition: (compiler_defined_condition symbol: (_) @structure.condition_symbol)
    external: (structure_external_name file: (_) @structure.external_file
      format: (_) @structure.external_format extraction: (record_extraction) @structure.extraction))))
(free_data_structure name: (identifier) @structure.name
  external: (structure_origin_conditional branch: (structure_origin_else_branch
    external: (structure_external_name file: (_) @structure.fallback_file))))
(free_data_structure name: (identifier) @structure.name
  external: (structure_external)
  attribute: (structure_external_conditional branch: (structure_external_if_branch
    condition: (compiler_defined_condition symbol: (_) @structure.condition_symbol)
    external: (structure_external_name file: (_) @structure.external_file))))
(fixed_structure_header name: (definition_name) @definition.layout
  attribute: (fixed_definition_data_area object: (_) @definition.data_area))
(free_overloaded_prototype name: (identifier) @overload.name
  overloads: (prototype_overloads candidate: (identifier) @overload.candidate))
(free_overloaded_prototype name: (identifier) @overload.name
  return_attribute: (definition_dimension elements: (_) @overload.return_elements))
(free_overloaded_prototype name: (identifier) @overload.name
  return_attribute: (definition_ccsid value: (_) @overload.return_ccsid))
(fixed_overloaded_prototype name: (definition_name) @overload.name
  overloads: (prototype_overloads candidate: (identifier) @overload.candidate))
(fixed_overloaded_prototype name: (definition_name) @overload.name
  return_attributes: (fixed_overload_return_attributes
    attribute: (fixed_definition_varying prefix_size: (varying_prefix_size) @overload.varying_prefix)))
(fixed_overloaded_prototype name: (definition_name) @overload.name
  return_attributes: (fixed_overload_return_attributes
    attribute: (definition_dimension elements: (_) @overload.return_elements)))
(fixed_overloaded_prototype name: (definition_name) @overload.name
  return_attributes: (fixed_overload_return_attributes
    attribute: (definition_ccsid value: (_) @overload.return_ccsid)))
(fixed_named_declaration
  name_parts: (continued_definition_name part: (fixed_definition_name_line name: (name_fragment) @overload.name_part))
  definition: (fixed_overloaded_prototype
    overloads: (prototype_overloads candidate: (identifier) @overload.candidate)))
(overload_listing_directive mode: (overload_listing_mode) @overload.listing_mode)

(fixed_prototype
  header: (fixed_prototype_header name: (definition_name) @prototype.name
    return_type: (fixed_signature_type code: (data_type_code) @prototype.return_code)
    binding: (prototype_procedure_binding convention: (native_call_convention) @prototype.convention
      procedure: (_) @prototype.external))
  parameter: (fixed_signature_parameter name: (definition_name) @prototype.parameter
    type: (fixed_signature_type length: (_) @prototype.parameter_length)
    passing_mode: (parameter_passing_mode) @prototype.passing))
(fixed_procedure
  header: (fixed_procedure_header name: (procedure_name) @procedure.name
    continuation: (fixed_procedure_keyword_line attribute: (prototype_requirement
      required: (prototype_not_required) @procedure.requirement)))
  end: (fixed_procedure_end name: (procedure_name) @procedure.end))
(fixed_procedure
  header: (fixed_procedure_header name: (procedure_name) @procedure.name)
  body: (fixed_procedure_body declaration: (fixed_interface parameter: (fixed_signature_parameter
    name: (definition_name) @interface.parameter
    options: (parameter_options option: (parameter_option) @interface.option)))))
(fixed_procedure
  header: (fixed_procedure_header name: (procedure_name) @procedure.name)
  body: (fixed_procedure_body declaration: (fixed_definition_spec name: (definition_name) @procedure.local)))
(fixed_procedure
  header: (fixed_procedure_header name: (procedure_name) @procedure.name)
  body: (fixed_procedure_body (fixed_if body: (fixed_body
    (fixed_calculation operation: (fixed_return value: (_) @procedure.return_value))))))
(fixed_procedure
  header: (fixed_procedure_header name: (procedure_name) @procedure.name)
  on_exit: (fixed_on_exit status: (_) @procedure.exit_status body: (free_body
    (fixed_calculation operation: (fixed_procedure_call invocation: (invocation
      target: (_) @procedure.cleanup_call))))))
(free_procedure
  name: (identifier) @procedure.name
  attribute: (procedure_conditional branch: (procedure_if_branch condition: (_) @procedure.export_condition
    attribute: (procedure_export) @procedure.conditional_export)))
(fixed_return !value opcode: (return_opcode) @return.bare)

(fixed_named_declaration
  name_parts: (continued_definition_name part: (fixed_definition_name_line name: (_) @continued.prefix))
  definition: (fixed_data_structure header: (fixed_structure_header name: (_) @continued.last)))
(fixed_data_structure header: (fixed_structure_header name: (_) @continued.last)
  member: (fixed_named_structure_member
    name_parts: (continued_definition_name part: (fixed_definition_name_line name: (_) @continued.member_prefix))
    definition: (fixed_structure_member attribute: (fixed_definition_like source: (_) @continued.member_like))))
(fixed_named_declaration
  name_parts: (continued_definition_name part: (fixed_definition_name_line name: (_) @continued.prototype_prefix))
  definition: (fixed_prototype header: (fixed_prototype_header name: (_) @continued.prototype_last)
    parameter: (fixed_named_signature_parameter
      name_parts: (continued_definition_name part: (fixed_definition_name_line name: (_) @continued.parameter_prefix))
      definition: (fixed_signature_parameter name: (_) @continued.parameter_last))))
(free_variable_declaration
  name: (free_continued_name part: (_) @continued.free_part)
  type: (free_data_type kind: (data_type_name) @continued.type))

(free_enumeration
  name: (_) @enum.name
  type: (enumeration_type kind: (data_type_name) @enum.type)
  qualification: (enumeration_qualification) @enum.qualification
  end: (enumeration_end end_name: (_) @enum.end_name))
(free_enumeration name: (_) @enum.name ccsid: (enumeration_ccsid value: (_) @enum.ccsid))
(free_enumeration name: (_) @enum.name
  member: (free_enumeration_constant name: (_) @enum.member value: (_) @enum.member_value))
(free_enumeration name: (_) @enum.name
  member: (free_enumeration_constant name: (_) @enum.member
    value: (constant_clause value: (_) @enum.literal) default: (enumeration_default) @enum.default))
(free_enumeration name: (_) @enum.name
  member: (fixed_enumeration_constant name: (_) @enum.member
    kind: (fixed_enumeration_constant_kind) @enum.fixed_kind value: (_) @enum.member_value))
(free_enumeration name: (_) @enum.name
  member: (fixed_named_enumeration_constant
    name_parts: (continued_definition_name part: (fixed_definition_name_line name: (_) @enum.member_part))
    definition: (fixed_enumeration_constant value: (constant_clause value: (_) @enum.literal)
      default: (enumeration_default) @enum.default)))
(free_enumeration name: (_) @enum.name
  (compiler_if_group branch: (compiler_if_branch
    header: (compiler_if_header condition: (compiler_defined_condition symbol: (_) @enum.guard))
    body: (compiler_branch_body (compiler_directive (include_directive
      target: (include_member member: (_) @enum.copy_member)))))))
(free_variable_declaration name: (_) @enum_sized.variable
  type: (free_data_type length: (qualified_reference object: (_) @enum_sized.object
    member: (_) @enum_sized.constant)))
(fixed_definition_spec name: (_) @constant.name
  attribute: (constant_clause value: (_) @constant.value) attribute: (enumeration_default) @constant.default)

(free_variable_declaration name: (_) @array_declaration.name
  attribute: (definition_initialization_dimension count_from: (_) @array_declaration.count_from)
  attribute: (definition_initialization value: (_) @array_declaration.initializer))
(free_variable_declaration name: (_) @array_declaration.name
  attribute: (definition_dimension allocation: (_) @array_declaration.allocation capacity: (_) @array_declaration.capacity)
  attribute: (definition_list_initialization mode: (_) @array_declaration.list
    item: (_) @array_declaration.item))
(free_data_structure name: (_) @array_declaration.structure
  member: (free_subfield name: (_) @array_declaration.name
    attribute: (definition_initialization_dimension count_from: (_) @array_declaration.count_from)
    attribute: (definition_list_initialization item: (_) @array_declaration.item)))
(fixed_definition_spec name: (_) @array_declaration.name
  attribute: (definition_initialization_dimension count_from: (_) @array_declaration.count_from)
  continuation: (fixed_definition_keyword_line attribute: (definition_list_initialization
    mode: (_) @array_declaration.list item: (_) @array_declaration.item)))
[(free_variable_declaration name: (_) @array_declaration.name
   attribute: (definition_initialization_dimension allocation: (_) @array_declaration.allocation
     capacity_from: (_) @array_declaration.capacity_from))
 (free_subfield name: (_) @array_declaration.name
   attribute: (definition_initialization_dimension allocation: (_) @array_declaration.allocation
     capacity_from: (_) @array_declaration.capacity_from))
 (fixed_definition_spec name: (_) @array_declaration.name
   attribute: (definition_initialization_dimension allocation: (_) @array_declaration.allocation
     capacity_from: (_) @array_declaration.capacity_from))]

(free_variable_declaration name: (_) @external_like.owner
  type: (definition_like_external mode: (_) @external_like.mode
    field: (_) @external_like.field file: (_) @external_like.file))
(free_variable_declaration name: (_) @external_like.owner
  type: (definition_like_external format_or_length_adjustment: (_) @external_like.unresolved))
(free_variable_declaration name: (_) @external_like.owner
  type: (definition_like_external format: (_) @external_like.format length_adjustment: (_) @external_like.adjustment))
(free_variable_declaration name: (_) @external_like.owner
  type: (definition_like_external)
  attribute: (definition_initialization value: (external_default_value) @external_like.default))
(fixed_definition_spec name: (_) @external_like.owner
  attribute: (definition_like_external field: (_) @external_like.field file: (_) @external_like.file
    format: (_) @external_like.format length_adjustment: (_) @external_like.adjustment)
  continuation: (fixed_definition_keyword_line attribute: (definition_initialization
    value: (external_default_value) @external_like.default)))
(free_prototype name: (_) @external_like.procedure
  return_type: (definition_like_external field: (_) @external_like.return_field file: (_) @external_like.file)
  parameter: (free_parameter name: (_) @external_like.parameter
    type: (definition_like_external field: (_) @external_like.parameter_field length_adjustment: (_) @external_like.adjustment)))

(control_assertion mode: (_) @assertion.mode handler: (_)? @assertion.handler)
(fixed_assertion opcode: (_) @assertion.opcode
  (operation_extender flags: (_) @assertion.extender) condition: (_) @assertion.condition
  message: (assertion_message_text text: (_) @assertion.text))
(free_assertion opcode: (_) @assertion.opcode condition: (_) @assertion.condition
  message: (catalog_message id: (_) @assertion.message_id file: (_) @assertion.message_file
    replacement: (_)? @assertion.replacement))
(free_assertion opcode: (_) @assertion.opcode condition: (_) @assertion.condition !message)
(fixed_send_message opcode: (_) @send.opcode
  (operation_extender flags: (_) @send.extender) severity: (_) @send.severity
  message: (catalog_message id: (_) @send.message_id file: (_) @send.message_file)
  target: (message_target scope: (_) @send.scope))
(free_send_message opcode: (_) @send.opcode
  severity: (_)? @send.severity message: (_) @send.message
  target: (_)? @send.target)
(free_send_message severity: (_) @send.severity
  target: (message_target scope: (_) @send.scope offset: (_)? @send.offset))
(free_send_message severity: (_) @send.severity
  target: (message_target program_or_procedure: (_) @send.program_or_procedure
    offset: (_)? @send.offset))

(fixed_monitor
  control: (_)? @monitor.level condition: (_)? @monitor.condition opcode: (_) @monitor.open
  end: (fixed_monitor_end control: (_)? @monitor.end_level opcode: (_) @monitor.end))
(fixed_on_exception control: (_)? @monitor.handler_level opcode: (_) @monitor.handler
  (operation_extender flags: (_) @monitor.current_procedure)
  selectors: (monitor_message_selectors message: (exception_message_id) @monitor.exact))
(fixed_on_exception opcode: (_) @monitor.handler
  selectors: (monitor_message_selectors message: (exception_message_pattern) @monitor.pattern))
(fixed_on_error control: (_)? @monitor.handler_level opcode: (_) @monitor.handler
  selectors: (monitor_status_selectors status: (_) @monitor.status))
(free_on_exception opcode: (_) @monitor.handler
  selectors: (monitor_message_selectors message: (exception_message_pattern) @monitor.pattern))
(free_on_exception opcode: (_) @monitor.handler
  selectors: (monitor_message_selectors message: (any_exception_message) @monitor.any_message))
(free_on_error opcode: (_) @monitor.handler !selectors
  body: (free_body (free_call invocation: (invocation target: (_) @monitor.default_action))))
(free_on_exception opcode: (_) @monitor.outer_handler
  body: (free_body (free_monitor handler: (free_on_error opcode: (_) @monitor.nested_handler
    selectors: (monitor_status_selectors status: (_) @monitor.nested_status))
    end: (free_monitor_end opcode: (_) @monitor.nested_end))))

(invocation target: [(file_end_builtin) (file_equal_builtin) (file_found_builtin)
                     (file_open_builtin) (operation_status_builtin)] @feedback.builtin
  arguments: (file_feedback_arguments file: (identifier) @feedback.file)) @feedback.expression
(invocation target: [(file_end_builtin) (file_equal_builtin) (file_found_builtin)
                     (operation_status_builtin)] @feedback.latest !arguments) @feedback.expression
(invocation target: (system_query_builtin) @system.query)
(indexed_reference object: (qualified_reference) @array.qualified_object
  index: (_) @array.index)
[(fixed_expression_continued_name part: (_) @continued_name.part)
 (fixed_keyword_continued_name part: (_) @continued_name.part)
 (fixed_file_continued_name part: (_) @continued_name.part)]
(invocation target: (operation_error_builtin) @feedback.error !arguments) @feedback.expression

(invocation target: (builtin_name) @decimal.builtin
  arguments: (decimal_conversion_arguments source: (_) @decimal.source
    precision: (_) @decimal.precision scale: (_) @decimal.scale))
(invocation target: (builtin_name) @decimal.builtin
  arguments: (decimal_conversion_arguments source: (_) @decimal.source
    format: (decimal_datetime_format name: (_) @decimal.format separator: (_)? @decimal.separator)))
(invocation target: (builtin_name) @decimal.inherited
  arguments: (decimal_conversion_arguments source: (_) @decimal.source !format !precision))
(invocation target: (builtin_name) @numeric_conversion.builtin
  arguments: (numeric_conversion_arguments source: (_) @numeric_conversion.source))
(invocation target: (builtin_name) @decimal_positions.builtin
  arguments: (decimal_position_arguments number: (_) @decimal_positions.number))
(constant_builtin function: (builtin_name) @decimal_positions.constant
  arguments: (decimal_position_arguments number: (_) @decimal_positions.number))
(invocation target: (builtin_name) @float_edit.builtin
  arguments: (float_edit_arguments number: (_) @float_edit.number))
(constant_builtin function: (builtin_name) @float_edit.constant
  arguments: (float_edit_arguments number: (_) @float_edit.number))

(invocation target: [(date_conversion_builtin) (time_conversion_builtin)
                     (timestamp_conversion_builtin)] @datetime.clock !arguments) @datetime.expression
(invocation target: [(date_conversion_builtin) (time_conversion_builtin)] @datetime.convert
  arguments: [(date_conversion_arguments source: (_) @datetime.source !format)
              (time_conversion_arguments source: (_) @datetime.source !format)])
(invocation target: [(date_conversion_builtin) (time_conversion_builtin)] @datetime.convert
  arguments: [(date_conversion_arguments source: (_) @datetime.source
                format: (datetime_input_format name: (_) @datetime.format separator: (_)? @datetime.separator))
              (time_conversion_arguments source: (_) @datetime.source
                format: (datetime_input_format name: (_) @datetime.format separator: (_)? @datetime.separator))])
(invocation target: (timestamp_conversion_builtin) @datetime.convert
  arguments: (timestamp_conversion_arguments source: (_) @datetime.source !format
    fractional_digits: (_)? @datetime.fraction))
(invocation target: (timestamp_conversion_builtin) @datetime.convert
  arguments: (timestamp_conversion_arguments source: (_) @datetime.source
    format: (timestamp_input_format name: (_) @datetime.format separator: (_)? @datetime.separator)
    fractional_digits: (_)? @datetime.fraction))
(invocation target: (timestamp_conversion_builtin) @datetime.clock
  arguments: (timestamp_conversion_arguments mode: (_) @datetime.mode
    fractional_digits: (_)? @datetime.fraction)) @datetime.expression
(duration_difference_arguments minuend: (_) @elapsed.end subtrahend: (_) @elapsed.start
  unit: (_) @elapsed.unit fractional_digits: (_)? @elapsed.fraction)
(datetime_component_arguments source: (_) @datetime_part.source unit: (_) @datetime_part.unit
  digits: (_)? @datetime_part.digits fractional_digits: (_)? @datetime_part.fraction)
(binary_expression left: (_) @duration.base operator: ["+" "-"] @duration.operation
  right: (duration_constructor unit: (_) @duration.unit amount: (_) @duration.amount))
[(fixed_assignment target: (_) @duration.target operator: ["+=" "-="] @duration.operation
   value: (duration_constructor unit: (_) @duration.unit amount: (_) @duration.amount))
 (free_assignment target: (_) @duration.target operator: ["+=" "-="] @duration.operation
   value: (duration_constructor unit: (_) @duration.unit amount: (_) @duration.amount))]

(invocation target: (builtin_name) @length.builtin
  arguments: (length_query_arguments source: (_) @length.source mode: (_)? @length.mode))
(constant_builtin function: (builtin_name) @length.constant
  arguments: (length_query_arguments source: (_) @length.source mode: (_)? @length.mode))
[(invocation target: (builtin_name) @element_count.builtin
   arguments: (element_count_arguments collection: (_) @element_count.collection mode: (_)? @element_count.mode))
 (constant_builtin function: (builtin_name) @element_count.constant
   arguments: (element_count_arguments collection: (_) @element_count.collection mode: (_)? @element_count.mode))]
(storage_size_arguments storage: (_) @storage_size.storage mode: (_)? @storage_size.mode)
(storage_size_arguments literal: (_) @storage_size.literal)
(storage_size_arguments constant_expression: (_) @storage_size.constant_expression)
(invocation target: (builtin_name) @occurrence.builtin
  arguments: (occurrence_query_arguments structure: (_) @occurrence.structure))
(c_string_read_arguments pointer: (_) @c_string.pointer max_length: (_)? @c_string.limit)
(invocation target: (builtin_name) @character_count.builtin
  arguments: (character_count_arguments source: (_) @character_count.source))
(invocation target: (builtin_name) @extremum.builtin arguments: (extremum_arguments) @extremum.items)
(constant_builtin function: (builtin_name) @extremum.constant arguments: (extremum_arguments) @extremum.items)

(length_target storage: (_) @length.write)
(array_elements_target array: (_) @element_count.write mode: (_)? @element_count.write_mode)
(occurrence_target structure: (_) @occurrence.write)
(c_string_target pointer: (_) @c_string.write max_length: (_) @c_string.write_limit)

(invocation target: [(lookup_equal) (lookup_not_equal) (lookup_less) (lookup_less_equal)
                     (lookup_greater) (lookup_greater_equal)] @array_lookup.comparison
  arguments: (array_lookup_arguments search: (_) @array_lookup.search array: (_)? @array_lookup.array
    projection: (array_key_projection selection: (_) @array_lookup.selection key: (_) @array_lookup.key)?
    start: (_)? @array_lookup.start count: (_)? @array_lookup.count))
(invocation target: [(lookup_equal) (lookup_not_equal) (lookup_less) (lookup_less_equal)
                     (lookup_greater) (lookup_greater_equal)] @table_lookup.comparison
  arguments: (table_lookup_arguments search: (_) @table_lookup.search search_table: (_) @table_lookup.table
    alternate_table: (_)? @table_lookup.alternate))
(invocation target: (builtin_name) @array_extremum.operation
  arguments: (array_extremum_arguments array: (_)? @array_extremum.array
    projection: (array_key_projection selection: (_) @array_extremum.selection key: (_) @array_extremum.key)?
    start: (_)? @array_extremum.start count: (_)? @array_extremum.count))
(invocation target: (builtin_name) @array_sum.operation
  arguments: (array_sum_arguments array: (_) @array_sum.array))
(invocation target: (builtin_name) @array_join.operation
  arguments: (array_concatenation_arguments separator: (_)? @array_join.separator
    separator_mode: (_)? @array_join.separator_mode array: (_) @array_join.array mode: (_)? @array_join.character_mode))
(invocation target: (builtin_name) @string_join.operation
  arguments: (concatenation_arguments separator: (_)? @string_join.separator separator_mode: (_)? @string_join.separator_mode
    mode: (_)? @string_join.character_mode) @string_join.arguments)
(array_projection_selector array: (_) @array_projection.axis index: (_) @array_projection.selector)

(invocation target: (builtin_name) @text_check.operation
  arguments: (text_check_arguments comparator: (_) @text_check.comparator base: (_) @text_check.base
    start: (_)? @text_check.start mode: (_)? @text_check.mode))
(invocation target: (builtin_name) @text_rewrite.operation
  arguments: (scan_replace_arguments search: (_) @text_rewrite.search replacement: (_) @text_rewrite.replacement
    source: (_) @text_rewrite.source start: (_)? @text_rewrite.start scan_length: (_)? @text_rewrite.scan_length
    mode: (_)? @text_rewrite.mode))
(invocation target: (builtin_name) @text_rewrite.operation
  arguments: (positional_replace_arguments replacement: (_) @text_rewrite.replacement
    source: (_) @text_rewrite.source start: (_)? @text_rewrite.start remove_length: (_)? @text_rewrite.remove_length
    mode: (_)? @text_rewrite.mode))
(invocation target: (builtin_name) @text_translation.operation
  arguments: (text_translation_arguments from: (_) @text_translation.from to: (_) @text_translation.to
    source: (_) @text_translation.source start: (_)? @text_translation.start mode: (_)? @text_translation.mode))
(invocation target: (builtin_name) @text_case.operation
  arguments: (text_case_arguments source: (_) @text_case.source start: (_)? @text_case.start
    length: (_)? @text_case.length mode: (_)? @text_case.mode))
(invocation target: (builtin_name) @text_edge.operation
  arguments: (text_edge_arguments source: (_) @text_edge.source length: (_) @text_edge.length mode: (_)? @text_edge.mode))

(_ (builtin_name) @encoding.operation
   arguments: [
     (character_conversion_arguments source: (_) @encoding.source
       format: (character_datetime_format name: (_) @encoding.format separator: (_)? @encoding.separator)?
       format_or_ccsid: (_)? @encoding.format_or_ccsid ccsid: (ccsid_value)? @encoding.ccsid)
     (graphic_conversion_arguments source: (_) @encoding.source ccsid: (ccsid_value)? @encoding.ccsid)
     (ucs2_conversion_arguments source: (_) @encoding.source ccsid: (ccsid_value)? @encoding.ccsid)
   ] @encoding.arguments)
(ccsid_value code: (_) @ccsid.code)
(ccsid_value symbol: (_) @ccsid.symbol)
(control_ccsid_exact mode: (_) @ccsid.policy)
(default_ccsid target: (_) @ccsid.target ccsid: (ccsid_value) @ccsid.value)
[(default_date_format) (default_time_format)] @encoding.default
(internal_datetime_format name: (_) @default_format.name separator: (_)? @default_format.separator)
(compiler_set_defaults setting: (_) @default_setting.set)
(compiler_restore_defaults setting: (_) @default_setting.restore)
(restore_ccsid target: (_) @ccsid.restore_target)

[(definition_date_format kind: (_) @definition_format.keyword
   format: (date_format name: (_) @definition_format.name separator: (_)? @definition_format.separator))
 (definition_time_format kind: (_) @definition_format.keyword
   format: (time_format name: (_) @definition_format.name separator: (_)? @definition_format.separator))]
[(file_date_format kind: (_) @file_format.keyword
   format: (date_format name: (_) @file_format.name separator: (_)? @file_format.separator))
 (file_time_format kind: (_) @file_format.keyword
   format: (time_format name: (_) @file_format.name separator: (_)? @file_format.separator))]
[(free_data_type kind: (data_type_name) @storage_format.type
   format: [(date_format) (time_format)] @storage_format.value)
 (enumeration_type kind: (data_type_name) @storage_format.type
   format: [(date_format) (time_format)] @storage_format.value)]
[(free_data_type kind: (data_type_name) @timestamp_type.kind fractional_seconds: (_) @timestamp_type.precision)
 (enumeration_type kind: (data_type_name) @timestamp_type.kind fractional_seconds: (_) @timestamp_type.precision)]
(fixed_definition_keyword_line attribute: [(definition_date_format) (definition_time_format)] @continued_format.attribute)
(fixed_prototype_header name: (_) @prototype_format.owner
  attribute: [(definition_date_format) (definition_time_format)] @prototype_format.attribute)
(fixed_interface_header attribute: [(definition_date_format) (definition_time_format)] @interface_format.attribute)
(fixed_signature_parameter name: (_) @parameter_format.owner
  attribute: [(definition_date_format) (definition_time_format)] @parameter_format.attribute)
(fixed_overloaded_prototype name: (_) @overload_format.owner
  return_attributes: (fixed_overload_return_attributes
    attribute: [(definition_date_format) (definition_time_format)] @overload_format.attribute))
