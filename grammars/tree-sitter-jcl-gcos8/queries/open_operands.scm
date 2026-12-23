; These captures describe written positions and context, not runtime meanings.
(sysout_card
  !destination !option_3 !option_4
  file_code: (file_code) @sysout.no_destination_code) @sysout.no_destination
(sysout_card file_code: (file_code) @sysout.named_code
  destination: (named_output_destination) @sysout.written_destination) @sysout.named
(sysout_card file_code: (file_code) @sysout.origin_code
  destination: (origin_output_destination) @sysout.origin) @sysout.uses_origin
(sysout_card !option_3
  file_code: (file_code) @sysout.position_four_code
  destination: (_)? @sysout.position_four_destination
  option_4: (sysout_option_4) @sysout.position_four) @sysout.blank_third
(file_card file_code: (file_code) @file.code
  named_allocation: (named_allocation) @file.named
  allocation: (allocation)? @file.capacity) @file.card
(configured_activity
  setup: (execution_setup) @file.configured_setup
  activity: (activity start: (execute_card) @file.configured_execution
    card: (file_card file_code: (file_code) @file.configured_code
      named_allocation: (named_allocation)? @file.configured_name
      allocation: (allocation)? @file.configured_capacity) @file.configured_card))
(prmfl_card file_code: (_) @prmfl.code
  access: (_)? @prmfl.access
  organization: (file_organization
    kind: (unverified_prmfl_organization) @prmfl.unverified)) @prmfl.card
; Setup remains a single capture: multiple written SELECT cards do not imply multiple bindings.
(configured_activity
  setup: (execution_setup) @prmfl.configured_setup
  activity: (activity start: (execute_card) @prmfl.configured_execution
    card: (prmfl_card file_code: (_) @prmfl.configured_code
      access: (_)? @prmfl.configured_access
      organization: (_) @prmfl.configured_organization) @prmfl.configured_card))
(option_card option: (compiler_option
  (unclassified_loader_option name: (word) @loader.literal) @loader.unverified)) @loader.card
(option_card option: (compiler_option (loader_memory_release) @loader.memory_release))
