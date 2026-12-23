(startup_spn_replacement
  source: (startup_spn_path master_catalog: (startup_spn_name) @startup.old_master
    entry: (startup_spn_name)? @startup.old_entry)
  destination: (startup_spn_path master_catalog: (startup_spn_name) @startup.new_master
    entry: (startup_spn_name)? @startup.new_entry))

(startup_info_reference_card
  parameter: (startup_info_unverified_parameter) @startup.unverified_parameter)

(startup_info_unverified_setting
  parameter: (startup_info_unverified_parameter) @startup.unverified_parameter)

(startup_sieve_limit
  hours: (startup_sieve_hours) @startup.sieve_hours
  hundredths: (startup_sieve_hundredths) @startup.sieve_hundredths)

(startup_master_catalog_duplicate
  device: (startup_mass_storage_device) @startup.master_catalog_duplicate_device)

(startup_sysout_sieve_limit record_limit: (integer) @startup.sysout_records)
(startup_system_map_policy policy: (startup_omit_system_map) @startup.system_map_omission)
(startup_tape_density_override profile: (startup_tape_density_profile) @startup.density_profile)
(startup_tape_density_override profile: (startup_tape_density_profile density: (_) @startup.profile_density) @startup.density_scope)
(startup_time_zone zone: (startup_time_zone_identifier) @startup.time_zone)
(startup_omit_deckfile_map) @startup.deckfile_map_omission
(startup_niast scope: (_) @startup.niast_scope) @startup.niast_setting
(startup_niast scope: (_) @startup.niast_buffer_scope buffers: (integer) @startup.niast_buffers)
(startup_ssa_overlay_cache pages: (startup_ssa_page_count) @startup.ssa_cache_pages)
(startup_file_statistics) @startup.file_statistics
(startup_network_processors count: (startup_network_processor_count) @startup.network_processor_count)
(startup_tape_management) @startup.tape_management
(startup_geot_trace) @startup.geot_trace
(startup_geot_trace mask: (startup_geot_trace_mask) @startup.geot_mask)
(startup_hex_floating_point mode: (_) @startup.hex_mode)
(startup_memory_sieve_limit blocks: (integer) @startup.memory_blocks)
(startup_file_migration) @startup.file_migration
(startup_mixed_peripherals) @startup.mixed_peripherals
(startup_resident_module module: (startup_resident_module_name) @startup.resident_module)
(startup_no_sysout_seek_validation) @startup.no_sysout_seek_validation
(startup_no_sysout_trace) @startup.no_sysout_trace
(startup_password_expiration days: (integer) @startup.password_days)
(startup_processor_extension) @startup.processor_extension
(startup_process_limit processes: (integer) @startup.process_limit)
(startup_workspace_page_table words: (integer) @startup.workspace_page_table_words)
(startup_pshwsn_setting value: (integer) @startup.pshwsn_value)
(startup_patch_limit patches: (integer) @startup.patch_limit)
(startup_reserved_stations mode: (_) @startup.station_reservation_mode)
(startup_reserved_stations mode: (_) @startup.station_mode
  station: (startup_reserved_station_id) @startup.reserved_station)
(startup_settings_card (continuation_marker) @startup.continuation)
(startup_acall target: (_) @startup.acall_target)
(startup_acall target: (startup_acall_processor_number) @startup.acall_processor)
(startup_acall_time_sharing_copy copy: (startup_acall_copy_number) @startup.acall_copy)
(startup_ascii_printer) @startup.ascii_printer
(startup_duplicate_file_catalogs) @startup.duplicate_file_catalogs
(startup_catalog_fence link: (startup_catalog_fence_link) @startup.catalog_fence_link)
(startup_catalog_cache buffers: (startup_catalog_cache_buffers) @startup.catalog_cache_buffers)
(startup_module_checksum) @startup.module_checksum
(startup_cleanpoint) @startup.cleanpoint
(startup_disk_word_accounting) @startup.disk_word_accounting
(startup_default_tape_densities high: (startup_default_tape_density) @startup.tape_density_high
  low: (startup_default_tape_density) @startup.tape_density_low)
(startup_dpse) @startup.dpse
(startup_password_encryption) @startup.password_encryption
(startup_tds_extended_memory segments: (startup_auxiliary_segment_count) @startup.tds_segments
  pages: (integer) @startup.tds_pages)
(startup_fast_boot) @startup.fast_boot
(startup_fms_catalog_threshold percent: (startup_fms_catalog_percent) @startup.fms_catalog_percent)
(startup_fms_descriptor_threshold descriptors: (startup_fms_descriptor_count) @startup.fms_descriptors)
(startup_fms_space_threshold percent: (startup_fms_space_percent) @startup.fms_space_percent)
(startup_release_offline_storage) @startup.release_offline_storage
(startup_release_offline_printers) @startup.release_offline_printers
(startup_rollcall printer: (startup_rollcall_printer) @startup.rollcall_printer)
(startup_save_dump option: (_) @startup.save_dump_option)
(startup_save_dump (continuation_marker) @startup.continuation)
(startup_scf_purge_to_disk) @startup.scf_purge_to_disk
(startup_save_job_input) @startup.save_job_input
(startup_collection_pages additional_pages: (startup_collection_page_count) @startup.collection_additional_pages)
(startup_slave_segment_limit blocks: (integer) @startup.slave_segment_blocks)
(startup_temporary_link_limit links: (integer) @startup.temporary_links)
(startup_activity_tape_limit files: (integer) @startup.activity_tape_files)
(startup_interrupt_policy target: (_) @startup.interrupt_target)
(startup_free_chain_threshold pages: (integer) @startup.free_chain_pages)
(startup_shared_window_minimum ticks: (integer) @startup.shared_window_minimum_ticks)
(startup_process_window_maximum ticks: (integer) @startup.process_window_maximum_ticks)
(startup_shared_window_maximum ticks: (integer) @startup.shared_window_maximum_ticks)
(startup_process_window_faults faults: (integer) @startup.process_window_faults)
(startup_shared_window_faults faults: (integer) @startup.shared_window_faults)
(startup_limit_prompt) @startup.limit_prompt
(startup_output_page lines: (startup_output_line_count) @startup.output_page_lines)
(startup_common_logon) @startup.common_logon
(startup_time_sharing_copies copies: (startup_time_sharing_copy_count) @startup.time_sharing_copies)
(startup_ts8) @startup.ts8
(startup_user_dump option: (_) @startup.user_dump_option)
(startup_user_dump (continuation_marker) @startup.continuation)
(startup_virtual_patch_storage words: (integer) @startup.virtual_patch_words)
(startup_no_print) @startup.no_startup_print
(startup_no_punch) @startup.no_local_punch
(startup_no_ascii_compression) @startup.no_ascii_compression
(startup_no_bcd_compression) @startup.no_bcd_compression
(startup_wsr2_size reserved_size: (integer) @startup.wsr2_reserved
  backing_percent: (startup_backing_store_percent) @startup.wsr2_backing_percent)
(startup_wsr3_size megawords: (integer) @startup.wsr3_megawords)
(startup_wsr3_size megawords: (integer) @startup.wsr3_explicit_size
  backing_percent: (startup_backing_store_percent) @startup.wsr3_backing_percent)
(startup_tss_extended_memory segments: (startup_auxiliary_segment_count) @startup.tss_segments
  pages: (integer) @startup.tss_pages)
(startup_tss_extended_memory workspace_literal: (integer) @startup.tss_workspace_literal)
(startup_tape_label_owner owner_id: (startup_tape_label_owner_id) @startup.tape_label_owner_id)
(startup_backdoor_information_size size: (integer) @startup.backdoor_information_size)
(startup_blink_release_threshold threshold: (integer) @startup.blink_release_threshold)
(startup_output_special_segment_size size: (integer) @startup.output_special_segment_size)
(startup_output_table_segment_size size: (integer) @startup.output_table_segment_size)

(startup_autold_card device: (startup_mass_storage_device) @startup.autoload_device)
(startup_autold_card llinks: (integer) @startup.autoload_llinks)
(startup_deckfil_card name: (startup_deckfile_name) @startup.deckfile_name
  llinks: (integer) @startup.deckfile_llinks)
(startup_deckfil_card overwrite: (startup_deckfile_overwrite) @startup.deckfile_overwrite)
(startup_filcrea_card kind: (startup_fast_boot_file) @startup.create_file_kind
  name: (startup_reload_filename) @startup.reload_file_name)
(startup_filcrea_card device: (startup_mass_storage_device) @startup.reload_file_device
  name: (startup_reload_filename) @startup.reload_on_device_name)
(startup_gcosfil_card device: (startup_mass_storage_device) @startup.system_file_device)
(startup_dup_card primary: (startup_mass_storage_device) @startup.mirror_primary
  secondary: (startup_mirrored_device
    controller: (startup_controller_address kind: (startup_controller_kind) @startup.mirror_controller_kind
      number: (startup_controller_number) @startup.mirror_controller_number)
    channel: (startup_channel_address kind: (startup_channel_kind) @startup.mirror_channel_kind
      number: (integer) @startup.mirror_channel_number)
    unit: (startup_unit_address number: (integer) @startup.mirror_unit)))
(startup_mirrored_device unit: (startup_unit_address subunit: (integer) @startup.mirror_subunit))

(startup_section header: (startup_section_header kind: (_) @startup.section_kind)
  terminator: (startup_section_end marker: (media_eof_card) @startup.section_end)) @startup.section
(startup_deck end: (startup_deck_end marker: (media_eof_card) @startup.deck_end)) @startup.terminated_deck
(startup_section_end ignored_comment: (comment_text) @startup.ignored_section_end_comment)
(startup_deck_end ignored_comment: (comment_text) @startup.ignored_deck_end_comment)
(startup_octal_patch address: (startup_patch_address) @startup.patch_address) @startup.octal_patch
(startup_octal_patch word: (startup_patch_word) @startup.patch_word)
(startup_octal_patch comment: (startup_patch_comment) @startup.patch_comment)
(startup_octal_patch module: (startup_patch_module) @startup.patch_module)
(startup_patch_module name: (startup_patch_catalog_name) @startup.patch_catalog)
(startup_patch_module name: (startup_patch_gecall_name) @startup.patch_gecall)
(startup_patch_module name: (startup_patch_unverified_catalog_name) @startup.patch_unverified_name)
(startup_load_group header: (_) @startup.load_group_header) @startup.load_group
(startup_load_group header: (_) @startup.load_group_header
  module: (startup_load_module header: (object_card) @startup.load_object)) @startup.load_binding
(startup_load_module header: (object_card) @startup.load_object
  correction: (startup_octal_patch address: (startup_patch_address) @startup.load_patch_address)
  terminator: (dkend_card) @startup.load_dkend)
(startup_mpcb_deck
  header: (startup_mpcb_object_card remark: (startup_mpcb_remark) @startup.mpcb_remark
    kind: (startup_mpcb_kind) @startup.mpcb_kind marker: (startup_mpcb_marker) @startup.mpcb_marker
    date: (object_assembly_date) @startup.mpcb_header_date
    sequence: (startup_mpcb_sequence) @startup.mpcb_first_sequence)
  terminator: (startup_mpcb_dkend_card time: (startup_mpcb_time) @startup.mpcb_time
    date: (object_assembly_date) @startup.mpcb_end_date
    sequence: (startup_mpcb_sequence) @startup.mpcb_last_sequence))
(startup_mpcb_deck correction: (startup_octal_patch address: (startup_patch_address) @startup.mpcb_patch_address))
(startup_console_card controller: (startup_controller_address) @startup.console_controller
  channel: (startup_channel_address) @startup.console_channel
  assignment: (startup_console_assignment model: (_) @startup.console_model)) @startup.console_card
(startup_console_assignment operator: (startup_operator_console_name) @startup.console_operator)
(startup_console_assignment video: (startup_video_console_name) @startup.console_video)
(startup_console_assignment remote: (startup_remote_console_name) @startup.console_remote)
(startup_mca_card controller: (startup_controller_address) @startup.mca_controller
  channel: (startup_channel_address) @startup.mca_channel) @startup.mca_card
(startup_mca_card device: (startup_mca_device) @startup.mca_device)
(startup_mca_card dedicated: (startup_mca_dedicated) @startup.mca_dedicated)
(startup_mca_card release: (startup_mca_release) @startup.mca_release)
(startup_disk_subsystem_card
  controller: (startup_controller_address) @startup.disk_controller
  channel: (startup_channel_address) @startup.disk_channel
  model: (startup_disk_model) @startup.disk_default_model
  declared_units: (startup_disk_unit_count count: (integer) @startup.disk_declared_units))
(startup_disk_subsystem_card sequence: (startup_disk_nonseq) @startup.disk_nonseq)
(startup_disk_unit address: (startup_unit_address) @startup.disk_address name: (_) @startup.disk_name) @startup.disk_unit
(startup_disk_unit name: (_) @startup.disk_name model: (startup_disk_model) @startup.disk_model_override)
(startup_disk_unit model: (startup_disk_model) @startup.disk_model_override name: (_) @startup.disk_name)
(startup_disk_unit name: (_) @startup.disk_name pack_label: (startup_disk_pack_label label: (startup_disk_label) @startup.disk_label))
(startup_disk_unit name: (_) @startup.disk_name allocation_unit: (startup_disk_allocation_unit llinks: (integer) @startup.disk_llinks))
(startup_disk_unit name: (_) @startup.disk_name removable: (startup_disk_removable) @startup.disk_removable)
(startup_disk_unit name: (_) @startup.disk_name dedicated: (startup_disk_dedicated) @startup.disk_dedicated)
(startup_disk_unit name: (_) @startup.disk_name no_fms: (startup_disk_no_fms) @startup.disk_no_fms)
(startup_disk_unit name: (_) @startup.disk_name release: (startup_disk_release) @startup.disk_release)
(startup_tape_subsystem_card
  controller: (startup_controller_address) @startup.tape_controller
  channel: (startup_channel_address) @startup.tape_channel
  model: (startup_tape_subsystem_model family: (startup_tape_family) @startup.tape_family
    tracks: (startup_tape_track_count) @startup.tape_default_tracks)
  default_density: (startup_tape_density_profile) @startup.tape_default_density
  declared_units: (startup_tape_unit_count count: (integer) @startup.tape_declared_units))
(startup_tape_subsystem_card sequence: (startup_tape_nonseq) @startup.tape_nonseq)
(startup_tape_subsystem_card subsystem_marker: (startup_tape_s2000) @startup.tape_subsystem_marker)
(startup_configured_tape_unit address: (startup_tape_unit_address number: (integer) @startup.tape_unit_number)
  name: (startup_tape_unit_name) @startup.tape_unit_name)
(startup_configured_tape_unit name: (startup_tape_unit_name) @startup.tape_unit_name
  exception: (startup_tape_exception density: (startup_tape_exception_density) @startup.tape_exception_density
    tracks: (startup_tape_track_count) @startup.tape_exception_tracks))
(startup_configured_tape_unit exception: (startup_tape_exception
    density: (startup_tape_exception_density) @startup.tape_exception_density
    tracks: (startup_tape_track_count) @startup.tape_exception_tracks)
  name: (startup_tape_unit_name) @startup.tape_unit_name)
(startup_configured_tape_unit name: (startup_tape_unit_name) @startup.tape_unit_name
  class: (startup_tape_allocation_class code: (startup_tape_class_code) @startup.tape_class))
(startup_configured_tape_unit name: (startup_tape_unit_name) @startup.tape_unit_name
  reserved: (startup_tape_reserved) @startup.tape_reserved)
(startup_configured_tape_unit name: (startup_tape_unit_name) @startup.tape_unit_name
  dedicated: (startup_tape_dedicated) @startup.tape_dedicated)
(startup_configured_tape_unit name: (startup_tape_unit_name) @startup.tape_unit_name
  release: (startup_tape_release) @startup.tape_release)
(startup_printer_card controller: (startup_controller_address) @startup.printer_controller
  channel: (startup_channel_address) @startup.printer_channel
  configuration: (startup_printer_configuration model: (_) @startup.printer_model
    name: (startup_record_device_name) @startup.printer_name))
(startup_printer_configuration belt: (startup_printer_belt code: (_) @startup.printer_belt)
  width: (startup_printer_line_width) @startup.printer_width name: (startup_record_device_name) @startup.printer_name)
(startup_card_io_card controller: (startup_controller_address) @startup.card_io_controller
  channel: (startup_channel_address) @startup.card_io_channel
  configuration: (startup_card_io_configuration model: (_) @startup.card_io_model
    name: (startup_record_device_name) @startup.card_io_name))
(startup_card_io_configuration declared_units: (startup_single_unit_count count: (integer) @startup.card_io_count)
  unit: (startup_single_unit_number number: (integer) @startup.card_io_unit)
  name: (startup_record_device_name) @startup.card_io_name)
(startup_card_io_configuration name: (startup_record_device_name) @startup.card_io_name
  short_cards: (startup_card_51_columns) @startup.short_cards)
(startup_network_card controller: (startup_controller_address) @startup.network_controller
  channel: (startup_channel_address) @startup.network_channel interface: (_) @startup.network_interface)
(startup_dnet_interface model: (startup_dnet_model) @startup.dnet_model
  processor: (startup_dnet_processor_number) @startup.dnet_processor
  line_limit: (startup_network_line_limit count: (integer) @startup.dnet_lines))
(startup_cxi_interface model: (_) @startup.cxi_model device: (startup_network_device_name) @startup.cxi_device)
(startup_dual_network_interface processor: (startup_dnet_processor_number) @startup.dual_processor
  device: (startup_network_device_name) @startup.dual_device
  line_limit: (startup_network_line_limit count: (integer) @startup.dual_lines))
(startup_pps_interface processor: (startup_dnet_processor_number) @startup.pps_processor
  line_limit: (startup_network_line_limit count: (integer) @startup.pps_lines))
(startup_hyper_channel_card controller: (startup_controller_address) @startup.hyper_controller
  channel: (startup_channel_address) @startup.hyper_channel
  declared_units: (startup_adapter_unit_count count: (integer) @startup.hyper_declared_units))
(startup_hyper_unit number: (startup_hyper_unit_number value: (integer) @startup.hyper_unit_number)
  name: (startup_adapter_device_name) @startup.hyper_unit_name)
(startup_hyper_unit name: (startup_adapter_device_name) @startup.hyper_unit_name
  dedicated: (startup_record_device_dedicated) @startup.hyper_dedicated)
(startup_hyper_unit name: (startup_adapter_device_name) @startup.hyper_unit_name
  release: (startup_record_device_release) @startup.hyper_release)
(startup_database_computer_card controller: (startup_controller_address) @startup.dbc_controller
  channel: (startup_channel_address) @startup.dbc_channel
  declared_units: (startup_adapter_unit_count count: (integer) @startup.dbc_declared_units))
(startup_dbc_pair
  even: (startup_dbc_even_device number: (startup_dbc_unit_index) @startup.dbc_even_number
    name: (startup_adapter_device_name) @startup.dbc_even_name)
  odd: (startup_dbc_odd_device number: (startup_dbc_unit_index) @startup.dbc_odd_number
    name: (startup_adapter_device_name) @startup.dbc_odd_name))
[
  (startup_printer_configuration name: (startup_record_device_name) @startup.record_device_name
    dedicated: (startup_record_device_dedicated) @startup.record_device_dedicated)
  (startup_card_io_configuration name: (startup_record_device_name) @startup.record_device_name
    dedicated: (startup_record_device_dedicated) @startup.record_device_dedicated)
]
[
  (startup_printer_configuration name: (startup_record_device_name) @startup.record_device_name
    release: (startup_record_device_release) @startup.record_device_release)
  (startup_card_io_configuration name: (startup_record_device_name) @startup.record_device_name
    release: (startup_record_device_release) @startup.record_device_release)
]
(startup_comment_card text: (comment_text) @startup.section_comment)
(startup_controller_group controller: (startup_group_controller kind: (_) @startup.group_controller_kind
  number: (startup_controller_number) @startup.group_controller_number)
  range: (startup_group_channel_range kind: (startup_channel_kind) @startup.group_channel_kind
    primary: (integer) @startup.group_primary_channel last_logical: (integer) @startup.group_last_logical_channel))

(startup_base_card controller_limit: (startup_base_controller_limit kind: (startup_controller_kind) @startup.base_kind
  count: (integer) @startup.base_controller_count)
  network: (startup_base_network_limit count: (startup_network_processor_count) @startup.base_network_count))
(startup_chan_card
  source: (startup_channel_endpoint
    controller: (startup_controller_address kind: (_) @startup.chan_source_controller
      number: (_) @startup.chan_source_controller_number)
    channel: (startup_channel_address kind: (_) @startup.chan_source_channel_kind
      number: (_) @startup.chan_source_channel))
  destination: (startup_channel_endpoint
    controller: (startup_controller_address kind: (_) @startup.chan_destination_controller
      number: (_) @startup.chan_destination_controller_number)
    channel: (startup_channel_address kind: (_) @startup.chan_destination_channel_kind
      number: (_) @startup.chan_destination_channel))
  message: (startup_chan_message) @startup.chan_message)
(startup_ciu_processor number: (startup_controller_number) @startup.ciu_processor)
(startup_ciu_imx number: (startup_controller_number) @startup.ciu_imx)
(startup_ciu_iox number: (startup_controller_number) @startup.ciu_iox)
(startup_ciu_memory blocks: (integer) @startup.ciu_memory_blocks)

(startup_loadfil_card device: (startup_mass_storage_device) @startup.loadfil_device
  name: (startup_load_filename) @startup.loadfil_name llinks: (integer) @startup.loadfil_llinks)
(startup_mct_card scu: (integer) @startup.mct_scu memory_blocks: (integer) @startup.mct_memory_blocks)
(startup_mct_connection port: (startup_mct_port_number) @startup.mct_port
  module: (startup_mct_controller kind: (startup_mct_controller_kind) @startup.mct_io_kind
    number: (startup_controller_number) @startup.mct_io_number))
(startup_mct_connection port: (startup_mct_port_number) @startup.mct_pro_port
  module: (startup_mct_pro number: (startup_mct_pro_number) @startup.mct_pro_number))
(startup_mct_connection port: (startup_mct_port_number) @startup.mct_epu_port
  module: (startup_mct_epu number: (startup_controller_number) @startup.mct_epu_number))
(startup_mct_connection port: (startup_mct_port_number) @startup.mct_offline_port
  module: [
    (startup_mct_pro status: (startup_mct_offline) @startup.mct_offline)
    (startup_mct_epu status: (startup_mct_offline) @startup.mct_offline)
  ])

(startup_mpcfig_card address: (startup_mpcfig_address
    controller: (startup_controller_number) @startup.mpcfig_controller
    channel: (startup_mpcfig_channel) @startup.mpcfig_channel)
  deck: (startup_mpcfig_deck_id) @startup.mpcfig_deck
  revision: (firmware_revision) @startup.mpcfig_revision)
(startup_mpcfig_device_range first: (startup_mpcfig_device_code) @startup.mpcfig_first_device)
(startup_mpcfig_device_range first: (startup_mpcfig_device_code) @startup.mpcfig_range_first
  last: (startup_mpcfig_device_code) @startup.mpcfig_range_last)
(startup_shared_controller number: (startup_mpc_number) @startup.shared_mpc
  mode: (startup_shared_primary) @startup.shared_mode)
(startup_shared_device name: (startup_mass_storage_device) @startup.shared_device
  llinks: (integer) @startup.shared_llinks)
(startup_syid_card identifier: (startup_system_identifier) @startup.system_identifier)

(startup_mpc_card number: (startup_mpc_number) @startup.mpc_number)
(startup_mpc_card number: (startup_mpc_number) @startup.mpc_comment_owner
  comment: (startup_mpc_continuation_comment) @startup.mpc_continuation_comment)
(startup_mpc_memory blocks: (startup_mpc_memory_blocks) @startup.mpc_memory_blocks)
(startup_mpc_tape_urc) @startup.mpc_tape_urc
(startup_mpc_psi number: (startup_controller_number) @startup.mpc_psi)
(startup_mpc_psi number: (startup_controller_number) @startup.mpc_shared_psi
  shared_database: (startup_mpc_sdb) @startup.mpc_shared_database)
(startup_mpc_psi number: (startup_controller_number) @startup.mpc_boot_psi
  boot: (startup_mpc_boot) @startup.mpc_alternate_boot)
(startup_mpc_psi number: (startup_controller_number) @startup.mpc_boot_psi
  binding: (startup_mpc_binding boot: (startup_mpc_boot) @startup.mpc_alternate_boot))
(startup_mpc_card number: (startup_mpc_number) @startup.mpc_channel_mpc
  psi: (startup_mpc_psi number: (startup_controller_number) @startup.mpc_channel_psi
    binding: (startup_mpc_binding
      controller: (startup_controller_address kind: (_) @startup.mpc_channel_controller
        number: (_) @startup.mpc_channel_controller_number)
      channel: (startup_mpc_channel address: (startup_channel_address kind: (_) @startup.mpc_channel_kind
        number: (_) @startup.mpc_channel_number)))))
(startup_mpc_channel address: (startup_channel_address number: (integer) @startup.mpc_port_channel)
  port: (startup_mpc_port number: (startup_mct_port_number) @startup.mpc_port))

(startup_bcd_train printer: (startup_train_printer) @startup.bcd_printer
  train_id: (startup_bcd_train_id) @startup.bcd_train_id character_set: (startup_train_gcos) @startup.bcd_charset)
(startup_ascii_train printer: (startup_train_printer) @startup.ascii_printer_type
  train_id: (startup_ascii_train_id) @startup.ascii_train_id character_set: (startup_train_ascii4) @startup.ascii_charset)
(startup_unit_card source: (startup_logical_device_name) @startup.unit_source
  replacement: (startup_logical_device_name) @startup.unit_replacement
  message: (startup_unit_message) @startup.unit_message)
(startup_urp_card number: (startup_mpc_number) @startup.urp_number
  controller: (startup_controller_address kind: (_) @startup.urp_controller number: (_) @startup.urp_controller_number)
  port_zero: (startup_channel_address kind: (_) @startup.urp_channel_kind number: (_) @startup.urp_channel))
(startup_urp_card number: (startup_mpc_number) @startup.urp_with_ports
  ports: (startup_urp_port_count count: (startup_urp_ports) @startup.urp_ports))
(startup_xbar_card primary: (startup_channel_endpoint
  controller: (startup_controller_address kind: (_) @startup.xbar_primary_controller number: (_) @startup.xbar_primary_index)
  channel: (startup_channel_address kind: (_) @startup.xbar_primary_kind number: (_) @startup.xbar_primary_channel)))
(startup_xbar_alternative inherited: (startup_channel_address kind: (_) @startup.xbar_inherited_kind
  number: (_) @startup.xbar_inherited_channel))
(startup_xbar_alternative explicit: (startup_channel_endpoint
  controller: (startup_controller_address kind: (_) @startup.xbar_explicit_controller number: (_) @startup.xbar_explicit_index)
  channel: (startup_channel_address kind: (_) @startup.xbar_explicit_kind number: (_) @startup.xbar_explicit_channel)))

(startup_image_card printer: (startup_train_printer) @startup.bcd_belt_printer
  belt: (startup_bcd_belt_image belt_id: (startup_belt_identifier) @startup.bcd_belt_id
    sequence: (startup_bcd_belt_sequence) @startup.bcd_belt_sequence
    positions: (startup_bcd_belt_positions) @startup.bcd_belt_positions))
(startup_image_card printer: (startup_train_printer) @startup.asc_belt_printer
  belt: (startup_asc_belt_image belt_id: (startup_belt_identifier) @startup.asc_belt_id
    sequence: (startup_asc_belt_sequence) @startup.asc_belt_sequence
    positions: (startup_asc_belt_positions) @startup.asc_belt_positions))
(startup_bcd_belt_positions position: (startup_bcd_belt_character) @startup.bcd_belt_character)
(startup_asc_belt_positions position: (startup_asc_belt_character) @startup.asc_belt_character)
(startup_trace_card types_0_35: (startup_trace_control_word) @startup.trace_types_0_35
  types_36_71: (startup_trace_control_word) @startup.trace_types_36_71
  types_72_107: (startup_trace_control_word) @startup.trace_types_72_107
  types_108_143: (startup_trace_control_word) @startup.trace_types_108_143)

(startup_init_device_spec device: (startup_mass_storage_device) @startup.init_device)
(startup_init_device_spec device: (startup_mass_storage_device) @startup.init_au_device
  allocation_unit: (startup_init_allocation_unit llinks: (startup_init_au_size) @startup.init_au_llinks))
(startup_init_device_spec device: (startup_mass_storage_device) @startup.init_catalog_device
  catalog: (startup_init_cat) @startup.init_catalog)
(startup_deksav_card mode: (_) @startup.deksav_mode)
(startup_deksav_scope setting: (startup_deksav_card mode: (_) @startup.deksav_scope_mode)) @startup.deksav_scope
(startup_deksav_scope
  setting: (startup_deksav_card mode: (_) @startup.firmware_save_mode)
  (object_deck header: (firmware_object_card image: (firmware_image) @startup.firmware_save_image)))
(startup_readin_card device: (startup_logical_device_name) @startup.readin_device)
(startup_readin_card device: (startup_logical_device_name) @startup.readin_density_device
  density: (startup_readin_density) @startup.readin_density)
(startup_volume_set
  definition: (startup_vset_card name: (startup_volume_set_name) @startup.vset_name)
  options: (startup_vopt_card name: (startup_volume_set_name) @startup.vopt_name))
(startup_vset_card member: (startup_volume_pack_label) @startup.vset_member)
(startup_volume_master_catalog primary: (startup_volume_pack_label) @startup.vsmc_primary)
(startup_volume_master_catalog duplicate: (startup_volume_pack_label) @startup.vsmc_duplicate)
(startup_volume_catalog pack: (startup_volume_pack_label) @startup.catalog_volume)
(startup_vopt_card duplication: (_) @startup.volume_file_duplication)

(startup_direct_clear_card device: (startup_mass_storage_device) @startup.direct_clear_device)
(startup_direct_directory header: (startup_direct_card device: (startup_mass_storage_device) @startup.direct_device)
  defect: (startup_defect_record pack: (startup_defect_pack) @startup.defect_pack
    device_type: (startup_defect_device_type) @startup.defect_device_type))
(startup_defect_track cylinder: (startup_cylinder_number) @startup.defect_cylinder
  head: (startup_head_number) @startup.defect_head)
(startup_defect_sector first: (startup_octal_sector) @startup.defect_sector)
(startup_defect_sector last: (startup_octal_sector) @startup.defect_last_sector)
(startup_defect_words first: (startup_octal_word) @startup.defect_first_word last: (startup_octal_word) @startup.defect_last_word)
(startup_defect_links first: (startup_octal_word) @startup.defect_link)
(startup_defect_links count: (startup_octal_word) @startup.defect_link_count)
(startup_defect_llinks first: (startup_octal_word) @startup.defect_llink)
(startup_defect_llinks count: (startup_octal_word) @startup.defect_llink_count)
(startup_defect_date month: (startup_defect_date_part) @startup.defect_month
  day: (startup_defect_date_part) @startup.defect_day year: (startup_defect_date_part) @startup.defect_year)
(startup_defect_record comment: (comment_text) @startup.defect_comment)

(startup_dtfile header: (startup_dtfile_card device: (startup_mass_storage_device) @startup.dtfile_device
    name: (startup_system_filename) @startup.dtfile_name llinks: (integer) @startup.dtfile_llinks)
  terminator: (startup_endtf_card) @startup.endtf)
(startup_dtfile_card overwrite: (startup_file_overwrite) @startup.dtfile_overwrite)
(startup_endtf_card name: (startup_system_filename) @startup.endtf_name)
(startup_dtfile_record) @startup.dtfile_payload
(startup_fildef_card device: (startup_mass_storage_device) @startup.fildef_device
  name: (startup_system_filename) @startup.fildef_name llinks: (integer) @startup.fildef_llinks)
(startup_fildef_card format: (startup_fildef_format) @startup.fildef_format)
(startup_fildef_card overwrite: (startup_file_overwrite) @startup.fildef_overwrite)
(startup_fildef_tape device: (startup_logical_device_name) @startup.fildef_tape_device)
(startup_fildef_tape previous: (startup_previous_tape) @startup.fildef_previous_tape)
(startup_fildef_label name: (startup_tape_label_name) @startup.fildef_label)
(startup_fildef_card density: (startup_default_tape_density) @startup.fildef_density)
(startup_ssfile_card device: (startup_mass_storage_device) @startup.ssfile_device
  express: (startup_ssfile_express llinks: (integer) @startup.ssfile_express)
  hold: (startup_ssfile_hold llinks: (integer) @startup.ssfile_hold)
  user: (startup_ssfile_user class: (startup_ssfile_class) @startup.ssfile_required_class
    llinks: (integer) @startup.ssfile_required_llinks))
(startup_ssfile_card additional: (startup_ssfile_user class: (startup_ssfile_class) @startup.ssfile_extra_class
  llinks: (integer) @startup.ssfile_extra_llinks))

(startup_dfiles_card file: (startup_system_filename) @startup.dfiles_file)
(startup_pfiles_card file: (startup_system_filename) @startup.pfiles_file)
(startup_save_card file: (startup_save_filename) @startup.save_file)
(startup_system_card file: (startup_system_filename) @startup.system_file)
(startup_library_card system: (startup_random_library file: (startup_system_filename) @startup.system_library))
(startup_library_card user: (startup_random_library file: (startup_system_filename) @startup.user_library))

(startup_accbuf_card buffer_mask: (startup_trace_control_word) @startup.accbuf_buffer_mask
  disposition_mask: (startup_trace_control_word) @startup.accbuf_disposition_mask)
(startup_accbuf_card maximum: (startup_accbuf_maximum) @startup.accbuf_maximum)
(startup_scfbuf_card maximum: (startup_scf_maximum) @startup.scfbuf_maximum
  selection: (_) @startup.scfbuf_selection)
(startup_scfdsp_card maximum: (startup_scf_maximum) @startup.scfdsp_maximum
  selection: (_) @startup.scfdsp_selection)
(startup_scf_record_range first: (startup_scf_record_number) @startup.scf_record)
(startup_scf_record_range first: (startup_scf_record_number) @startup.scf_range_start
  last: (startup_scf_record_number) @startup.scf_range_end)
(startup_ssload_maximum jobs: (integer) @startup.ssload_max_jobs)
(startup_ssload_minimum jobs: (integer) @startup.ssload_min_jobs)
(startup_ssload_task jobs: (integer) @startup.ssload_task_jobs)
(startup_ssload_trans jobs: (integer) @startup.ssload_trans_jobs)
(startup_ssload_express jobs: (integer) @startup.ssload_express_jobs)
(startup_ssload_ts8 jobs: (integer) @startup.ssload_ts8_jobs)
(startup_ssload_card user: (startup_ssload_class_limit class: (startup_ssfile_class) @startup.ssload_user_class
  jobs: (integer) @startup.ssload_user_jobs))
(startup_ssload_card additional: (startup_ssload_class_limit class: (startup_ssfile_class) @startup.ssload_extra_class
  jobs: (integer) @startup.ssload_extra_jobs))

(startup_sysout_files_card file: (startup_sysout_filename) @startup.sysout_collection_file)
(startup_account_disk primary: (startup_system_filename) @startup.account_primary_file
  alternate: (startup_system_filename) @startup.account_alternate_file)
(startup_account_tape device: (startup_logical_device_name) @startup.account_tape_device)
(startup_account_card density: (startup_default_tape_density) @startup.account_tape_density)
(startup_account_journal) @startup.account_journal
(startup_account_buffer words: (startup_account_buffer_size) @startup.account_buffer_words)
(startup_account_retention days: (startup_account_retention_days) @startup.account_retention_days)
(startup_account_concur) @startup.account_concurrency
(startup_account_jmap) @startup.account_report

(startup_modopt_card module: (_) @startup.modopt_module)
(startup_module_parameter key: (startup_module_parameter_key) @startup.modopt_key)
(startup_module_parameter key: (startup_module_parameter_key) @startup.modopt_value_key
  value: (_) @startup.modopt_value)
(startup_module_value_list item: (_) @startup.modopt_list_item)
(startup_module_override type: (startup_module_type) @startup.modopt_type)
(startup_module_override rename: (startup_module_gecall_name) @startup.modopt_rename)
(startup_module_type bits: (startup_module_entry_bits) @startup.modopt_entry_bits)
(startup_module_type residency: (startup_module_residency) @startup.modopt_residency)
(startup_module_type required: (startup_module_required) @startup.modopt_required)
(startup_module_type privileged: (startup_module_privileged) @startup.modopt_privileged)
(startup_tmpfil_pool (startup_module_disk_pool device: (startup_mass_storage_device) @startup.tmpfil_device))
(startup_sysfil_pool (startup_module_disk_pool device: (startup_mass_storage_device) @startup.sysfil_device))

(startup_mdnet_trace key: (startup_mdnet_key) @startup.mdnet_trace_key value: (_) @startup.mdnet_trace_value)
(startup_mdnet_trace_selection mode: (startup_mdnet_toggle) @startup.mdnet_trace_mode)
(startup_mdnet_trace_selection trace_type: (startup_mdnet_trace_type) @startup.mdnet_trace_type)
(startup_mdnet_trace_entries key: (startup_mdnet_key) @startup.mdnet_key value: (startup_mdnet_trace_count) @startup.mdnet_trace_entries)
(startup_mdnet_remote_inquiries key: (startup_mdnet_key) @startup.mdnet_key value: (startup_mdnet_inquiry_count) @startup.mdnet_inquiries)
(startup_mdnet_general_status key: (startup_mdnet_key) @startup.mdnet_key value: (startup_mdnet_status_count) @startup.mdnet_status)
(startup_mdnet_reserve_mailbox key: (startup_mdnet_key) @startup.mdnet_key value: (startup_mdnet_yes_no) @startup.mdnet_mailbox)
(startup_mdnet_reconnect key: (startup_mdnet_key) @startup.mdnet_key value: (startup_mdnet_yes_no) @startup.mdnet_reconnect)
(startup_mdnet_load_factor key: (startup_mdnet_key) @startup.mdnet_key value: (startup_mdnet_factor) @startup.mdnet_load_factor)
(startup_mdnet_check_busy key: (startup_mdnet_key) @startup.mdnet_key value: (startup_mdnet_toggle) @startup.mdnet_busy_check)
(startup_mdnet_io_trace key: (startup_mdnet_key) @startup.mdnet_key value: (startup_mdnet_toggle) @startup.mdnet_io_trace)

(startup_answer question: (_) @answer.question response: (_) @answer.response)
(startup_answer question: (startup_dump_destination_question) response: (startup_dump_tape) @answer.dump_tape)
(startup_dump_tape_destination device: (_) @answer.tape_device reel: (_) @answer.tape_reel
  density: (integer) @answer.tape_density)
(startup_dump_work_range first: (integer) @answer.first_workspace last: (integer) @answer.last_workspace)
(startup_dump_process index: (integer) @answer.process_index)
(startup_dump_segment mode: (_) @answer.segment_mode identifier: (_) @answer.segment_identifier)
(startup_dump_module name: (_) @answer.module)

(startup_secure_card profile: (_) @secure.profile)
[
  (startup_security_access_profile mode: (startup_security_mode) @secure.mode)
  (startup_security_system_profile mode: (startup_security_mode) @secure.mode)
  (startup_security_identity_profile mode: (startup_security_mode) @secure.mode)
  (startup_security_all_profile mode: (startup_security_mode) @secure.mode)
]
(startup_security_attempts count: (integer) @secure.attempts)
(startup_security_comment text: (startup_security_protected_string) @secure.comment)
(startup_security_minimum_level level: (startup_security_level) @secure.min_level)
(startup_security_maximum_level level: (startup_security_level) @secure.max_level)
(startup_security_pic_range minimum: (integer) @secure.pic_min maximum: (integer) @secure.pic_max)

(startup_memory_snap_card address: (startup_dump_octal) @snapshot.address words: (integer) @snapshot.words)
(startup_storage_dump_card device: (startup_mass_storage_device) @snapshot.device)
(startup_dump_file name: (startup_dump_name) @snapshot.file)
(startup_dump_range unit: (startup_dump_range_unit) @snapshot.unit
  start: (_) @snapshot.range_start count: (_) @snapshot.range_count)
(startup_dump_decimal_start value: (integer) @snapshot.decimal_start)
(startup_dump_octal_start value: (startup_dump_octal) @snapshot.octal_start)
(startup_dump_decimal_count value: (integer) @snapshot.decimal_count)
(startup_dump_octal_count value: (startup_dump_octal) @snapshot.octal_count)
(startup_disk_sector_snap_switch action: (_) @snapshot.sector)
(startup_disk_interval_snap_switch action: (_) @snapshot.interval)

(startup_mask_run end: (media_eof_card) @boot_mask.end)
(startup_mask_record address: (startup_mask_address) @boot_mask.address word: (_) @boot_mask.word)
(startup_mask_record comment: (startup_mask_comment) @boot_mask.comment)
(startup_mask_record program: (startup_mask_program) @boot_mask.program)
(startup_console_mask_word console_type: (startup_mask_emc_scc) @boot_mask.console
  encoded_channel: (startup_mask_encoded_channel) @boot_mask.channel
  protocol: (_) @boot_mask.protocol controller: (startup_mask_console_index) @boot_mask.controller
  port: (startup_mask_console_index) @boot_mask.port)
