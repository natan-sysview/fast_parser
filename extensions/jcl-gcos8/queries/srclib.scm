(activity start: (srclib_card) @srclib.activity
  input: (_) @srclib.input)
(srclib_list member: (srclib_member) @srclib.list_member)
(srclib_delete member: (srclib_member) @srclib.delete_member)
(srclib_append_file member: (srclib_member) @srclib.append_member source: (file_code) @srclib.source)
(srclib_append_block member: (srclib_member) @srclib.append_member record: (_) @srclib.append_record)
(srclib_extract destination: (file_code) @srclib.destination)
(srclib_extract member: (srclib_member) @srclib.extract_member destination: (file_code) @srclib.member_destination)
(srclib_extract transliteration: (srclib_bcd) @srclib.transliteration)
(srclib_modify_block member: (srclib_member) @srclib.modified_member
  change: (srclib_change before: (integer) @srclib.insert_before))
(srclib_modify_block member: (srclib_member) @srclib.modified_member
  change: (srclib_change first: (integer) @srclib.replace_first last: (integer) @srclib.replace_last))
(srclib_end_marker) @srclib.end
