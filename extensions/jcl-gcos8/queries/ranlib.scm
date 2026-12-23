(program_card target: (ranlib_program_name) @ranlib.program)
(activity
  start: (program_card target: (ranlib_program_name)) @ranlib.owner
  card: (prmfl_card
    file_code: (file_code role: (a4_file_code) @ranlib.output_code)
    access: [
      (access_mode permission: (write_permission) @ranlib.output_write)
      (access_mode additional_permission: (write_permission) @ranlib.output_write)
    ]
    organization: (random_organization) @ranlib.output_organization
    path: (catalog_path) @ranlib.output_path))
(activity
  start: (program_card target: (ranlib_program_name)) @ranlib.owner
  card: (prmfl_card
    file_code: (file_code role: (loader_directive_file_code) @ranlib.permanent_input_code)
    access: (access_mode permission: (read_permission) @ranlib.permanent_input_read)
    organization: (linked_organization kind: (permanent_sequential_organization) @ranlib.permanent_input_organization)
    path: (catalog_path) @ranlib.permanent_input_path))
(activity
  start: (program_card target: (ranlib_program_name)) @ranlib.owner
  card: (file_card !null_output file_code: (file_code role: (loader_directive_file_code) @ranlib.temporary_input_code)
    logical_unit: [
      (logical_unit identifier: (unit_identifier) @ranlib.temporary_input_unit)
      (file_extended_unit identifier: (unit_identifier) @ranlib.temporary_input_unit)
    ]?
    allocation: (allocation)? @ranlib.temporary_input_size) @ranlib.temporary_input)
(activity
  start: (program_card target: (ranlib_program_name)) @ranlib.owner
  input: (copy_data_block
    header: (copy_data_card file_code: (file_code role: (rstar_data_file_code) @ranlib.copy_code)) @ranlib.copy_header
    terminator: (endcopy_card) @ranlib.copy_end))
(activity
  start: (program_card target: (ranlib_program_name)) @ranlib.owner
  input: (copy_data_block
    header: (copy_data_card file_code: (file_code role: (rstar_data_file_code)))
    inclusion: (select_data_card target: (catalog_path) @ranlib.member_path) @ranlib.member))

; Both written units are returned; their equality and file identity are not asserted.
(_
  (activity start: (filedit_card) @ranlib.candidate_editor
    card: (file_card file_code: (file_code role: (loader_directive_file_code))
      logical_unit: (logical_unit identifier: (unit_identifier) @ranlib.candidate_editor_unit
        disposition: (write_inhibit_disposition))))
  .
  (activity start: (program_card target: (ranlib_program_name)) @ranlib.candidate_program
    card: (file_card file_code: (file_code role: (loader_directive_file_code))
      logical_unit: [
        (logical_unit identifier: (unit_identifier) @ranlib.candidate_program_unit
          disposition: (release_disposition))
        (file_extended_unit identifier: (unit_identifier) @ranlib.candidate_program_unit
          disposition: (release_disposition))
      ])))
