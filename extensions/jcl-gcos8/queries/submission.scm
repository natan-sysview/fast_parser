(submission_select_card target: (_) @submission.target
  range: (submission_file_range start: (_) @submission.range_start end: (_) @submission.range_end))
(submission_file_range marker: (_) @submission.range_marker)
(submission_select_card target: (_) @submission.target options: (_) @submission.selected_file_options)
(submission_select_card source_options: (_) @submission.source_file_options)
(submission_options_card reset: (_) @submission.reset)
(submission_options option: (submission_output_mode) @submission.output)
(submission_options option: (submission_monitor_mode) @submission.monitor)
(submission_route station: (_) @submission.station)
(submission_urgency value: (_) @submission.urgency)
(submission_copies count: (_) @submission.copies)
(submission_ident value: (_) @submission.ident)
(submission_columns first: (_) @submission.column_first last: (_) @submission.column_last)
(submission_begin character: (_) @submission.begin_character)
(tab_option profile: (tab_profile character: (_) @submission.tab_character))
(untab_option profile: (tab_profile character: (_) @submission.untab_character))
(tab_profile character: (_) @submission.profile_character column: (integer) @submission.tab_stop)
(submission_media) @submission.media
(submission_keep_media) @submission.keep_media
(submission_select_card options: (submission_options option: (submission_media) @submission.selected_media))
(submission_select_card source_options: (submission_options option: (submission_media) @submission.source_media))
(submission_discard_nontext) @submission.discard_nontext
(submission_ignore_control_cards) @submission.ignore_control_cards
(submission_include_selected_files) @submission.include_selected_files
(submission_exclude_selected_files) @submission.exclude_selected_files
(submission_verify_records) @submission.verify_records
(submission_line_policy) @submission.line_policy
(submission_insert_line_numbers) @submission.insert
(submission_insert_line_numbers start: (_) @submission.insert_start step: (_) @submission.insert_step)
(submission_resequence) @submission.resequence
(submission_resequence start: (_) @submission.resequence_start step: (_) @submission.resequence_step)
(submission_gmap_tabs) @submission.gmap_tabs
(submission_gmap_tabs character: (_) @submission.gmap_tab_character)
(submission_label_range name: (_) @submission.label start: (_) @submission.label_start end: (_) @submission.label_end)
