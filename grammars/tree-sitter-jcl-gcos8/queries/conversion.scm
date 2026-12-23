(activity start: (conver_card) @conversion.activity
          card: (bmc_input_card) @conversion.input)
(activity start: (conver_card) @conversion.activity
          card: (bmc_output_card) @conversion.output)
(bmc_input_card option: (bmc_record_error
  action: (bmc_error_action) @conversion.input_error_action limit: (integer) @conversion.input_error_limit))
(bmc_input_card option: (bmc_page_restart unit: (bmc_page_unit) @conversion.restart_unit
  first: (integer) @conversion.restart_first last: (integer)? @conversion.restart_last))
(bmc_output_card option: (bmc_media code: (bmc_media_code) @conversion.media_code))
(activity start: (conver_card) @conversion.quoted_file_activity
  card: (file_card file_code: (file_code (bmc_file_quote) @conversion.quoted_file_code)
    logical_unit: (logical_unit) @conversion.quoted_file_unit))
(bmc_label text: (bmc_label_text) @conversion.label)
(activity start: (conver_card) @conversion.activity
          card: (bmc_files_card) @conversion.file_selection)
(bmc_files_card last: (bmc_files_number) @conversion.last_file)
(bmc_files_card first: (bmc_files_number) @conversion.first_file)
(bmc_files_card through_end: (bmc_through_end) @conversion.through_end)
(bmc_route output_file: (bmc_file_index) @conversion.route_output
           source: (bmc_route_source file: (bmc_file_index) @conversion.route_input))
(bmc_route output_file: (bmc_file_index) @conversion.route_output
           output_report: (bmc_octal_report) @conversion.rewrite_report)
(bmc_route_source file: (bmc_file_index) @conversion.report_file
                  report: (bmc_octal_report) @conversion.filter_report)
(bmc_form_card identification: (bmc_form_identification) @conversion.form)
(conver_card dump: (conversion_dump policy: (_) @conversion.dump_policy))
(conver_card spinoff: (conversion_spinoff policy: (_) @conversion.spinoff_policy))
(conver_card restart: (conversion_restart policy: (_) @conversion.restart_policy))
