(activity start: (filsys_card) @filsys.activity
  input: (filsys_position_catalog catalog: (catalog_path) @filsys.catalog))
(activity start: (filsys_card) @filsys.activity
  input: (filsys_rename_file file: (_) @filsys.rename_from
    rename: (filsys_new_name name: (_) @filsys.rename_to)))
(activity start: (filsys_card) @filsys.modify_activity
  input: (filsys_modify_file file: (catalog_path) @filsys.modify_target))
(filsys_modify_file file: (catalog_path) @filsys.modify_target
  access: (filsys_access_mode mode: (_) @filsys.access_mode))
(filsys_modify_file file: (catalog_path) @filsys.modify_target
  abort: (filsys_abort_policy policy: (_) @filsys.abort_policy))
(filsys_modify_file file: (catalog_path) @filsys.modify_target
  page_size: (filsys_page_size value: (integer) @filsys.page_size))
(filsys_ignore_errors target: (filsys_error_target) @filsys.ignore_target)
(filsys_userid account: (account_reference user: (_) @filsys.user))
(filsys_userid user_template: (template_parameter name: (_) @filsys.user_template))
(activity start: (filsys_card) @filsys.activity
  input: (filsys_restore source: (_) @filsys.restore_source))
(filsys_restore source: (_) @filsys.restore_source
  option: (filsys_new_name name: (_) @filsys.restore_name))
(filsys_restore source: (_) @filsys.restore_source
  option: (filsys_reset attribute: (_) @filsys.restore_reset))
(filsys_restore source: (filsys_qualified_restore_source
  catalog: (filsys_file_name) @filsys.restore_catalog
  name: (filsys_file_name) @filsys.restore_file) @filsys.restore_source)
(activity start: (filsys_card) @filsys.activity
  input: (filsys_list_catalog catalog: (catalog_path) @filsys.list_catalog))
(filsys_clist_catalog catalog: (catalog_path (path_component name: (path_name) @filsys.clist_component)))
(activity start: (filsys_card) @filsys.purge_activity
  input: (filsys_purge_file file: (catalog_path
    (path_component name: (path_name) @filsys.purge_component))))
(activity start: (filsys_card) @filsys.master_transfer_activity
  input: (filsys_master_transfer
    operation: (_) @filsys.master_transfer_operation
    listing: (filsys_master_listing request: (_) @filsys.master_transfer_listing)))
(activity start: (filsys_card) @filsys.master_activity
  input: (filsys_master_transfer operation: (_) @filsys.master_operation) @filsys.master_record)
(filsys_master_transfer operation: (_) @filsys.master_operation
  include: (filsys_master_include user: (filsys_file_name) @filsys.master_included_user))
(filsys_master_transfer operation: (_) @filsys.master_operation
  exclude: (filsys_master_exclude user: (filsys_file_name) @filsys.master_excluded_user))
(filsys_master_transfer operation: (_) @filsys.master_operation
  range: (filsys_master_catalog_range
    first: (filsys_catalog_segment) @filsys.master_range_first
    last: (filsys_catalog_segment) @filsys.master_range_last))
(filsys_master_transfer operation: (_) @filsys.master_operation
  since: (filsys_master_since date: (_) @filsys.master_since_date
    time: (_)? @filsys.master_since_time))
(filsys_master_transfer incremental: (filsys_master_incremental) @filsys.master_incremental)
(filsys_master_devices name: (filsys_master_device_name) @filsys.master_device)
(filsys_master_devices only: (filsys_master_device_only) @filsys.master_device_only)
(filsys_master_pack type: (filsys_master_pack_type) @filsys.master_pack_type
  serial: (filsys_master_pack_serial) @filsys.master_pack_serial)
(filsys_master_volume_set name: (filsys_file_name) @filsys.master_volume_set)
(filsys_master_reset request: (_) @filsys.master_reset)
(filsys_master_reset name: (filsys_master_device_name) @filsys.master_reset_device)
(filsys_master_verify request: (_) @filsys.master_verify)
(filsys_master_transfer restore_lock: (filsys_master_restore_lock) @filsys.master_restore_lock)
(filsys_master_transfer multiuser: (filsys_master_multiuser) @filsys.master_multiuser)
(filsys_master_transfer busy: (filsys_master_busy) @filsys.master_busy)
(filsys_master_rename mapping: (_ from: (_) @filsys.master_rename_from) @filsys.master_rename_mapping)
(filsys_master_rename mapping: (_ to: (_) @filsys.master_rename_to) @filsys.master_rename_mapping)
(activity start: (filsys_card) @filsys.activity
  input: (filsys_create_file file: (catalog_path) @filsys.create_file))
(filsys_create_file operation: (filsys_fc_operation) @filsys.fc
  file: (catalog_path) @filsys.fc_file)
(filsys_create_file operation: (filsys_fc_operation)
  file: (catalog_path) @filsys.fc_file permission: (filsys_fc_read) @filsys.fc_read)
(filsys_create_file operation: (filsys_fc_operation)
  file: (catalog_path) @filsys.fc_file
  permission: (filsys_fc_write user: (_) @filsys.fc_write_user))
(filsys_create_file operation: (filsys_fc_operation)
  file: (catalog_path) @filsys.fc_file mode: (filsys_file_mode value: (_) @filsys.fc_mode))
(filsys_create_file operation: (filsys_fc_operation)
  file: (catalog_path) @filsys.fc_file access: (filsys_access_mode mode: (_) @filsys.fc_access))
(filsys_create_file operation: (filsys_fc_operation)
  file: (catalog_path) @filsys.fc_file page_size: (filsys_page_size value: (integer) @filsys.fc_page_size))
(filsys_create_file operation: (filsys_fc_operation)
  file: (catalog_path) @filsys.fc_file incrsave: (filsys_fc_incrsave value: (_) @filsys.fc_incrsave))
(filsys_create_file operation: (filsys_fc_operation)
  file: (catalog_path) @filsys.fc_file device: (filsys_fc_device
    type: (_) @filsys.fc_device_type identifier: (_) @filsys.fc_device_id))
(filsys_create_file operation: (filsys_fc_operation)
  file: (catalog_path) @filsys.fc_file device: (filsys_fc_device
    density: (tape_density request: (_) @filsys.fc_density)))
(filsys_create_file operation: (filsys_fc_operation)
  file: (catalog_path) @filsys.fc_file
  size: (filsys_file_size first: (integer) @filsys.fc_size_first second: (integer) @filsys.fc_size_second))
(filsys_create_file operation: (filsys_fc_operation)
  file: (catalog_path) @filsys.fc_file continuation: (filsys_fc_continuation) @filsys.fc_continuation)
(filsys_create_file file: (catalog_path) @filsys.create_file
  allocation: (filsys_llinks initial: (integer) @filsys.initial_llinks))
(filsys_create_file file: (catalog_path) @filsys.create_file
  allocation: (filsys_llinks maximum: (_) @filsys.maximum_llinks))
(filsys_create_file file: (catalog_path) @filsys.sized_file
  mode: (filsys_file_mode value: (filsys_mode_name) @filsys.file_mode)
  size: (filsys_file_size first: (integer) @filsys.size_first second: (integer) @filsys.size_second))
(filsys_mode_name kind: (filsys_sequential_mode) @filsys.sequential_mode)
(filsys_mode_name kind: (filsys_random_mode) @filsys.random_mode)
(filsys_mode_name kind: (filsys_unverified_mode) @filsys.unverified_mode)
(activity start: (filsys_card) @filsys.activity
  input: (filsys_create_ids_file file: (catalog_path) @filsys.ids_file))
(filsys_create_ids_file file: (catalog_path) @filsys.ids_file
  capacity: (filsys_ids_base_size pages: (integer) @filsys.ids_base_pages))
(filsys_create_ids_file file: (catalog_path) @filsys.ids_file
  range: (filsys_ids_page_range first: (integer) @filsys.ids_first_page last: (integer) @filsys.ids_last_page))
(filsys_ids_page_size words: (integer) @filsys.ids_page_words)
(filsys_ids_lines_per_page lines: (integer) @filsys.ids_lines_per_page)
(filsys_ids_inventory percentage: (integer) @filsys.ids_inventory_percent)
(filsys_ids_inventory policy: (filsys_ids_no_inventory) @filsys.ids_inventory_disabled)
(filsys_ids_link_allocation initial: (integer) @filsys.ids_initial_links)
(filsys_ids_link_allocation maximum: (_) @filsys.ids_maximum_links)
(filsys_create_ids_file allocation: (filsys_llinks initial: (integer) @filsys.ids_initial_llinks))
(filsys_create_ids_file allocation: (filsys_llinks maximum: (_) @filsys.ids_maximum_llinks))
(filsys_ids_storage_mode organization: (_) @filsys.ids_organization)
(filsys_ids_device name: (_) @filsys.ids_device)
(activity start: (filsys_card) @filsys.activity
  input: (filsys_create_master target: (filsys_master_target user: (_) @filsys.master_user)))
(filsys_create_master target: (filsys_master_target user: (_) @filsys.master_user qualifier: (_) @filsys.master_qualifier))
(filsys_create_master target: (filsys_master_target user: (_) @filsys.master_user)
  size: (filsys_master_size value: (integer) @filsys.master_size))
(filsys_create_catalog catalog: (catalog_path
  (path_component name: (path_name) @filsys.created_catalog_component)))
(activity start: (filsys_card) @filsys.cc_activity
  input: (filsys_create_catalog operation: (filsys_cc_operation) @filsys.cc
    catalog: (catalog_path) @filsys.cc_catalog))
(filsys_create_catalog operation: (filsys_cc_operation)
  catalog: (catalog_path) @filsys.cc_catalog flag: (filsys_cc_r_flag) @filsys.cc_flag)
(activity start: (filsys_card) @filsys.cf_activity
  input: (filsys_create_file operation: (filsys_cf_operation) @filsys.cf
    file: (catalog_path) @filsys.cf_file))
(filsys_create_file operation: (filsys_cf_operation)
  file: (catalog_path) @filsys.cf_file blocks: (filsys_cf_blocks
    keyword: (_) @filsys.cf_blocks_keyword first: (integer) @filsys.cf_blocks_first
    second: (integer) @filsys.cf_blocks_second))
(filsys_create_file operation: (filsys_cf_operation)
  file: (catalog_path) @filsys.cf_file mode: (filsys_cf_mode value: (_) @filsys.cf_mode))
(filsys_card dump: (filsys_dump policy: (_) @filsys.dump_policy))
(filsys_card restart: (filsys_restart policy: (_) @filsys.restart_policy))
(activity
  start: (filsys_card dump: (filsys_dump policy: (service_full_dump) @filsys.privileged_dump))
  card: (privity_card) @filsys.privity)
