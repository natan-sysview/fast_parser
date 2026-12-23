(job header: (ident_card account: (account_reference user: (account_name) @job.account))) @job
(job header: (ident_card account: (account_reference parameter: (template_parameter) @job.account_parameter))) @job
(job
  preamble: (userid_card account: (account_reference user: (account_name) @job.preamble_user))
  header: (ident_card account: (account_reference user: (account_name) @job.preamble_ident_account)))
(job
  preamble: (userid_card account: (account_reference parameter: (template_parameter) @job.preamble_user_parameter)))
(job header: (ident_card)
  (userid_card account: (account_reference user: (account_name) @job.local_user)))
(job header: (ident_card)
  (userid_card account: (account_reference parameter: (template_parameter) @job.local_user_parameter)))
(ident_card banner: (banner) @ident.banner)
(ident_card banner: (template_parameter) @ident.banner_parameter)
(ident_card banner: (ident_template_banner
  parameter: (template_parameter) @ident.banner_parameter
  suffix: (ident_banner_suffix) @ident.banner_suffix) @ident.banner_qualified)
(ident_card qualifier: (ident_detail) @ident.detail)
(ident_card (card_remark text: (comment_text) @ident.remark))
(job system_number: (snumb_card number: (_) @job.system_number urgency: (_)? @job.urgency)
  header: (ident_card account: (account_reference user: (_) @job.numbered_account)))
(job system_number: (snumb_card number: (_) @job.system_number urgency: (_)? @job.urgency)
  header: (ident_card account: (account_reference parameter: (template_parameter) @job.numbered_account_parameter)))
(job system_number: (snumb_card number: (_) @job.system_number)
  identification: (ident_card account: (account_reference user: (_) @job.additional_account)))
(job system_number: (snumb_card number: (_) @job.system_number)
  identification: (ident_card account: (account_reference parameter: (template_parameter) @job.additional_account_parameter)))
(job identification: (ident_card account: (account_reference user: (_) @job.activity_account))
  . [(activity start: (_) @job.identified_activity)
     (configured_activity activity: (activity start: (_) @job.identified_activity))])
(job identification: (ident_card account: (account_reference parameter: (template_parameter) @job.activity_account_parameter))
  . [(activity start: (_) @job.identified_activity)
     (configured_activity activity: (activity start: (_) @job.identified_activity))])

(configured_activity
  setup: (execution_setup card: (select_card target: (catalog_path) @selection.target))
  activity: (activity start: (execute_card) @execution.card)) @execution.configured

(configured_activity
  setup: (execution_setup card: (select_card) @execution.selection)
  activity: (activity
    start: (execute_card) @execution.start
    card: (limits_card) @execution.limits))

(configured_activity
  setup: (execution_setup card: (library_card) @execution.library)
  activity: (activity start: (execute_card) @execution.library_owner))

(configured_activity
  setup: (execution_setup card: (library_card file_code: (file_code) @library.reference_code))
  activity: (activity start: (execute_card) @library.reference_owner))

(activity start: (execute_card) @library.local_owner
  card: [(prmfl_card file_code: (_) @library.local_code)
         (file_card file_code: (file_code) @library.local_code)] @library.local_card)

(configured_activity
  setup: (execution_setup card: (option_card) @execution.option)
  activity: (activity start: (execute_card) @execution.option_owner))

(select_card target: (catalog_path) @selection.reference)
(execution_setup
  card: (select_card target: (catalog_path) @selection.dependent_reference)
  . dependent_input: (select_dependent_input record: (select_dependent_record) @selection.dependent_record))

(select_card
  target: (catalog_path) @selection.substitution_target
  substitution: (select_substitution
    keyword: (select_substitution_keyword) @selection.keyword
    replacement: (select_replacement) @selection.replacement))
(activity
  start: (_) @selection.local_activity
  inclusion: (select_card target: (catalog_path) @selection.local_reference))
(select_data_card target: (catalog_path) @selection.data_reference)
(copy_data_block
  header: (copy_data_card file_code: (_) @selection.copy_file)
  inclusion: (select_data_card target: (catalog_path) @selection.copy_reference))
(copy_data_block
  header: (copy_data_card file_code: (file_code) @spawn.file_code)
  spawn: (spawned_job
    marker: (spawn_marker mode: (spawn_mode) @spawn.mode)
    header: (ident_card account: (account_reference user: (account_name) @spawn.account))
    end: (endjob_card) @spawn.end))
(activity
  start: (_) @selection.copy_activity
  input: (copy_data_block
    inclusion: (select_data_card target: (catalog_path) @selection.activity_copy_reference)))
(data_block header: (data_card) @selection.data_select_header
  inclusion: (select_card target: (catalog_path) @selection.data_select_reference))
(activity start: (_) @selection.data_activity
  input: (data_block inclusion: (select_card target: (catalog_path) @selection.activity_data_reference)))
(submission_select_card target: (catalog_path) @selection.submission_reference)
(activity start: (program_card target: [(word) (rlhs_program_name) (pascal_program_name) (b_program_name) (qutu_program_name)
                                        (qutd_program_name) (quti_program_name)
                                        (qutl_program_name) (qutp_program_name)
                                        (qutc_program_name) (qutj_program_name)
                                        (q2util_program_name) (tp_lib_program_name)
                                        (sl_upd_program_name) (lodl_program_name) (sced_program_name)
                                        (tsyst_program_name)] @program.target)) @program.activity
(run_card run_unit: (run_unit_specification path: (catalog_path) @run.unit))
(run_unit_specification path: (catalog_path (path_component) @run.path_component))
(run_unit_specification path: (catalog_path root: (catalog_root_marker) @run.path_root))
(run_card run_unit: (run_unit_specification path: (catalog_path) @run.selected_file)
          selector: (run_unit_selector name: (run_unit_name) @run.name))
(run_options dump: (run_dump) @run.dump)
(run_options system_dump: (run_system_dump) @run.system_dump)
(run_card selector: (run_unit_selector name: (run_unit_name) @run.environment_unit)
          environment: (run_environment file: (run_environment_file) @run.environment_file))
(activity start: (lked_card) @linkage.activity
  input: (linkage_input_block record: (linkage_input_record) @linkage.record))
(activity start: (lked_card) @linkage.activity input: [
  (linkage_input_block directive: (_) @linkage.directive)
  (linkage_ascii_block directive: (_) @linkage.directive)
  (linkage_data_block directive: (_) @linkage.directive)
  (linkage_data_block media: (linkage_ascii_block directive: (_) @linkage.directive))
])
(execute_card option: (execution_option (sense_switch) @execute.switch))
(execute_card option: (execution_option (execution_dump) @execute.dump))
(execute_card option: (execution_option (execution_purge) @execute.purge))
(execute_card option: (execution_option (execution_clear) @execute.clear))
(execute_card option: (execution_option (execution_restart) @execute.restart))
(execute_card option: (execution_option (execution_segmentation) @execute.segmentation))
(execute_card option: (execution_option (execution_debug) @execute.debug))
(execute_card option: (execution_option (unclassified_execution_option) @execute.unclassified_option))
(execution_dump policy: (_) @execution.dump_policy)
(execution_purge policy: (_) @execution.purge_policy)
(execution_clear policy: (_) @execution.clear_policy)
(execution_restart policy: (_) @execution.restart_policy)
(program_card target: [(word) (rlhs_program_name)] @program.reload_target image: (core_image_selection name: (_) @program.reload_image))
(program_card option: (execution_purge) @program.purge)
(program_card option: (execution_clear) @program.clear)
(program_card target: (_) @program.policy_owner option: (compile_dump policy: (_) @program.dump_policy))
(program_card target: (_) @program.policy_owner option: (compile_restart policy: (_) @program.restart_policy))
(goto_card target: (branch_target) @jump.target)
(goto_card target: (endjob_target) @jump.end_job)
(branch_label_card label: (branch_label) @jump.label)
(deck_marker label: (marker_label) @jump.label)
(branch_label_card label: (_) @label.name terminator: (_) @label.terminator)
(deck_marker label: (_) @label.name terminator: (_) @label.terminator)
(if_card condition: (switch_test bit: (switch_bit) @jump.test_bit)
         target: (branch_target) @jump.conditional_target)
(activity start: (_) @jump.activity
          postcondition: (if_card condition: (switch_test bit: (switch_bit) @jump.test_bit)
                        target: (branch_target) @jump.conditional_target))
(activity start: (_) @jump.if_activity
          postcondition: (if_card condition: (_) @jump.condition target: (_) @jump.destination))
(activity start: (_) @jump.when_activity
          card: (when_card condition: (_) @jump.condition target: (_) @jump.destination))
(if_card target: (endjob_target) @jump.end_job)
(when_card target: (endjob_target) @jump.end_job)
(switch_step operator: (_) @jump.operator operand: (_) @jump.operand)
(activity start: [(objlib_card) (lodlib_card) (gensys_card)] @activity.reference_only)
([(objlib_card unverified_tail: (unverified_activity_tail) @activity.unverified_tail)
  (lodlib_card unverified_tail: (unverified_activity_tail) @activity.unverified_tail)
  (gensys_card unverified_tail: (unverified_activity_tail) @activity.unverified_tail)])
(activity start: [(objlib_card) (gensys_card)] @activity.unverified_input_owner
  input: (implicit_input_block record: (implicit_input_record) @activity.unverified_input_record))
