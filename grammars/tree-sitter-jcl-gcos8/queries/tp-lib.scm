(activity start: (program_card target: (tp_lib_program_name) @tp_lib.program)
  input: (tp_lib_input header: (data_card file_code: (file_code) @tp_lib.channel)))
(tp_lib_initialize verb: (tp_lib_initialize_verb) @tp_lib.initialize
  terminator: (tp_lib_period) @tp_lib.period)
(tp_lib_insert verb: (tp_lib_insert_verb) @tp_lib.insert member: (tp_lib_member) @tp_lib.member
  terminator: (tp_lib_period) @tp_lib.period)
(tp_lib_list verb: (tp_lib_list_verb) @tp_lib.list
  terminator: (tp_lib_period) @tp_lib.period)
