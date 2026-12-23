(activity start: (lodlib_card) @slflib.owner
  card: (prmfl_card binding: (slflib_binding_prefix) path: (catalog_path) @slflib.binding_path) @slflib.binding)
(activity start: (lodlib_card) @slflib.owner
  input: (implicit_input_block record: [
    (slflib_gate path: (catalog_path) @slflib.gate)
    (slflib_primary path: (catalog_path) @slflib.primary)
    (slflib_secondary path: (catalog_path) @slflib.secondary)
    (slflib_getfs path: (catalog_path) @slflib.getfs file_code: (file_code)? @slflib.getfs_code)
    (slflib_search path: (catalog_path) @slflib.search file_code: (file_code)? @slflib.search_code)
    (slflib_clear format: (_)? @slflib.format)
    (slflib_stamp date: (slflib_stamp_date)? @slflib.date time: (slflib_stamp_time)? @slflib.time)
    (slflib_update)
    (slflib_table order: (slflib_table_order)? @slflib.table_order)
  ] @slflib.directive))
(slflib_clear format: (slflib_tplib_format) @slflib.tplib_format)
(slflib_clear format: (slflib_tp8lib_format) @slflib.tp8lib_format)
(slflib_table order: (slflib_table_order key: (slflib_name_order) @slflib.order_by_name))
(slflib_table order: (slflib_table_order key: (slflib_date_order) @slflib.order_by_date))
(slflib_table order: (slflib_table_order key: (slflib_location_order) @slflib.order_by_location))
[(slflib_append member: (slflib_member
   mask: (slflib_member_mask) @slflib.mask
   ignored_tail: (slflib_ignored_member_tail) @slflib.ignored_member_tail))
 (slflib_delete member: (slflib_member
   mask: (slflib_member_mask) @slflib.mask
   ignored_tail: (slflib_ignored_member_tail) @slflib.ignored_member_tail))
 (slflib_replace member: (slflib_member
   mask: (slflib_member_mask) @slflib.mask
   ignored_tail: (slflib_ignored_member_tail) @slflib.ignored_member_tail))]
(activity start: (lodlib_card) @slflib.owner
  input: (implicit_input_block record: (slflib_get file_code: (file_code) @slflib.get_file) @slflib.get))
(activity start: (lodlib_card) @slflib.owner
  input: (implicit_input_block record: [
    (slflib_append member: (slflib_member) @slflib.append_member)
    (slflib_delete member: (slflib_member) @slflib.delete_member)
    (slflib_replace member: (slflib_member) @slflib.replace_member)
    (slflib_table member: (slflib_member) @slflib.table_member)
  ] @slflib.member_directive))
(activity start: (lodlib_card) @slflib.owner
  input: (implicit_input_block record: (slflib_group id: (slflib_group_id) @slflib.group)))
(activity start: (lodlib_card) @slflib.group_owner
  input: (implicit_input_block
    record: (slflib_group id: (slflib_group_id) @slflib.group_id)
    .
    record: (slflib_primary path: (catalog_path) @slflib.group_primary)
    .
    record: (slflib_secondary path: (catalog_path) @slflib.group_secondary)))
(activity start: (lodlib_card) @slflib.owner
  input: (implicit_input_block record: (_ ignored_suffix: (vendor_ignored_suffix) @slflib.ignored_suffix)))
