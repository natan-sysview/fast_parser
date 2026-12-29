(select_statement
  file_name: (_) @file.name
  (organization_clause
    (gcos_file_organization
      format: (gcos_gfrc) @file.format
      mode: (gcos_sequential_mode)? @file.mode
      ssf: (gcos_ssf_clause)? @file.ssf)))

(gcos_database_binding
  subschema: (_) @database.subschema
  schema: (_) @database.schema)

(gcos_find_statement
  (gcos_find_navigation
    position: (gcos_find_position) @find.position
    record: (_)? @find.record
    (gcos_within_clause context: (_) @find.context)?))

(gcos_ready_statement
  area: (_) @ready.area
  (gcos_usage_mode_clause mode: (gcos_usage_mode) @ready.mode)?)

(gcos_send_statement
  descriptor: (_) @send.descriptor
  message: (_) @send.message
  delimiter: (gcos_message_delimiter)? @send.delimiter)

(gcos_receive_statement
  descriptor: (_) @receive.descriptor
  target: (_) @receive.target
  no_data: (gcos_receive_no_data)? @receive.no_data)

(gcos_report_description
  name: (_) @report.name)

(gcos_report_page_boundary
  kind: (_) @page.boundary
  line: (_) @page.line)

(gcos_report_entry
  level: (_) @report.entry.level
  name: (_)? @report.entry.name
  (gcos_report_source_clause source: (_) @report.entry.source))

(gcos_receive_no_data) @receive.handler

(gcos_report_value_clause value: (_) @report.entry.value)

(gcos_report_source_clause
  selection: (gcos_selected_source) @report.entry.selection
  source: (_) @report.entry.selected_source)

(gcos_report_implicit_boundary) @report.entry.implicit_boundary

(gcos_explicit_literal_relation
  left: (_) @relation.left
  operator: (_) @relation.operator
  right: (_) @relation.right)

(gcos_abbreviated_relation
  operator: (_) @abbreviated_relation.operator
  right: (_) @abbreviated_relation.right)

(gcos_archive_at_indicator) @archive.at_indicator

(gcos_hp_brio_model) @computer.model

(label_records_clause label: (gcos_file_label_name) @file.label)

(gcos_invalid_label_records invalid: (_) @file.label.invalid)

(gcos_invalid_data_level_entry invalid_level: (_) @data.level.invalid)

(gcos_orphan_display_operands) @procedure.orphan_display_operands

(gcos_unmarked_identification_banner) @identification.invalid_banner

(gcos_identification_before_program_id) @identification.missing_boundary

(gcos_interrupted_perform_varying
  control: (_) @procedure.interrupted_perform.control
  damaged_condition: (_) @procedure.interrupted_perform.damaged_condition
  foreign_record: (_)? @procedure.interrupted_perform.foreign_record)

(gcos_unheaded_trailing_fragment
  (gcos_unheaded_fragment_boundary) @archive.fragment.boundary
  procedure: (procedure_division) @archive.fragment.procedure)

(gcos_condition_left_margin_value) @condition.list.left_margin_value
(gcos_condition_list_inner_period) @condition.list.inner_period
(gcos_condition_value_boundary) @condition.list.implicit_boundary

(gcos_export_control_z) @archive.control_z

(gcos_archive_revision_comment
  tag: (gcos_archive_revision_tag) @archive.revision.tag
  text: (gcos_archive_revision_body) @archive.revision.text)

(gcos_archive_margin_comment) @archive.margin_comment

(gcos_archive_star_sequence) @archive.star_sequence

(gcos_sentence_before_paragraph) @procedure.sentence_boundary

(write_statement record_name: (_) @io.write.record)

(add_statement
  from: (_) @arithmetic.add.from
  to: (_) @arithmetic.add.to)

(write_add_clause
  from: (_) @io.write.add.from
  to: (_) @io.write.add.to)
