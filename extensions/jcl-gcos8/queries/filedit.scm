(activity
  start: (filedit_card) @filedit.owner
  input: (copy_data_block
    header: (copy_data_card file_code: (file_code
      role: [(filedit_starc_channel) (filedit_cstar_channel)] @filedit.channel)) @filedit.header
    terminator: (endcopy_card) @filedit.copy_end))

(activity
  start: (filedit_card) @filedit.owner
  card: (prmfl_card
    file_code: (file_code role: (star7_file_code) @filedit.output_code)
    access: (access_mode permission: (write_permission) @filedit.output_access)
    organization: (linked_organization kind: (permanent_sequential_organization) @filedit.output_organization)
    path: (catalog_path) @filedit.output_path) @filedit.output_assignment)

; Adjacent siblings are candidates only; clients can compare the written paths.
(_
  (activity start: (filedit_card) @filedit.candidate_editor
    card: (prmfl_card file_code: (file_code role: (star7_file_code))
      access: (access_mode permission: (write_permission))
      organization: (linked_organization kind: (permanent_sequential_organization))
      path: (catalog_path) @filedit.candidate_output_path))
  .
  (activity
    start: (compile_card compiler: (compiler_directive kind: (gmap_assembler_directive))) @filedit.candidate_assembler
    card: (prmfl_card file_code: (file_code role: (gstar_file_code))
      access: (access_mode permission: (read_permission))
      organization: (linked_organization kind: (permanent_sequential_organization))
      path: (catalog_path) @filedit.candidate_input_path)))

(filedit_card legacy_option: (editor_none_option) @filedit.legacy_none)

(activity
  start: (filedit_card) @filedit.master_owner
  input: (copy_data_block
    header: (copy_data_card file_code: (file_code
      role: (source_master_file_code) @filedit.master_copy_code)) @filedit.master_copy
    terminator: (endcopy_card) @filedit.master_copy_end))

(activity
  start: (filedit_card) @filedit.master_owner
  card: (tape_card operation: (tape_operation) @filedit.master_tape_operation
    file_code: (file_code role: (source_master_file_code) @filedit.master_tape_code)
    logical_unit: (removable_unit identifier: (unit_identifier) @filedit.master_tape_unit)?
    file_name: (tape_file_name)? @filedit.master_tape_name) @filedit.master_tape)

(activity
  start: (filedit_card) @filedit.master_owner
  card: (prmfl_card file_code: (file_code role: (old_object_master_file_code) @filedit.old_object_code)
    access: (access_mode permission: (read_permission) @filedit.old_object_access)
    organization: (linked_organization kind: (permanent_sequential_organization) @filedit.old_object_organization)
    path: (catalog_path) @filedit.old_object_path))
(activity
  start: (filedit_card) @filedit.owner
  input: (copy_data_block
    header: (copy_data_card file_code: (file_code
      role: [(filedit_starc_channel) (filedit_cstar_channel)] @filedit.channel))
    editor_command: (filedit_list_record member: (filedit_member_name) @filedit.member
      format: (filedit_compressed_deck) @filedit.format) @filedit.list))
(activity
  start: (filedit_card) @filedit.owner
  input: (copy_data_block
    editor_end: (filedit_endedit_record) @filedit.editor_end
    terminator: (endcopy_card) @filedit.copy_end))
