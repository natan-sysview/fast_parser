; Ranges are source-only. A record's active spelling is decided per activity.
(activity start: (program_card target: (sced_program_name) @sced.program) @sced.owner)
(activity start: (program_card target: (sced_program_name)
  option: (sense_switch) @sced.sense_switch) @sced.owner)
(activity start: (program_card target: (sced_program_name)
  option: (argument) @sced.unclassified_program_option) @sced.owner)
(activity start: (program_card target: (sced_program_name)) @sced.owner
  input: (copy_data_block
    header: (copy_data_card file_code: (file_code) @sced.copy_code) @sced.header
    terminator: (endcopy_card) @sced.end) @sced.copy)
(activity start: (program_card target: (sced_program_name)) @sced.owner
  card: (_ file_code: (file_code) @sced.resource_code))
(activity start: (program_card target: (sced_program_name)) @sced.owner
  input: (data_block header: (data_card file_code: (file_code) @sced.resource_code)))
(activity start: (program_card target: (sced_program_name)) @sced.owner
  inclusion: (_) @sced.external_scope)
(activity start: (program_card target: (sced_program_name)) @sced.owner
  card: (dynamic_card) @sced.external_scope)
(activity start: (program_card target: (sced_program_name)) @sced.owner
  card: (file_card file_code: (file_code) @sced.null_code
    null_output: (null_option) @sced.null_option) @sced.null_card)
(configured_activity
  setup: (execution_setup card: (select_card) @sced.external_setup @sced.listing_external_setup)
  activity: (activity start: (program_card target: (sced_program_name)) @sced.owner))

(copy_data_block
  candidate: (sced_edit_record name: (sced_directive_name) @sced.name
    (sced_insert before: (integer) @sced.before)) @sced.candidate) @sced.copy
(copy_data_block
  candidate: (sced_edit_record name: (sced_directive_name) @sced.name
    (sced_replace first: (integer) @sced.first last: (integer) @sced.last)) @sced.candidate) @sced.copy
(copy_data_block
  definition: (sced_directive_definition name: (sced_directive_name) @sced.definition_name) @sced.definition) @sced.copy
(activity start: (program_card target: (sced_program_name))
  input: (copy_data_block inclusion: (select_data_card) @sced.external_payload) @sced.copy)
(activity start: (program_card target: (sced_program_name))
  input: (copy_data_block spawn: (spawned_job) @sced.external_payload) @sced.copy)
(activity start: (program_card target: (sced_program_name))
  input: (copy_data_block record: (copy_record) @sced.raw_record) @sced.copy)
