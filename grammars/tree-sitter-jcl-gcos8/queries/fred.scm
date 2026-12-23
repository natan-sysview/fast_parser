(activity start: (program_card target: (fred_program_name) @fred.program)
  input: (fred_invocation_input invocation: (fred_command_line) @fred.invocation))
(activity start: (program_card target: (fred_program_name) @fred.program)
  input: (fred_editor_input) @fred.editor)
(activity start: (program_card target: (fred_program_name) @fred.program)
  input: (fred_data_input
    header: (data_card file_code: (file_code role: (istar_file_code) @fred.input_code))
    body: (fred_invocation_input invocation: (fred_command_line) @fred.invocation)))
(activity start: (program_card target: (fred_program_name) @fred.program)
  input: (fred_data_input
    header: (data_card file_code: (file_code role: (istar_file_code) @fred.input_code))
    body: (fred_editor_input) @fred.editor))
(fred_command_line file: (fred_argument) @fred.file)
(fred_command_line argument: (fred_argument) @fred.argument)
(fred_invocation_input record: (fred_program_input_record) @fred.program_record)
(fred_editor_input record: (fred_editor_record) @fred.editor_record)
(fred_report_record media: [(fred_media3) (fred_media7)] @fred.report_media
  destination: (fred_report_path)? @fred.report_path) @fred.report
