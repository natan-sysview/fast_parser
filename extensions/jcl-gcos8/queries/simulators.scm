(activity
  start: (simulator_card model: (simulator_model) @simulator.model)
  card: (simulator_printer_card channel: (simulator_channel) @simulator.channel))

(simulator_printer_card device: (simulator_printer_device) @simulator.device)

(simulator_card dump: (compile_dump) @simulator.dump)
(simulator_card restart: (compile_restart) @simulator.restart)
(simulator_card model: (_) @simulator.policy_owner dump: (compile_dump policy: (_) @simulator.dump_policy))
(simulator_card model: (_) @simulator.policy_owner restart: (compile_restart policy: (_) @simulator.restart_policy))

(activity
  start: (simulator_card model: (simulator_model) @simulator.model)
  card: (simulator_sysout_card
    file_code: (file_code) @simulator.output_code
    dcw_count: (integer) @simulator.dcw_count))

(simulator_sysout_card max_record_size: (integer) @simulator.record_size)
(simulator_sysout_card mode: (simulator_mode) @simulator.record_mode)
(simulator_sysout_card print_chain: (simulator_print_chain) @simulator.print_chain)

(activity
  start: (simulator_card model: (simulator_model) @simulator.model)
  card: (simulator_options_card) @simulator.options)

(simulator_options_card startup: (simulator_startup) @simulator.startup)
(simulator_io_debug selector: (simulator_debug_selector) @simulator.io_debug_selector)
(simulator_trace_single value: (simulator_trace_value) @simulator.trace_value)
(simulator_trace_range
  first: (simulator_trace_value) @simulator.trace_first
  last: (simulator_trace_value) @simulator.trace_last)
