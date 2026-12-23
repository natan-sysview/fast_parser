; Match written roles. Equal codes and ordering are compared by the audit.
(activity start: (lodlib_card) @get.owner
  input: (implicit_input_block record: (slflib_get
    file_code: (file_code) @get.code) @get.directive))
(activity start: (lodlib_card) @get.owner
  card: (file_card file_code: (_) @get.file_code) @get.file)
(activity start: (lodlib_card) @get.owner
  card: (prmfl_card file_code: (_) @get.prmfl_code) @get.prmfl)
