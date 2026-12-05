(if_statement
  condition: (_) @if.condition
  consequence: (command [
    (program_call target: (_) @call.target arguments: (call_arguments) @call.arguments)
    (program_call arguments: (call_arguments) @call.arguments target: (_) @call.target)
    (program_call !arguments target: (_) @call.target)
  ]))

(message_monitor
  messages: (_) @monitor.messages
  handler: (_) @monitor.handler)

(message_monitor
  handler: (_) @monitor.handler
  messages: (_) @monitor.messages)

(message_monitor !handler messages: (_) @monitor.messages)

(message_monitor
  handler: [
    (do_group start: (reordered_monitor_header messages: (_) @monitor.messages))
    (select_group start: (reordered_monitor_header messages: (_) @monitor.messages))
  ] @monitor.handler)

(monitored_statement
  statement: (command) @monitor.statement
  monitor: (command (message_monitor) @monitor.command))

(procedure_monitors monitor: (command (message_monitor) @monitor.procedure))

(if_statement
  condition: (_) @if.condition
  consequence: (do_group
    body: (command [
      (program_call target: (_) @call.target arguments: (call_arguments) @call.arguments)
      (program_call arguments: (call_arguments) @call.arguments target: (_) @call.target)
      (program_call !arguments target: (_) @call.target)
    ])))

(if_statement
  consequence: (command [
    (program_call target: (_) @call.target arguments: (call_arguments) @call.arguments)
    (program_call arguments: (call_arguments) @call.arguments target: (_) @call.target)
    (program_call !arguments target: (_) @call.target)
  ])
  condition: (_) @if.condition)

(if_statement
  consequence: [
    (select_group start: (reordered_then_header condition: (_) @if.condition))
  ])

(if_statement
  consequence: (do_group
    start: (reordered_then_header condition: (_) @if.condition)
    body: (command [
      (program_call target: (_) @call.target arguments: (call_arguments) @call.arguments)
      (program_call arguments: (call_arguments) @call.arguments target: (_) @call.target)
      (program_call !arguments target: (_) @call.target)
    ])))

(when_clause condition: (_) @when.condition)
(when_clause
  consequence: [
    (do_group start: (reordered_then_header condition: (_) @when.condition))
    (select_group start: (reordered_then_header condition: (_) @when.condition))
  ])

(if_statement
  condition: (_) @if.condition
  consequence: (do_group
    body: (monitored_statement
      statement: (command [
        (program_call target: (_) @call.target arguments: (call_arguments) @call.arguments)
        (program_call arguments: (call_arguments) @call.arguments target: (_) @call.target)
        (program_call !arguments target: (_) @call.target)
      ])
      monitor: (command (message_monitor
        messages: (_) @monitor.messages
        handler: (_) @monitor.handler)))))

(goto_statement target: (_) @goto.target)

(assignment target: (_) @assignment.target value: (_) @assignment.value)
(assignment value: (_) @assignment.value target: (_) @assignment.target)

(variable_declaration variable: (_) @declaration.variable)
(variable_declaration type: (_) @declaration.type)
(file_declaration file: (_) @declaration.file)
(procedure_call target: (_) @procedure.target)
(procedure_call result: (_) @procedure.result)
(program_transfer target: (_) @transfer.target)
(program_transfer arguments: (transfer_arguments variable: (_) @transfer.argument))
(if_statement
  condition: (_) @if.condition
  consequence: (command (program_transfer target: (_) @transfer.target)))
(submit_job submitted_command: (command) @job.command)
(schedule_job scheduled_command: (command) @job.scheduled_command)
