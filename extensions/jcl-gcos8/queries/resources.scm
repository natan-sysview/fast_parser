(activity
  start: (_) @activity_resource.owner
  card: [(prmfl_card) (file_card) (sysout_card) (limits_card)] @activity_resource.card)

(activity
  start: (_) @allocation.activity
  card: (prmfl_card file_code: (_) @allocation.file_code
                    path: (catalog_path) @allocation.path)) @allocation.scope

(activity
  start: (_) @allocation.activity
  card: (prmfl_card file_code: (_) @allocation.file_code
                    legacy_path_without_organization: (catalog_path) @allocation.path)) @allocation.scope

(activity
  start: (_) @input.activity
  input: (data_block header: (data_card file_code: (_) @input.file_code) @input.record_header
                     record: [(data_record) (dot_u_file) (lodl_command) (ids_create_record) (qutu_init_record)
                              (qutu_print_record) (qutu_write_record) (qutd_dump_record)
                              (qutd_print_record) (qutd_combined_record) (qutd_eor_record)
                              (quti_initial_record) (quti_header_record)
                              (qutl_option_record) (qutp_selection) (qutc_option_record)
                              (q2util_initial_record)] @input.record)) @input.scope

(activity
  start: (_) @input.activity
  input: (data_block header: (data_card !file_code) @input.record_header
                     record: (data_record) @input.record)) @input.scope

(activity
  start: (_) @input.header_activity
  input: (data_block header: (data_card file_code: (_) @input.owned_code) @input.owned_header))

(activity start: (_) @input.explicit_istar_activity
  input: (data_block header: (data_card
    file_code: (file_code role: (istar_file_code) @input.explicit_istar)) @input.explicit_istar_header))
(activity start: (_) @input.dot_u_activity
  input: (data_block header: (data_card
    file_code: (file_code role: (dot_u_data_code) @input.dot_u_code)) @input.dot_u_header))
(activity start: (_) @input.omitted_code_activity
  input: (data_block header: (data_card !file_code) @input.omitted_code_header))

(activity
  start: (_) @ids.control_activity
  input: (data_block header: (data_card file_code: (ids_control_file_code) @ids.control_code)) @ids.control_block)

(data_block header: (data_card file_code: (ids_control_file_code))
  record: (ids_create_record file_code: (file_code) @ids.create_file) @ids.create)
(ids_create_record base_size: (ids_create_base_size pages: (_) @ids.base_pages))
(ids_create_record page_range: (ids_create_page_range first: (_) @ids.first_page last: (_) @ids.last_page))
(ids_create_record page_size: (ids_create_page_size words: (_) @ids.page_words))
(ids_create_record lines_per_page: (ids_create_lines_per_page lines: (_) @ids.page_lines))
(ids_create_record inventory: (ids_create_inventory percentage: (_) @ids.inventory_fill))
(ids_create_record inventory: (ids_create_inventory disabled: (_) @ids.inventory_disabled))
(ids_create_record continuation: (ids_create_continuation) @ids.create_continuation) @ids.continued_create

(activity start: (program_card target: (qutu_program_name) @qutu.program)
  input: (data_block record: [
    (qutu_init_record file_code: (_) @qutu.init_file)
    (qutu_print_record file_code: (_) @qutu.report_file)
    (qutu_write_record file_code: (_) @qutu.source destination: (_) @qutu.destination)
  ] @qutu.directive))
(qutu_page_range first: (_) @qutu.first_page last: (_) @qutu.last_page)
(qutu_print_record report: (qutu_report_kind) @qutu.report_kind)
(qutu_graph group_size: (_) @qutu.graph_group_size)
(qutu_report_types type: (_) @qutu.report_type)
(qutu_page_format words: (_) @qutu.page_words lines: (_) @qutu.page_lines)
(qutu_continuation) @qutu.continuation
(activity start: (program_card target: (qutd_program_name) @qutd.program)
  input: (data_block record: [(qutd_dump_record) (qutd_print_record)
                              (qutd_combined_record) (qutd_eor_record)] @qutd.directive))
(qutd_combined_record verb: (_) @qutd.combined_verb)
(qutd_page_range first: (_) @qutd.first_page last: (_) @qutd.last_page)
(qutd_report_flag name: (_) @qutd.report_kind)
(qutd_report_types type: (_) @qutd.report_type)
(qutd_continuation) @qutd.continuation
(activity start: (program_card target: (quti_program_name) @quti.program)
  input: [(quti_initial_record) (quti_header_record)] @quti.directive)
(activity start: (program_card target: (quti_program_name) @quti.program)
  input: (data_block header: (data_card) @quti.data_header
    record: [(quti_initial_record) (quti_header_record)] @quti.directive))
(quti_initial_record range: (quti_page_range first: (_) @quti.initial_first last: (_) @quti.initial_last))
(quti_header_record range: (quti_page_range first: (_) @quti.header_first last: (_) @quti.header_last))
(activity start: (program_card target: (qutl_program_name) @qutl.program)
  input: (data_block record: (qutl_option_record descriptor: (_) @qutl.descriptor) @qutl.directive))
(qutl_option_record function: (_) @qutl.function)
(qutl_page_range first: (_) @qutl.first_page last: (_) @qutl.last_page)
(qutl_option_record image: (_) @qutl.image)
(qutl_option_record rewind: (_) @qutl.rewind)
(qutl_option_record report: [(qutl_deleted_records) (qutl_empty_pages)] @qutl.report)
(qutl_job_filter number: (_) @qutl.job)
(qutl_activity_filter first: (_) @qutl.first_activity last: (_)? @qutl.last_activity)
(qutl_date_filter value: (_) @qutl.date)
(qutl_time_filter value: (_) @qutl.time)
(qutl_file_filter name: (_) @qutl.file)
(qutl_pages_filter number: (_) @qutl.selected_page)
(qutl_report_types type: (_) @qutl.report_type)
(qutl_continuation) @qutl.continuation
(activity start: (program_card target: (qutp_program_name) @qutp.program)
  input: [(qutp_selection) @qutp.selection
          (data_block record: (qutp_selection) @qutp.selection)])
(qutp_selection
  begin: (qutp_boundary activity: (_) @qutp.begin_activity job: (_) @qutp.begin_job)
  end: (qutp_boundary activity: (_) @qutp.end_activity job: (_) @qutp.end_job))
(qutp_selection image: (_) @qutp.header_image)
(qutp_selection filter: (qutp_range_record range: (qutp_image_range
  image: (_) @qutp.range_image first: (_) @qutp.first_page last: (_) @qutp.last_page)))
(activity start: (program_card target: (qutc_program_name) @qutc.program)
  input: (data_block record: (qutc_option_record mode: (_) @qutc.mode) @qutc.directive))
(qutc_page_range first: (_) @qutc.first_page last: (_) @qutc.last_page)
(qutc_maximum value: (_) @qutc.maximum)
(qutc_increment value: (_) @qutc.increment)
(qutc_control_field position: (_) @qutc.position length: (_) @qutc.length)
(qutc_fill records: (_) @qutc.fill_records)
(qutc_continuation) @qutc.continuation
(activity start: (program_card target: (qutj_program_name) @qutj.program)
  input: (qutj_system_record) @qutj.system)
(use_rid_card account: (account_reference user: (account_name) @ids.user))
(activity start: (program_card target: (qutu_program_name) @qutu.identity_program)
  card: [(use_rid_card account: (account_reference user: (account_name) @qutu.user))
         (userid_card account: (account_reference user: (account_name) @qutu.user))])

(activity
  start: (_) @input.header_activity
  input: (data_block header: (data_card !file_code) @input.owned_header))

(data_block header: (data_card file_code: (_) @input.header_code)) @input.block

(data_card option: (data_option (data_checksum) @input.checksum))
(data_card option: (data_option (data_sequence) @input.sequence))
(data_card encoding: (data_card_encoding kind: (_) @input.data_encoding))
(activity start: (_) @input.encoded_activity
  input: (data_block header: (data_card file_code: (_) @input.encoded_file
    encoding: (data_card_encoding kind: (_) @input.activity_encoding))))
(copy_data_card option: (data_option (data_checksum) @copy.checksum))
(copy_data_card option: (data_option (data_sequence) @copy.sequence))
(data_checksum kind: (data_checksum_enabled) @data.checksum_enabled)
(data_checksum kind: (data_checksum_disabled) @data.checksum_disabled)
(data_sequence kind: (data_seq_option) @data.seq)
(data_sequence kind: (data_nseq_option) @data.nseq)
(data_sequence kind: (data_ckseq_option) @data.ckseq)
(data_card option: (data_option (data_replacement character: (data_replacement_character) @input.substitute)))
(copy_data_card option: (data_option (data_replacement character: (data_replacement_character) @copy.substitute)))
(media_eof_card) @input.media_eof

(activity
  start: (_) @null_input.activity
  card: (null_data_card file_code: (file_code) @null_input.file_code)) @null_input.scope

(activity
  start: (_) @implicit.activity
  input: (implicit_input_block record: [(implicit_input_record) (sl_upd_table) (tsyst_tape_entry)] @implicit.record)) @implicit.scope

(activity start: (_) @input.saved_activity
  input: (data_block header: (data_card file_code: (file_code) @input.saved_code
    disposition: (data_disposition kind: (saved_data_marker) @input.save_marker))))

(activity
  start: (compile_card compiler: (_) @compiler.input_owner)
  input: (compiler_source_block record: (_) @compiler.source_record))
(activity
  start: (compile_card compiler: (_) @compiler.input_owner)
  source_inclusion: (submission_select_card target: (catalog_path) @compiler.included_path) @compiler.inclusion)
(activity
  start: (compile_card compiler: (_) @compiler.input_owner)
  card: (incode_card encoding: (_) @compiler.source_encoding)
  . input: (compiler_source_block) @compiler.encoded_source)

(copy_data_block
  header: (copy_data_card file_code: (file_code)? @copy.file_code
    disposition: (data_disposition)? @copy.disposition) @copy.header
  terminator: (endcopy_card file_code: (file_code)? @copy.closing_file_code) @copy.terminator) @copy.block
(copy_data_card option: (data_option (data_end_file_code) @copy.end_file_code_option))

(activity start: (_) @copy.activity input: (copy_data_block) @copy.activity_block)

(file_card file_code: (file_code) @temporary_file.code) @temporary_file
(activity start: (_) @temporary_file.activity
  card: (file_card file_code: (file_code) @temporary_file.activity_code))
(file_card file_code: (file_code) @temporary_file.unit_code
  logical_unit: (logical_unit identifier: (unit_identifier) @temporary_file.unit))
(file_card file_code: (file_code) @temporary_file.disposition_code
  logical_unit: (logical_unit disposition: (_) @temporary_file.disposition))
(file_card file_code: (file_code) @temporary_file.size_code
  allocation: (allocation size: (integer) @temporary_file.size))
(file_card file_code: (file_code) @temporary_file.link_count_code
  allocation: (allocation size: (integer links: (file_link_count) @temporary_file.link_count)))
(file_card file_code: (file_code) @temporary_file.unsized_code
  allocation: (allocation !size organization: (_) @temporary_file.unsized_organization))
(file_card file_code: (file_code) @temporary_file.device_code
  device_type: (file_device_type) @temporary_file.device_type)
(file_card file_code: (file_code) @temporary_file.creation_code
  creation: (catalog_creation path: (catalog_path) @temporary_file.creation_path))
(activity
  start: (_) @catalog.existing_activity
  card: (file_card file_code: (file_code) @catalog.activity_existing_code
    existing: (catalog_existing path: (catalog_path) @catalog.activity_existing_path)))
(file_card file_code: (file_code) @temporary_file.unit_code
  logical_unit: (file_extended_unit identifier: (unit_identifier) @temporary_file.unit))
(file_card file_code: (file_code) @temporary_file.disposition_code
  logical_unit: (file_extended_unit disposition: (_) @temporary_file.disposition))
(file_card file_code: (file_code) @temporary_file.abort_code
  logical_unit: (file_extended_unit on_abort: (_) @temporary_file.abort_disposition))
(file_card file_code: (file_code) @temporary_file.reserved_code
  device: (file_reserved_device name: (reserved_device_name) @temporary_file.reserved_device))
(file_card file_code: (file_code) @temporary_file.disposition_code
  device: (file_reserved_device disposition: (_) @temporary_file.disposition))
(file_card file_code: (file_code) @temporary_file.abort_code
  device: (file_reserved_device on_abort: (_) @temporary_file.abort_disposition))
(sysout_card file_code: (file_code) @output.code destination: (_) @output.destination)
(sysout_card file_code: (file_code) @output.code destination: (origin_output_destination) @output.origin)
(sysout_card file_code: (file_code) @output.code destination: (named_output_destination) @output.named_destination)
(sysout_card file_code: (file_code) @output.code destination: (global_reference) @output.destination_variable)
(sysout_card file_code: (file_code) @output.code option_3: (sysout_option_3) @output.option_3)
(sysout_card file_code: (file_code) @output.code option_4: (sysout_option_4) @output.option_4)
(activity start: (_) @output.activity
  card: (sysout_card file_code: (file_code) @output.activity_file option_4: (sysout_option_4) @output.activity_option_4))
(sysout_assignment name: (word) @output.option_name value: (_) @output.option_value)
(activity start: (_) @limits.activity card: (limits_card) @limits.card)
(job header: (ident_card) @limits.job_header job_limit: (limits_card) @limits.job_card)
(spawned_job header: (ident_card) @limits.job_header job_limit: (limits_card) @limits.job_card)
(activity start: (_) @resource.activity card: (resource_card) @resource.card)
(resource_virtual_space size: (_) @resource.virtual_space)
(resource_real_space size: (_) @resource.real_space)
(resource_cssize size: (_) @resource.cssize)
(activity start: (_) @workstation.activity card: (workstation_card
  name: (_) @workstation.name mode: (_) @workstation.mode qualifier: (_) @workstation.qualifier))
(workstation_card name: (template_parameter) @workstation.name_parameter
  mode: (workstation_perm) @workstation.parameter_mode
  qualifier: [(integer) (workstation_sized_qualifier)] @workstation.parameter_qualifier)
(workstation_card name: (_) @workstation.sized_name
  qualifier: (workstation_sized_qualifier count: (integer) @workstation.qualifier_count
    unit: (workstation_k_unit) @workstation.qualifier_unit))
(limits_card cpu_time: (_) @limits.cpu_time)
(limits_card initial_memory: (_) @limits.initial_memory)
(limits_card loader_storage: (quantity) @limits.shared_loader_storage)
(limits_card loader_storage: (additional_loader_storage
  requested: (quantity) @limits.additional_loader_storage))
(limits_card output_lines: (_) @limits.output_lines)
(limits_card io_time: (_) @limits.io_time)
(limits_card final_memory: (_) @limits.final_memory)
(limits_card cpu_time: (quantity value: (integer centihours: (limit_cpu_centihour_count) @limits.cpu_centihours)))
(limits_card initial_memory: (quantity unit: (quantity_unit kind: (limit_machine_word_block_unit) @limits.initial_memory_word_blocks)))
(limits_card output_lines: (quantity value: (integer count: (limit_output_line_count) @limits.output_line_count)))
(limits_card output_lines: (quantity unit: (quantity_unit kind: (limit_output_line_block_unit) @limits.output_line_blocks)))
(ascii_input_block header: (_) @media.ascii_start terminator: (_) @media.ascii_end)
(ascii_input_block record: (_) @media.ascii_record)
(activity start: (_) @media.direct_owner input: (ascii_input_block) @media.direct_ascii_block)
(activity start: (_) @media.data_owner
  input: (data_block header: (data_card file_code: (_) @media.data_code)
    media: (ascii_input_block) @media.data_ascii_block))
(prmfl_card file_code: (_) @permit.file access: (access_mode permission: (read_permission) @permit.read))
(prmfl_card file_code: (_) @permit.file access: (access_mode permission: (write_permission) @permit.write))
(prmfl_card file_code: (_) @permit.file access: (access_mode permission: (recovery_permission) @permit.recovery))
(prmfl_card file_code: (_) @permit.file access: (access_mode permission: (query_permission) @permit.query))
(prmfl_card file_code: (_) @permit.file access: (access_mode permission: (append_permission) @permit.append))
(prmfl_card file_code: (_) @permit.file access: (access_mode permission: (private_permission) @permit.private))
(prmfl_card file_code: (_) @permit.file access: (access_mode permission: (execute_permission) @permit.execute))
(prmfl_card file_code: (_) @permit.file access: (access_mode sharing: (concurrent_access) @permit.concurrent))
(prmfl_card file_code: (_) @permit.file access: (access_mode additional_permission: (_) @permit.additional))
(prmfl_card file_code: (_) @permit.file access: (access_mode additional_permission: (read_permission) @permit.additional_read))
(prmfl_card file_code: (_) @permit.file access: (access_mode additional_permission: (write_permission) @permit.additional_write))
(prmfl_card file_code: (_) @permit.file access: (access_mode additional_permission: (recovery_permission) @permit.additional_recovery))
(prmfl_card file_code: (_) @permanent_file.code organization: (_) @permanent_file.organization)
(prmfl_card file_code: (file_code role: (prmfl_dot_file_code) @permanent_file.dot_code))
(prmfl_card file_code: (_) @permanent_file.option_code
  trailing_option: (prmfl_trailing_option) @permanent_file.trailing_option)
(prmfl_card file_code: (_) @permanent_file.unit_code
  logical_unit: (logical_unit identifier: (unit_identifier) @permanent_file.unit))
(prmfl_card file_code: (_) @permanent_file.disposition_code
  logical_unit: (logical_unit disposition: (_) @permanent_file.disposition))
(prmfl_card file_code: (_) @permanent_file.abort_code
  logical_unit: (logical_unit on_abort: (_) @permanent_file.abort_disposition))
(prmfl_card file_code: (_) @permanent_file.sequential_code
  organization: (linked_organization kind: (permanent_sequential_organization) @permanent_file.sequential))
(prmfl_card file_code: (_) @permanent_file.unverified_organization_code
  organization: (file_organization kind: (unverified_prmfl_organization) @permanent_file.unverified_organization))
(prmfl_card file_code: (file_code role: (ids_schema_file_code) @ids_schema.code))
(prmfl_card file_code: (file_code role: (ids_schema_file_code) @ids_schema.access_code)
  access: (access_mode) @ids_schema.access)
(prmfl_card file_code: (file_code role: (ids_schema_file_code) @ids_schema.path_code)
  (catalog_path) @ids_schema.path)
(file_card file_code: (_) @temporary_file.allocation_code
  allocation: (allocation organization: (_) @temporary_file.organization))
(logical_unit identifier: (_) @unit.identifier disposition: (_) @unit.disposition)
(logical_unit identifier: (_) @unit.saved_identifier disposition: (save_disposition))
(logical_unit identifier: (_) @unit.released_identifier disposition: (release_disposition))
(catalog_path root: (catalog_root_marker) @path.implicit_root) @path.root_scope
(catalog_path !root
  . part: (path_component name: (path_name) @path.catalog_name)
  part: (path_component)) @path.catalog_scope
(catalog_path (path_component name: (path_name) @path.leaf_name) .) @path.leaf_scope
(catalog_path (path_component name: (path_name) @path.literal_component)) @path.component_scope
(catalog_path !root
  . part: (path_component variable: (_) @path.catalog_variable)
  part: (path_component))
(catalog_path (path_component variable: (_) @path.leaf_variable) .)
(catalog_path !root
  . part: (path_component parameter: (template_parameter name: (_) @path.catalog_parameter))
  part: (path_component))
(catalog_path (path_component parameter: (template_parameter name: (_) @path.leaf_parameter)) .)

(prmfl_card (catalog_path (path_component name: (path_name) @allocation.path_part)))
(prmfl_card file_code: (template_parameter name: (template_parameter_name) @allocation.file_parameter))
(path_component parameter: (template_parameter name: (template_parameter_name) @path.parameter))
