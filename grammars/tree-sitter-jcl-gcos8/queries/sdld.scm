(sdld_input_block header: (data_card) @sdld.header) @sdld.input
(sdld_input_block diversion: (sdld_allocate_record) @sdld.diversion)
(sdld_defaults_block start: (sdld_start_defaults) @sdld.defaults_start
  end: (sdld_end_defaults) @sdld.defaults_end) @sdld.defaults
(sdld_changes_block start: (sdld_start_changes) @sdld.changes_start
  end: (sdld_end_changes) @sdld.changes_end) @sdld.changes
(sdld_allocate_record file: (sdld_allocate_file kind: (_) @sdld.file_kind))
(sdld_allocate_record file: (sdld_allocate_file code: (sdld_file_code) @sdld.file_code))
(sdld_allocate_record path: (sdld_pathname path: (catalog_path) @sdld.path))
(sdld_allocate_record failure: (sdld_failure_policy) @sdld.allocate_failure)
(sdld_include_domain domain: (sdld_domain_name) @sdld.include)
(sdld_include_domain domain: (sdld_domain_name) @sdld.library_domain
  library: (sdld_domain_library code: (sdld_file_code) @sdld.library_code))
(sdld_include_domain failure: (sdld_failure_policy) @sdld.include_failure)
(sdld_exclude_domain domain: (sdld_domain_name) @sdld.exclude)
(sdld_continuation) @sdld.continuation
(sdld_patch_record address: (sdld_patch_address) @sdld.patch_address
  operation: (sdld_patch_operation) @sdld.patch_operation
  value: (sdld_patch_value) @sdld.patch_value domain: (sdld_domain_name) @sdld.patch_domain)
(sdld_patch_record comment: (sdld_fixed_comment) @sdld.patch_comment)
(sdld_domain_remark comment: (sdld_fixed_comment) @sdld.domain_remark
  domain: (sdld_domain_name) @sdld.remark_domain)
(sdld_assign_shared_name name: (sdld_shared_name) @sdld.shared_name)
(sdld_site_numeric_setting key: (sdld_site_key) @sdld.site_key value: (integer) @sdld.site_number)
(sdld_site_toggle_setting key: (sdld_site_key) @sdld.site_key value: (sdld_site_toggle) @sdld.site_toggle)
(sdld_site_path_setting key: (sdld_site_key) @sdld.site_key value: (catalog_path) @sdld.site_path)
(sdld_site_text_setting key: (sdld_site_key) @sdld.site_key value: (_) @sdld.site_text)
(sdld_site_device_setting key: (sdld_site_key) @sdld.site_key value: (sdld_site_device) @sdld.site_device)
(sdld_site_device_list_setting key: (sdld_site_key) @sdld.site_key device: (sdld_site_device) @sdld.site_device)
(sdld_site_removable_setting key: (sdld_site_key) @sdld.site_key
  device_type: (sdld_site_removable_type) @sdld.site_device_type pack: (sdld_site_pack_serial) @sdld.site_pack)
(sdld_site_statistics_setting domain: (sdld_site_statistics_domain) @sdld.site_domain
  level: (sdld_site_statistics_level) @sdld.site_level)
(sdld_site_statistics_setting enabled: (sdld_site_toggle) @sdld.site_enabled)
(sdld_site_statistics_setting print_zero: (sdld_site_toggle) @sdld.site_print_zero)
(sdld_site_checkpoint_setting key: (sdld_site_key) @sdld.site_key value: (sdld_site_checkpoint_mode) @sdld.site_checkpoint)
(sdld_site_collection_setting key: (sdld_site_key) @sdld.site_key value: (sdld_site_collection_mode) @sdld.site_collection)
(sdld_site_file_code_setting key: (sdld_site_key) @sdld.site_key value: (sdld_site_file_code) @sdld.site_report_file)
(sdld_site_report_code_setting key: (sdld_site_key) @sdld.site_key value: (sdld_site_report_code) @sdld.site_report_code)
(sdld_buffer_pool_block header: (copy_data_card) @sdld.bp_header
  terminator: (endcopy_card) @sdld.bp_end) @sdld.bp_block
(sdld_create_buffer_pool name: (sdld_buffer_pool_name) @sdld.bp_name
  size: (sdld_buffer_size amount: (integer) @sdld.bp_size))
(sdld_buffer_size unit: (sdld_buffer_size_unit) @sdld.bp_unit)
(sdld_buffer_pool_type value: (sdld_buffer_visibility) @sdld.bp_visibility)
(sdld_buffer_minimum count: (integer) @sdld.bp_min)
(sdld_buffer_maximum count: (integer) @sdld.bp_max)
(sdld_buffer_allocation when: (sdld_buffer_timing) @sdld.bp_timing)
(sdld_buffer_suppression entries: (integer) @sdld.bp_suppression)
(sdld_assign_private_file pool: (sdld_buffer_pool_name) @sdld.bp_private
  path: (sdld_buffer_path) @sdld.bp_path)
(sdld_assign_private_file buffers: (integer) @sdld.bp_file_count)
