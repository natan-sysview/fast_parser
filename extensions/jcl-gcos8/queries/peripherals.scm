(activity start: (_) @peripheral.activity
          card: (read_card file_code: (file_code) @peripheral.reader_code))
(read_card file_code: (_) @reader.file
  logical_unit: (legacy_peripheral_unit identifier: (_) @reader.unit
    disposition: (_)? @reader.disposition on_abort: (_)? @reader.on_abort))
(read_card file_code: (_) @reader.file device: (legacy_peripheral_device
  name: (_) @reader.reserved disposition: (_)? @reader.reserved_disposition))
(read_card file_code: (_) @reader.file device_name: (_) @reader.device_name)
(read_card file_code: (_) @reader.file reader: (_) @reader.model)
(activity start: (_) @peripheral.activity
          card: (print_card file_code: (file_code) @peripheral.printer_code))
(activity start: (_) @peripheral.activity
          card: (punch_card file_code: (file_code) @peripheral.punch_code))
(print_card file_code: (_) @printer.file device: (legacy_peripheral_device
  name: (_) @printer.reserved disposition: (_)? @printer.reserved_disposition))
(print_card file_code: (_) @printer.file logical_unit: (logical_unit identifier: (_) @printer.unit
  disposition: (_)? @printer.disposition on_abort: (_)? @printer.on_abort))
(punch_card file_code: (_) @punch.file device: (legacy_peripheral_device
  name: (_) @punch.reserved disposition: (_)? @punch.reserved_disposition))
(punch_card file_code: (_) @punch.file logical_unit: (logical_unit identifier: (_) @punch.unit
  disposition: (_)? @punch.disposition on_abort: (_)? @punch.on_abort))
(print_card printer: (train_printer_model) @peripheral.train_model train: (integer) @peripheral.train)
(punch_card logical_unit: (logical_unit identifier: (unit_identifier) @peripheral.punch_unit)
            punch: (punch_model) @peripheral.punch_model)
(activity start: (filsys_card) @filsys.activity card: (privity_card) @filsys.request)
(activity start: (_) @peripheral.activity
          card: (paper_tape_read_card file_code: (_) @peripheral.paper_input))
(activity start: (_) @peripheral.activity
          card: (paper_tape_punch_card file_code: (_) @peripheral.paper_output))
(legacy_peripheral_unit identifier: (_) @peripheral.unit disposition: (_)? @peripheral.disposition
  on_abort: (_)? @peripheral.unit_on_abort)
(legacy_peripheral_device name: (_) @peripheral.named_device disposition: (_)? @peripheral.disposition)
(legacy_peripheral_device name: (_) @peripheral.abort_device on_abort: (_) @peripheral.abort_disposition)
(type_card file_code: (_) @peripheral.console_file)
(remote_card file_code: (_) @peripheral.remote_file station: (_)? @peripheral.remote_station)

(activity start: (execute_card) @terminal.activity
  card: (dac_card file_code: (file_code) @terminal.file_code))
(dac_card inquiry_suffix: (terminal_inquiry_suffix) @terminal.inquiry_suffix)
(dac_card logical_unit: (logical_unit) @terminal.logical_unit)
