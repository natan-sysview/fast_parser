(dcpy_activity
  selection: (select_card target: (catalog_path
    part: (path_component name: (dcpy_object_member) @dcpy.object_member)) @dcpy.object_path)
  activity: (activity start: (execute_card) @dcpy.execute))
(dcpy_activity
  activity: (activity start: (execute_card option: (execution_option [
    (dcpy_startup_capture) @dcpy.startup_capture
    (dcpy_nsad_tape) @dcpy.nsad_tape
    (dcpy_debugger) @dcpy.debugger
    (dcpy_test_mode simulation: (_) @dcpy.test_case) @dcpy.test_mode
  ])) @dcpy.option_owner))
(dcpy_activity activity: (activity start: (execute_card) @dcpy.resource_owner
  card: (tape_card file_code: (file_code) @dcpy.tape_code) @dcpy.tape_card))
(dcpy_activity activity: (activity start: (execute_card) @dcpy.resource_owner
  card: (prmfl_card file_code: (file_code) @dcpy.output_candidate_code
    access: (access_mode permission: (write_permission))
    organization: (random_organization)
    path: (catalog_path) @dcpy.output_candidate_path)))
