(execution_setup card: (select_card
  target: (catalog_path catalog: (path_name) @tf.catalog member: (path_name) @tf.member) @tf.deck
  command: (tf_command) @tf.direct_command))
(activity start: (program_card target: (tf_program_name) @tf.program)
  input: (tf_command_data
    header: (data_card file_code: (file_code role: (cz_file_code) @tf.cz))
    command: (tf_command) @tf.cz_command))
(activity start: (program_card target: (tf_program_name) @tf.program)
  input: (tf_command_data
    header: (data_card file_code: (file_code role: (cz_file_code) @tf.cz))
    media: (tf_ascii_command_data command: (tf_command) @tf.ascii_command
      terminator: (enx_card)? @tf.enx)))
(tf_command input: (tf_file) @tf.input)
(tf_command output: (tf_file) @tf.output)
(tf_command input: (tf_file reference: (tf_batch_file_code code: (file_code) @tf.input_code)))
(tf_command output: (tf_file reference: (tf_batch_file_code code: (file_code) @tf.output_code)))
(tf_diversion name: (tf_diversion_key) @tf.diversion_name
  index: (tf_diversion_index)? @tf.diversion_index
  file: (tf_file) @tf.diversion_file)
(tf_legacy_index name: (tf_legacy_index_name) @tf.index_name file: (tf_file) @tf.index_file)
(tf_page_option name: (tf_page_option_name) @tf.page_option count: (integer) @tf.page_count)
(tf_switch sign: (tf_option_sign) @tf.sign name: (tf_switch_name) @tf.switch)
(tf_request) @tf.request
