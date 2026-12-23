(global_assignment name: (global_name) @global.name value: (_) @global.value)
(global_card assignment: (global_assignment name: (_) @global.explicit_name value: (_) @global.explicit_value))
(default_card assignment: (global_assignment name: (_) @global.default_name value: (_) @global.default_value))
(global_value_group parameter: (template_parameter name: (_) @global.template_name))
(global_bare_reference name: (_) @global.reference)
(global_delimited_reference name: (_) @global.delimited_reference)
(parameterized_branch_target prefix: (_) @global.branch_prefix
  reference: (global_reference) @global.branch_reference)
(parameterized_branch_target prefix: (_)? @template.branch_prefix
  reference: (template_parameter) @template.branch_reference)
(path_component parameter: (template_parameter) @template.path_parameter
  suffix: (path_name) @template.path_suffix
  suffix_parameter: (template_parameter) @template.path_suffix_parameter)
(prmfl_card file_code: (_) @global.access_file access: (access_mode reference: (_) @global.access_reference))
(path_component variable: (_) @global.path_reference)
(path_component variable_prefix: (path_name) @global.path_prefix variable: (_) @global.prefixed_reference)
(path_component variable: (_) @global.suffixed_reference variable_suffix: (_) @global.path_suffix)
(activity start: (_) @dynamic.activity
  card: (dynamic_card operation: (global_bare_reference name: (_) @dynamic.operation_name)))
(dynamic_card operation: (_) @dynamic.operation operands: (dynamic_operands) @dynamic.operands)
(dynamic_operands first: (_) @dynamic.first)
(dynamic_operand_slot value: (_) @dynamic.slot_value) @dynamic.slot
(dynamic_operand_slot !value) @dynamic.empty_slot
(dynamic_operand reference: (_) @dynamic.operand_reference)
