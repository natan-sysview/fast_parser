(activity start: (program_card target: (mail_program_name) @mail.program)
  input: (mail_command_data
    header: (data_card file_code: (file_code role: (cz_file_code) @mail.cz))
    command: (mail_command_line) @mail.cz_command))
(activity start: (program_card target: (mail_program_name) @mail.program)
  input: (mail_command_data
    header: (data_card file_code: (file_code role: (cz_file_code) @mail.cz))
    media: (mail_ascii_command_data command: (mail_command_line) @mail.cz_command
      terminator: (enx_card)? @mail.cz_enx)))
(activity start: (program_card target: (mail_program_name))
  input: (mail_interactive_data header: (data_card
    file_code: (file_code role: (istar_file_code) @mail.istar))))
(activity input: (mail_command_data) input: (mail_interactive_data)) @mail.cz_overrides_istar
(activity input: (mail_interactive_data) input: (mail_command_data)) @mail.cz_overrides_istar
(mail_send_command recipient: (mail_address) @mail.recipient)
(mail_subject value: (_) @mail.subject)
(mail_input_redirect reference: (mail_file_reference code: (file_code) @mail.read_code))
(mail_output_redirect reference: (mail_file_reference code: (file_code) @mail.write_code))
(mail_print_command verb: (mail_print_verb) @mail.print)
(mail_unread_option sign: (mail_option_sign) @mail.sign name: (mail_option_name) @mail.option)
(mail_inline_message record: (mail_message_record) @mail.body)
(mail_opaque_stream record: (mail_raw_record) @mail.opaque_record)
