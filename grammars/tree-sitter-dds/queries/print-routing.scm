(print_keyword route: (print_default_destination) @print.default)

(print_keyword mode: (print_program_mode) @print.program)

(print_keyword file: (print_file_destination
  library: (_)? @print.library name: (_) @print.file))

(print_keyword handler: (print_response_handler indicator: (response_indicator) @print.indicator
  comment: (print_indicator_comment)? @print.comment))

(open_printer_keyword) @print.keep_open
