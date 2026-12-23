(object_deck header: [(object_card) (object_655_card)] @object.header terminator: (dkend_card) @object.end)
(object_655_card) @object.model_655
(object_card previous_date: (_) @object.previous_date)
[(object_card current_date: (_) @object.current_date)
 (object_655_card current_date: (_) @object.current_date)]
[(object_card assembly_time: (_) @object.assembly_time)
 (object_655_card assembly_time: (_) @object.assembly_time)]
(object_deck
  header: (object_card identification: (_) @object.identification)
  terminator: (dkend_card identification: (_) @object.end_identification))
(object_deck
  header: (object_655_card identification: (_) @object.identification)
  terminator: (dkend_card identification: (_) @object.end_identification))
(dkend_card option: (_) @object.end_option identification: (_) @object.end_identification)
(dkend_card ttl_date: (deck_ttl_date) @object.ttl_date identification: (_) @object.ttl_program)
(dkend_card ttl_absent: (deck_no_ttl) @object.no_ttl identification: (_) @object.ttl_program)
(object_deck
  header: (firmware_object_card image: (firmware_image) @firmware.image
    kind: (firmware_kind) @firmware.kind revision: (firmware_revision) @firmware.header_revision
    level: (firmware_level) @firmware.header_level sequence: (firmware_sequence) @firmware.first_sequence) @object.header
  terminator: (firmware_dkend_card revision: (firmware_revision) @firmware.end_revision
    level: (firmware_level) @firmware.end_level sequence: (firmware_sequence) @firmware.last_sequence) @object.end)
(activity start: (_) @tape.activity
          card: (tape_card file_code: (file_code) @tape.code density: (tape_density) @tape.density))
(activity start: (_) @tape.activity
          card: (tape_card operation: (tape_operation) @tape.operation file_code: (_) @tape.code))
(tape_card operation: (tape_operation track_request: (tape_automatic_track) @tape.track_automatic)
  file_code: (file_code) @tape.code)
(tape_card operation: (tape_operation track_request: (tape_seven_track) @tape.track_seven)
  file_code: (file_code) @tape.code)
(tape_card operation: (tape_operation track_request: (tape_nine_track) @tape.track_nine)
  file_code: (file_code) @tape.code)
(tape_card file_code: (file_code) @tape.code
           logical_unit: (removable_unit identifier: (unit_identifier) @tape.unit
             normal: (removable_disposition)? @tape.normal on_abort: (removable_disposition)? @tape.on_abort))
(tape_card file_code: (_) @tape.code
  device: (removable_device name: (removable_device_name) @tape.device
    normal: (removable_disposition)? @tape.normal on_abort: (removable_disposition)? @tape.on_abort))
(tape_card file_code: (_) @tape.code device: (named_allocation) @tape.named_allocation)
(tape_card file_code: (_) @tape.code secondary_unit: (tape_secondary_unit) @tape.secondary_unit)
(tape_card file_code: (_) @tape.code
  secondary_unit: (tape_secondary_unit designator: (tape_secondary_designator) @tape.secondary_designator))
(tape_card file_code: (_) @tape.code serial: (tape_serial) @tape.serial)
(tape_card file_code: (_) @tape.code
  serial: (positional_parameter_reference index: (positional_parameter_index) @tape.serial_parameter))
(tape_card file_code: (_) @tape.code
  serial: (escaped_parameter_field literal: (escaped_parameter_literal) @tape.serial_literal))
(tape_card file_code: (_) @tape.code serial: (tape_any_serial) @tape.label_check_override)
(tape_card file_code: (_) @tape.code reel_sequence: (_) @tape.reel_sequence)
(tape_card file_code: (_) @tape.code file_name: (tape_file_name) @tape.file_name)
(tape_card file_code: (_) @tape.code device_class: (tape_device_class) @tape.device_class)
(tape_card file_code: (_) @tape.code
  density: (tape_density request: (tape_recording_density) @tape.recording_density))
(tape_card file_code: (_) @tape.code
  density: (tape_density request: (tape_keep_density) @tape.keep_density))
(activity start: (_) @pack.activity
          card: (disk_pack_card operation: (pack_operation) @pack.operation file_code: (file_code) @pack.code))
(disk_pack_card file_code: (file_code) @pack.code pack_number: (pack_number) @pack.number
                pack_name: (pack_name) @pack.name)
(disk_pack_card file_code: (_) @pack.code pack_number: (pack_number (explicit_pack_number) @pack.explicit_number))
(disk_pack_card file_code: (_) @pack.code pack_number: (pack_number (pack_special_number) @pack.special_number))
(disk_pack_card file_code: (_) @pack.code pack_name: (_) @pack.mount_name)
(disk_pack_card file_code: (_) @pack.code ownership: (_) @pack.ownership)
(disk_pack_card file_code: (_) @pack.code access: (_) @pack.access)
(disk_pack_card file_code: (_) @pack.code logical_unit: (removable_unit
  identifier: (_) @pack.unit normal: (_)? @pack.normal on_abort: (_)? @pack.on_abort))
(disk_pack_card file_code: (_) @pack.code device: (removable_device
  name: (_) @pack.device normal: (_)? @pack.normal on_abort: (_)? @pack.on_abort))
(disk_pack_card file_code: (_) @pack.code unverified_operand: (_) @pack.unverified_operand)
(disk_pack_card file_code: (file_code) @pack.code
                extent: (pack_extent first_link: (integer) @pack.first_link link_count: (integer) @pack.link_count))
(ffile_card file_code: (file_code) @ffile.code
            option: (file_numeric_option name: (_) @ffile.name value: (integer) @ffile.value))
(ffile_card file_code: (_) @ffile.code
  option: (file_numeric_option name: (ffile_buffer_count) value: (_) @ffile.buffer_count))
(ffile_card file_code: (_) @ffile.code
  option: (file_numeric_option name: (ffile_buffer_size) value: (_) @ffile.buffer_size))
(ffile_card file_code: (_) @ffile.code
  option: (file_numeric_option name: (ffile_retention) value: (_) @ffile.retention))
(ffile_card file_code: (_) @ffile.code
  option: (file_numeric_option name: (ffile_fixed_length) value: (_) @ffile.fixed_length))
(ffile_card file_code: (_) @ffile.code
  option: (file_numeric_option name: (ffile_random) value: (_) @ffile.random))
(ffile_card file_code: (_) @ffile.code
  option: (file_symbol_option name: (ffile_pre_header) symbol: (_) @ffile.pre_header))
(ffile_card file_code: (_) @ffile.code
  option: (file_symbol_option name: (ffile_post_header) symbol: (_) @ffile.post_header))
(ffile_card file_code: (_) @ffile.code
  option: (file_symbol_option name: (ffile_pre_trailer) symbol: (_) @ffile.pre_trailer))
(ffile_card file_code: (_) @ffile.code
  option: (file_symbol_option name: (ffile_post_trailer) symbol: (_) @ffile.post_trailer))
(ffile_card file_code: (_) @ffile.code
  option: (file_symbol_option name: (ffile_error_exit) symbol: (_) @ffile.error_exit))
(ffile_card file_code: (_) @ffile.code
  option: (file_symbol_option name: (ffile_mixed_length) symbol: (_) @ffile.mixed_length))
(ffile_card file_code: (_) @ffile.code option: (ffile_label_policy) @ffile.label_policy)
(ffile_card file_code: (_) @ffile.code option: (ffile_serial_policy) @ffile.serial_policy)
(ffile_card file_code: (_) @ffile.code option: (ffile_recording_mode) @ffile.recording_mode)
(ffile_card file_code: (_) @ffile.code
  option: (ffile_label_policy policy: (ffile_standard_labels) @ffile.standard_labels))
(ffile_card file_code: (_) @ffile.code
  option: (ffile_label_policy policy: (ffile_suppress_labels) @ffile.suppress_labels))
(ffile_card file_code: (_) @ffile.code
  option: (ffile_recording_mode mode: (ffile_bcd_mode) @ffile.bcd_mode))
(ffile_card file_code: (_) @ffile.code
  option: (ffile_recording_mode mode: (ffile_mixed_mode) @ffile.mixed_mode))
(ffile_card file_code: (_) @ffile.code
  option: (ffile_recording_mode mode: (ffile_paper_single_mode) @ffile.paper_single_mode))
(ffile_card file_code: (_) @ffile.code
  option: (ffile_recording_mode mode: (ffile_paper_double_mode) @ffile.paper_double_mode))
(ffile_card file_code: (_) @ffile.code
  option: (ffile_recording_mode mode: (ffile_paper_edit_mode) @ffile.paper_edit_mode))
(ffile_card file_code: (_) @ffile.code
  option: (ffile_recording_mode mode: (ffile_asa9_mode) @ffile.asa9_mode))
(ffile_card file_code: (_) @ffile.code option: (ffile_creation_date) @ffile.creation_date)
(ffile_card file_code: (_) @ffile.code option: (ffile_no_slew) @ffile.no_slew)
(ffile_card file_code: (_) @ffile.code option: (ffile_prtrec) @ffile.print_record)
(ffile_card file_code: (_) @ffile.code option: (file_device_option device: (ffile_printer) @ffile.printer))
(ffile_card file_code: (_) @ffile.code option: (file_device_option device: (ffile_tape) @ffile.tape))
(ffile_card file_code: (_) @ffile.code option: (file_device_option device: (ffile_disk) @ffile.disk))
(ffile_card file_code: (_) @ffile.code option: (file_device_option device: (ffile_reader) @ffile.reader))
(ffile_card file_code: (_) @ffile.code option: (file_device_option device: (ffile_punch) @ffile.punch))
(ffile_card file_code: (_) @ffile.code option: (file_device_option device: (ffile_paper_tape) @ffile.paper_tape))
(incode_card encoding: (card_encoding) @input.encoding)
(incode_card encoding: (card_encoding kind: (_) @input.incode_kind))
(file_card file_code: (file_code) @catalog.code
           creation: (catalog_creation path: (catalog_path) @catalog.path))
(file_card file_code: (file_code) @catalog.existing_code
           existing: (catalog_existing path: (catalog_path) @catalog.existing_path))
(activity start: (_) @disk.activity
  card: (legacy_disk_card operation: (_) @disk.operation file_code: (_) @disk.code))
(legacy_disk_card file_code: (_) @disk.code logical_unit: (removable_unit
  identifier: (_) @disk.unit normal: (_)? @disk.normal on_abort: (_)? @disk.on_abort))
(legacy_disk_card file_code: (_) @disk.code allocation: (legacy_disk_allocation
  size: (_) @disk.size organization: (_)? @disk.organization))
(activity start: (_) @perm.activity
  card: (perm_card file_code: (_) @perm.code file_name: (_) @perm.catalog_name
    subfile: (_)? @perm.subfile access: (_)? @perm.access))
(activity start: (_) @interchange.activity card: (interchange_tape_card mode: (_) @interchange.mode) @interchange.card)
(interchange_tape_card unverified_tail: (unverified_tape_tail) @interchange.unverified_tail)
