(activity start: (lodlib_card) @lodlib.activity
  input: (lodlib_input header: (data_card file_code: (file_code) @lodlib.channel)))
(lodlib_get verb: (lodlib_get_verb) @lodlib.get file: (file_code) @lodlib.file)
(lodlib_get file: (file_code role: (hstar_file_code) @lodlib.hstar))
(lodlib_update verb: (lodlib_update_verb) @lodlib.update)
(lodlib_table verb: (lodlib_table_verb) @lodlib.table)
(activity start: (lodlib_card) @lodlib.candidate_owner
  input: (lodlib_input candidate: (lodlib_directive_candidate
    verb: (_) @lodlib.candidate_verb
    unverified_tail: (lodlib_unverified_tail)? @lodlib.candidate_tail) @lodlib.candidate))
