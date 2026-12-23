(program_card target: (rsbt_program_name) @boot.read_program)
(program_card target: (wsbt_program_name) @boot.write_program)

(activity
  start: (program_card target: (wsbt_program_name)) @boot.writer
  card: (file_card !null_output file_code: (file_code role: (i1_file_code) @boot.writer_input_code)
    logical_unit: [
      (logical_unit identifier: (unit_identifier) @boot.writer_input_unit
        disposition: (_)? @boot.writer_input_disposition)
      (file_extended_unit identifier: (unit_identifier) @boot.writer_input_unit
        disposition: (_)? @boot.writer_input_disposition on_abort: (_)? @boot.writer_input_on_abort)
    ]?) @boot.writer_input)

(activity
  start: (program_card target: (wsbt_program_name)) @boot.writer
  card: (tape_card
    operation: (tape_operation track_request: (tape_nine_track) @boot.writer_nine_track)
    file_code: (file_code role: (ot_tape_code) @boot.writer_tape_code)
    logical_unit: (removable_unit identifier: (unit_identifier) @boot.writer_tape_unit
      normal: (removable_disposition)? @boot.writer_tape_disposition
      on_abort: (removable_disposition)? @boot.writer_tape_on_abort)?
    file_name: (tape_file_name)? @boot.writer_tape_name
    density: (tape_density)? @boot.writer_tape_density) @boot.writer_tape)

(activity
  start: (program_card target: (rsbt_program_name)) @boot.reader
  card: (tape_card operation: (tape_operation) @boot.reader_tape_operation
    file_code: (file_code) @boot.reader_tape_code) @boot.reader_tape_candidate)
(activity
  start: (program_card target: (rsbt_program_name)) @boot.reader
  card: (prmfl_card file_code: (file_code) @boot.reader_output_code
    access: [(access_mode permission: (write_permission))
             (access_mode additional_permission: (write_permission))]
    path: (catalog_path) @boot.reader_output_path) @boot.reader_output_candidate)
