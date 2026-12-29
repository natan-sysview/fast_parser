const base = require('./vendor/cobol-base');
const kw = (word) => new RegExp(word.replace(/[A-Z]/g, (c) => `[${c}${c.toLowerCase()}]`));
// Prefer a complete dialect verb over the base grammar's bare paragraph fallback.
const reserved = (word) => token(prec(1, kw(word)));
const reportBoundary = ($, kind) => seq(
  field('kind', alias(kind, $.gcos_report_boundary_kind)),
  field('line', $.integer),
);
// RD clauses may appear in archive order, but each may occur only once.
const reportDescriptionClauses = (clauses) => choice(...clauses.map((clause, index) =>
  clauses.length === 1 ? clause : seq(clause, optional(
    reportDescriptionClauses(clauses.filter((_, i) => i !== index)),
  ))));

module.exports = grammar(base, {
  name: 'cobol_gcos8',

  externals: ($, original) => [
    ...original, $.gcos_numeric_character_literal,
    $.gcos_export_tilde_records, $.gcos_export_star_number, $.gcos_mixed_character_literal,
    $.gcos_report_margin_period,
    $.gcos_numeric_condition_reference,
    $.gcos_divider_record,
    $.gcos_continued_character_literal,
    $.gcos_report_implicit_boundary,
    $.gcos_selected_source,
    $.gcos_archive_at_indicator,
    $.gcos_condition_left_margin_value,
    $.gcos_condition_list_inner_period,
    $.gcos_condition_value_boundary,
    $.gcos_export_control_z,
    $.gcos_archive_revision_tag,
    $.gcos_archive_revision_body,
    $.gcos_archive_margin_comment,
    $.gcos_archive_star_sequence,
    $._gcos_display_before_paragraph,
    $.gcos_sentence_before_paragraph,
    $.gcos_orphan_display_operands,
    $.gcos_unmarked_identification_banner,
    $.gcos_identification_before_program_id,
    $.gcos_foreign_until_record,
    $.gcos_foreign_fixed_record,
    $.gcos_unheaded_fragment_boundary,
    $.gcos_exit_perform_phrase,
    $._gcos_recovery_sentinel,
  ],
  extras: ($, original) => [
    ...original, $.gcos_export_tilde_records, $.gcos_export_star_number,
    $.gcos_divider_record, $.gcos_archive_at_indicator, $.gcos_export_control_z,
    $.gcos_archive_revision_comment, $.gcos_archive_margin_comment, $.gcos_archive_star_sequence,
  ],

  // COPY may be inter-division; REPORT can introduce an FD clause or a section.
  conflicts: ($, original) => [...original, [$.environment_division], [$.file_description_entry]],

  rules: {
    exit_statement: ($) => choice(
      prec.right(seq($.gcos_exit_perform_phrase, optional($.CYCLE))),
      prec.left(seq($._EXIT, optional(choice($.PROGRAM, $.SECTION, $.PARAGRAPH)))),
    ),

    program_definition: ($) => prec.right(4, seq(
      $.identification_division,
      repeat($._inter_division_copy_statement),
      optional($.environment_division),
      repeat($._inter_division_copy_statement),
      optional($.data_division),
      optional(seq($.procedure_division, optional($.gcos_unheaded_trailing_fragment))),
      repeat($.end_program),
    )),

    gcos_unheaded_trailing_fragment: ($) => seq(
      $.gcos_unheaded_fragment_boundary,
      repeat1(seq(field('data', $.data_description), $._data_period)),
      field('procedure', $.procedure_division),
    ),

    perform_varying: ($, original) => choice(original, $.gcos_interrupted_perform_varying),

    gcos_interrupted_perform_varying: ($) => seq(
      field('control', $._identifier),
      $._FROM,
      field('from', $._x),
      $._BY,
      field('by', $._x),
      field('damaged_condition', $.gcos_foreign_until_record),
      repeat(field('foreign_record', $.gcos_foreign_fixed_record)),
    ),

    // A plain GCOS WRITE must not absorb the following arithmetic statement.
    _write_statement_header: ($) => prec.right(seq(
      $._WRITE,
      field('record_name', $.qualified_word),
      field('from', optional(seq($._FROM, $._id_or_lit))),
      field('lock', optional(choice($.write_lock, $.write_no_lock))),
      choice(
        seq(
          field('format', $.write_format_clause),
          field('option', optional($.write_option)),
          field('add', optional($.write_add_clause)),
        ),
        field('option', optional($.write_option)),
      ),
      field('indicators', optional($.indicators_clause)),
    )),

    _procedure_division_statements_before_header: ($, original) => choice(original, seq(
      repeat($._procedure_division_statement),
      choice(
        alias($._gcos_display_missing_operand, $.display_statement),
        seq(
          choice(
            $.move_statement, $.initialize_statement, $.display_statement, $.gcos_get_statement,
            $.gcos_generate_report, $.release_statement,
            alias($._gcos_perform_before_paragraph, $.perform_statement_call_proc),
          ),
          $.gcos_sentence_before_paragraph,
          $.gcos_expected_sentence_period,
        ),
      ),
    )),

    gcos_expected_sentence_period: () => token('.'),

    // A bare call must not absorb the next paragraph as an implicit TIMES count.
    _gcos_perform_before_paragraph: ($) => seq(
      $._PERFORM, field('procedure', $.perform_procedure),
    ),

    _gcos_display_missing_operand: ($) => seq(
      $._gcos_display_before_paragraph,
      field('operand', $.gcos_expected_display_literal),
      optional($.period),
    ),

    gcos_expected_display_literal: () => token(choice(/"[^"\r\n]*"/, /'[^'\r\n]*'/)),

    data_description: ($, original) => choice(original, $.gcos_invalid_data_level_entry),

    gcos_invalid_data_level_entry: ($) => seq(
      field('invalid_level', $.gcos_invalid_data_level),
      field('name', $.entry_name),
      $.picture_clause,
      repeat($._data_description_clause),
    ),

    gcos_invalid_data_level: () => token('003'),

    identification_division: ($, original) => choice(original, seq(
      $._IDENTIFICATION, $._DIVISION,
      $.gcos_identification_before_program_id,
      choice($._program_id_paragraph, $._program_id_paragraph_without_period),
      repeat($._identification_metadata_section),
    )),

    _identification_metadata_section: ($, original) => choice(
      original, $.gcos_unmarked_identification_banner,
    ),

    gcos_archive_revision_comment: ($) => seq(
      field('tag', $.gcos_archive_revision_tag),
      field('text', $.gcos_archive_revision_body),
    ),

    organization_clause: ($, original) => choice(original, $.gcos_file_organization),

    gcos_file_organization: ($) => seq(
      $._ORGANIZATION,
      optional($._IS),
      field('format', $.gcos_gfrc),
      choice(
        seq(field('mode', $.gcos_sequential_mode), optional(field('ssf', $.gcos_ssf_clause))),
        field('ssf', alias($._gcos_required_with_ssf, $.gcos_ssf_clause)),
      ),
    ),

    gcos_gfrc: () => kw('GFRC'),
    gcos_sequential_mode: () => choice(kw('SEQUENTIAL'), kw('SECUENTIAL')),
    gcos_ssf_clause: () => seq(optional(kw('WITH')), kw('SSF')),
    _gcos_required_with_ssf: () => seq(kw('WITH'), kw('SSF')),

    environment_division: ($, original) => choice(
      original,
      seq(
        $._ENVIRONMENT, $._DIVISION, '.',
        optional($.configuration_section),
        $.gcos_copy_file_control,
        optional($._i_o_control_paragraph),
      ),
    ),

    gcos_copy_file_control: ($) => seq(
      repeat1(field('copy', $.gcos_file_control_copy)),
      repeat1(field('select', $.select_statement)),
    ),

    gcos_file_control_copy: ($) => seq($.copy_statement, $._data_period),

    copy_statement: ($) => prec.right(seq(
      $._COPY,
      field('book', choice($.copybook_bib_name, $.cobol400_word, $.WORD, $.string)),
      field('lib_name', optional(choice(
        seq(optional($._in_of), choice($.cobol400_word, $.WORD, $.string)),
        seq($._in_of, $.gcos_dot_library),
      ))),
      field('supress', optional($.SUPPRESS)),
      optional($.replacing_clause),
    )),

    gcos_dot_library: () => token(prec(2, /\.[A-Za-z][A-Za-z0-9-]*/)),

    _computer_name: ($, original) => choice(original, $.gcos_computer_model, $.gcos_hp_brio_model),

    gcos_hp_brio_model: () => token(kw('HP[ \\t]+BRIO')),

    _SEGMENT_LIMIT: () => reserved('SEGMENT-LIMIT'),

    _CODE_SET: ($, original) => choice(original, kw('CODE[ \\t]+SET')),

    label_records_clause: ($, original) => choice(
      original,
      seq($._LABEL, $._records, repeat1(field('label', $.gcos_file_label_name))),
      $.gcos_invalid_label_records,
    ),

    gcos_invalid_label_records: ($) => seq(
      $._LABEL,
      choice(
        seq(
          field('invalid', $.gcos_label_keyword_typo),
          optional(choice($._IS, $._ARE)),
          field('mode', choice($.STANDARD, $.OMITTED)),
        ),
        seq(
          $._records,
          field('invalid', $.gcos_invalid_label_mode),
        ),
      ),
    ),

    gcos_label_keyword_typo: () => kw('RECOD'),
    gcos_invalid_label_mode: () => choice(kw('SRTANDARD'), kw('GBCD')),

    gcos_file_label_name: () => choice(
      kw('BEGINNING-FILE-LABEL'), kw('BEGINNING-TAPE-LABEL'),
      kw('ENDING-FILE-LABEL'), kw('ENDING-TAPE-LABEL'),
    ),

    gcos_computer_model: ($) => seq(
      field('series', $.gcos_computer_series),
      field('level', $.gcos_computer_level),
    ),

    gcos_computer_series: () => reserved('HIS-SERIES-60'),
    gcos_computer_level: () => choice(kw('LEVEL-66-ASCII'), kw('LEVEL-66-ASKII')),

    data_division: ($) => prec.right(seq(
      choice(
        seq(
          $._DATA, $._DIVISION, '.',
          // GCOS allows SUB-SCHEMA before FILE; both orders occur in the inventory.
          choice(
            seq($.gcos_subschema_section, optional($.file_section)),
            seq($.file_section, optional(choice($.database_section, $.gcos_subschema_section))),
            optional($.database_section),
          ),
        ),
        $.gcos_implicit_data_header,
      ),
      choice(
        seq(
          optional($.working_storage_section),
          optional($.local_storage_section),
          optional($.linkage_section),
          optional($.gcos_communication_section),
          optional($.report_section),
          optional($.screen_section),
        ),
        seq(
          $.linkage_section,
          $.working_storage_section,
          optional($.local_storage_section),
          optional($.gcos_communication_section),
          optional($.report_section),
          optional($.screen_section),
        ),
      ),
    )),

    gcos_implicit_data_header: ($) => seq($.gcos_subschema_section, optional($.file_section)),

    gcos_subschema_section: ($) => prec.right(seq(
      kw('SUB-SCHEMA'), $._SECTION, '.',
      repeat1(field('binding', $.gcos_database_binding)),
    )),

    gcos_database_binding: ($) => seq(
      $._DB,
      field('subschema', $.qualified_word),
      $._gcos_within,
      field('schema', $.qualified_word),
      '.',
    ),

    _string: ($, original) => choice(
      original, $.gcos_numeric_character_literal, $.gcos_mixed_character_literal,
      $.gcos_continued_character_literal,
    ),

    _usage: ($, original) => choice(original, $.gcos_db_key_usage, $.gcos_comp6_usage),

    gcos_db_key_usage: () => reserved('DB-KEY'),
    gcos_comp6_usage: () => kw('COMP-6'),

    _condition_name_entry: ($, original) => choice(original, $.gcos_numeric_condition_declaration),

    _data_division_entry: ($, original) => choice(original, prec(2, seq(
      alias($._condition_name_entry, $.data_description),
      $.gcos_condition_value_boundary,
    ))),

    _condition_name_value_item: ($, original) => choice(
      original,
      $.gcos_condition_left_margin_value,
      seq($.gcos_condition_list_inner_period, original),
    ),

    gcos_numeric_condition_declaration: ($) => prec.right(4, seq(
      alias($.level_number_88, $.level_number),
      field('name', $.gcos_numeric_condition_name),
      optional($.picture_clause),
      alias($._condition_name_value_clause, $.value_clause),
    )),

    gcos_numeric_condition_name: () => token(prec(1, /88-[0-9]+/)),

    gcos_communication_section: ($) => prec.right(seq(
      kw('COMMUNICATION'), $._SECTION, '.',
      repeat1(choice(
        field('descriptor', $.gcos_communication_descriptor),
        field('copy', $.gcos_communication_copy),
      )),
    )),

    gcos_communication_copy: ($) => seq($.copy_statement, $._data_period),

    gcos_communication_descriptor: ($) => seq(
      kw('CD'), field('name', $.qualified_word), $._FOR,
      field('direction', $.gcos_communication_direction),
      repeat(choice(
        $.gcos_text_length_clause,
        $.gcos_status_key_clause,
        $.gcos_destination_count_clause,
        $.gcos_destination_clause,
      )),
      '.',
    ),

    gcos_communication_direction: () => choice(kw('INPUT'), kw('OUTPUT')),

    gcos_text_length_clause: ($) => seq(reserved('TEXT'), $._LENGTH, optional($._IS), field('target', $.qualified_word)),
    gcos_status_key_clause: ($) => seq($._STATUS, $._KEY, optional($._IS), field('target', $.qualified_word)),
    gcos_destination_count_clause: ($) => seq(reserved('DESTINATION'), reserved('COUNT'), optional($._IS), field('target', $.qualified_word)),
    gcos_destination_clause: ($) => seq(reserved('DESTINATION'), optional($._IS), field('target', $.qualified_word)),

    report_section: ($, original) => choice(original, $.gcos_report_section),

    gcos_report_section: ($) => prec.right(seq(
      $._REPORT, $._SECTION, '.',
      repeat1(field('report', $.gcos_report_description)),
    )),

    gcos_report_description: ($) => prec.right(seq(
      kw('RD'), field('name', $.qualified_word),
      optional(reportDescriptionClauses([
        $.gcos_report_controls, $.gcos_report_page_layout, $.gcos_report_code_clause,
      ])),
      '.',
      repeat(field('entry', $.gcos_report_entry)),
    )),

    gcos_report_controls: ($) => prec.right(seq(
      choice(reserved('CONTROL'), reserved('CONTROLS')),
      optional(choice($._IS, $._ARE)),
      repeat1(field('control', choice($.gcos_report_final_control, $.qualified_word))),
    )),

    gcos_report_final_control: () => reserved('FINAL'),

    gcos_report_page_layout: ($) => prec.right(seq(
      reserved('PAGE'), choice(kw('LIMIT'), kw('LIMITS')),
      optional(choice($._IS, $._ARE)), field('lines', $.integer), optional($._LINES),
      ...[$._gcos_heading_boundary, $._gcos_first_detail_boundary,
        $._gcos_last_detail_boundary, $._gcos_footing_boundary]
        .map((boundary) => optional(field('boundary', alias(boundary, $.gcos_report_page_boundary)))),
    )),

    _gcos_heading_boundary: ($) => reportBoundary($, $._gcos_heading_kind),
    _gcos_first_detail_boundary: ($) => reportBoundary($, $._gcos_first_detail_kind),
    _gcos_last_detail_boundary: ($) => reportBoundary($, $._gcos_last_detail_kind),
    _gcos_footing_boundary: ($) => reportBoundary($, $._gcos_footing_kind),

    _gcos_heading_kind: () => kw('HEADING'),
    _gcos_first_detail_kind: () => seq(kw('FIRST'), kw('DETAIL')),
    _gcos_last_detail_kind: () => seq(kw('LAST'), kw('DETAIL')),
    _gcos_footing_kind: () => kw('FOOTING'),

    gcos_report_code_clause: ($) => seq(
      reserved('CODE'), optional($._IS), field('code', $._literal),
    ),

    gcos_report_entry: ($) => choice(
      seq(
        field('level', alias(/0?1/, $.level_number)),
        optional(field('name', $.entry_name)),
        repeat($._gcos_report_entry_clause),
        choice(
          seq($.gcos_report_type_clause, $._gcos_report_entry_tail),
          seq($._gcos_report_data_clause, repeat($._gcos_report_entry_clause),
            $.gcos_report_type_clause, repeat($._gcos_report_entry_clause), $._gcos_report_entry_end),
        ),
      ),
      seq(
        field('level', alias(/0?[2-9]|[1-4][0-9]/, $.level_number)),
        optional(field('name', $.entry_name)),
        choice(
          seq(repeat1($._gcos_report_entry_clause), $._gcos_report_entry_end),
          seq(repeat($._gcos_report_entry_clause), $._gcos_report_data_end),
        ),
      ),
    ),

    _gcos_report_entry_end: ($) => choice($._data_period, $.gcos_report_margin_period),

    _gcos_report_entry_tail: ($) => seq(
      repeat($._gcos_report_entry_clause),
      choice($._gcos_report_entry_end, $._gcos_report_data_end),
    ),

    _gcos_report_data_end: ($) => choice(
      seq($._gcos_report_data_clause, repeat($._gcos_report_entry_clause), $._gcos_report_entry_end),
      seq(choice($.gcos_report_source_clause, $.gcos_report_value_clause), $.gcos_report_implicit_boundary),
    ),

    _gcos_report_data_clause: ($) => choice(
      $.gcos_report_source_clause, $.gcos_report_sum_clause, $.gcos_report_value_clause,
    ),

    _gcos_report_entry_clause: ($) => choice(
      $.gcos_report_line_clause, $.gcos_report_column_clause,
      $.gcos_report_next_group_clause,
      $.gcos_report_reset_clause, $.gcos_report_group_indicate,
      $.picture_clause, $.usage_clause, $.justified_clause,
      $.sign_clause, $.blank_clause, $.occurs_clause,
    ),

    gcos_report_type_clause: ($) => seq(
      reserved('TYPE'), optional($._IS),
      choice(
        field('kind', $.gcos_report_group_kind),
        seq(
          field('kind', alias($._gcos_control_group_kind, $.gcos_report_group_kind)),
          optional(field('control', choice($.gcos_report_final_control, $.qualified_word))),
        ),
      ),
    ),

    gcos_report_group_kind: () => choice(
      kw('DETAIL'), kw('DE'),
      seq(kw('PAGE'), choice(kw('HEADING'), kw('FOOTING'))), kw('PH'), kw('PF'),
      seq(kw('OVERFLOW'), choice(kw('HEADING'), kw('FOOTING'))), kw('OH'), kw('OV'),
      seq(kw('REPORT'), choice(kw('HEADING'), kw('FOOTING'))), kw('RH'), kw('RF'),
    ),

    _gcos_control_group_kind: () => choice(
      seq(kw('CONTROL'), choice(kw('HEADING'), kw('FOOTING'))), kw('CH'), kw('CF'),
    ),

    gcos_report_line_clause: ($) => seq(
      reserved('LINE'), optional(kw('NUMBER')), optional($._IS),
      field('position', $.gcos_report_position),
    ),

    gcos_report_column_clause: ($) => seq(
      reserved('COLUMN'), optional(kw('NUMBER')), optional($._IS),
      field('position', alias($._gcos_report_absolute_column, $.gcos_report_position)),
    ),

    _gcos_report_absolute_column: ($) => field('absolute', alias(/[0-9]*[1-9][0-9]*/, $.integer)),

    gcos_report_position: ($) => choice(
      field('absolute', $.integer),
      seq(kw('PLUS'), field('relative', $.integer)),
      $.gcos_next_page,
    ),

    gcos_next_page: () => seq(kw('NEXT'), kw('PAGE')),

    gcos_report_next_group_clause: ($) => seq(
      reserved('NEXT'), kw('GROUP'), optional($._IS), field('position', $.gcos_report_position),
    ),

    gcos_report_source_clause: ($) => seq(
      reserved('SOURCE'), optional($._IS),
      choice(
        seq(field('selection', $.gcos_selected_source), field('source', $._identifier)),
        field('source', choice($._identifier, $._literal)),
      ),
    ),

    gcos_report_value_clause: ($) => seq(
      $._VALUE, optional($._IS), field('value', $._literal),
    ),

    gcos_report_sum_clause: ($) => prec.right(seq(
      reserved('SUM'), repeat1(field('source', $._identifier)),
      optional(seq(reserved('UPON'), repeat1(field('group', $.qualified_word)))),
    )),

    gcos_report_reset_clause: ($) => seq(
      reserved('RESET'), optional($._ON), field('control', choice($.gcos_report_final_control, $.qualified_word)),
    ),

    gcos_report_group_indicate: () => seq(reserved('GROUP'), kw('INDICATE')),

    _statement: ($, original) => choice(
      original,
      $.gcos_ready_statement, $.gcos_find_statement,
      prec.right(seq($.gcos_get_statement, optional($.gcos_orphan_display_operands))),
      $.gcos_store_statement, $.gcos_modify_statement, $.gcos_erase_statement,
      $.gcos_connect_statement, $.gcos_disconnect_statement, $.gcos_finish_statement,
      $.gcos_send_statement, $.gcos_receive_statement,
      $.gcos_initiate_report, $.gcos_generate_report, $.gcos_terminate_report,
      $.gcos_examine_statement,
    ),

    gcos_ready_statement: ($) => prec.right(seq(
      reserved('READY'),
      repeat1(field('area', $.qualified_word)),
      optional($.gcos_usage_mode_clause),
    )),

    gcos_usage_mode_clause: ($) => seq(
      choice(reserved('USAGE-MODE'), seq(reserved('USAGE'), kw('MODE'))),
      optional($._IS),
      field('mode', $.gcos_usage_mode),
    ),

    gcos_usage_mode: () => choice(kw('UPDATE'), kw('RETRIEVAL')),

    gcos_find_statement: ($) => prec.right(seq(
      reserved('FIND'),
      choice(
        $.gcos_find_owner,
        $.gcos_find_navigation,
        seq(
          optional(field('record', $.qualified_word)),
          $.gcos_db_key_clause,
        ),
        seq(
          field('record', $.qualified_word),
          choice($.gcos_within_clause, $.gcos_using_key_clause),
        ),
      ),
      optional($.gcos_retaining_currency_clause),
    )),

    gcos_find_owner: ($) => seq(
      reserved('OWNER'),
      optional(field('record', $.qualified_word)),
      $.gcos_within_clause,
    ),

    gcos_find_navigation: ($) => seq(
      field('position', $.gcos_find_position),
      choice(
        seq(
          field('record', $.qualified_word),
          optional(choice($.gcos_within_clause, $.gcos_using_key_clause)),
        ),
        $.gcos_within_clause,
        $.gcos_using_key_clause,
      ),
    ),

    gcos_find_position: () => choice(
      ...['ANY', 'CURRENT', 'FIRST', 'NEXT', 'PRIOR', 'LAST'].map(reserved),
    ),

    gcos_within_clause: ($) => seq(
      $._gcos_within, field('context', $.qualified_word),
    ),

    _gcos_within: () => reserved('WITHIN'),

    gcos_db_key_clause: ($) => seq(
      reserved('DB-KEY'), optional($._IS), field('key', $.qualified_word),
    ),

    gcos_using_key_clause: ($) => seq(
      $._USING, field('key', $.qualified_word),
    ),

    gcos_retaining_currency_clause: ($) => seq(
      kw('RETAINING'), kw('CURRENCY'), field('scope', $.qualified_word),
    ),

    gcos_get_statement: ($) => prec.right(seq(
      reserved('GET'),
      optional(seq(
        repeat1(field('item', $.qualified_word)),
        optional(seq($._TO, field('target', $.qualified_word))),
      )),
    )),

    gcos_store_statement: ($) => seq(reserved('STORE'), field('record', $.qualified_word)),

    gcos_modify_statement: ($) => prec.right(seq(
      reserved('MODIFY'), field('record', $.qualified_word),
      optional(choice(
        repeat1(field('item', $.qualified_word)),
        $.gcos_modify_selection,
      )),
    )),

    gcos_modify_selection: ($) => prec.right(seq(
      field('mode', $.gcos_modify_mode),
      repeat1(field('item', $.qualified_word)),
    )),

    gcos_modify_mode: () => choice(reserved('INCLUDING'), reserved('ONLY')),

    gcos_erase_statement: ($) => prec.right(seq(
      reserved('ERASE'), field('record', $.qualified_word),
      optional($.gcos_erase_members_clause),
    )),

    gcos_erase_members_clause: ($) => seq(
      optional(kw('INCLUDING')), kw('ALL'), optional(field('scope', $.gcos_erase_scope)),
    ),

    gcos_erase_scope: () => choice(kw('MEMBERSHIP'), kw('MEMBERS')),

    gcos_connect_statement: ($) => seq(
      reserved('CONNECT'), optional(field('record', $.qualified_word)),
      field('direction', $.gcos_set_direction), field('set', $.qualified_word),
    ),

    gcos_disconnect_statement: ($) => seq(
      reserved('DISCONNECT'), field('record', $.qualified_word),
      field('direction', $.gcos_set_direction), field('set', $.qualified_word),
    ),

    gcos_set_direction: ($) => choice($._TO, $._FROM, $._gcos_within),

    gcos_finish_statement: ($) => prec.right(seq(
      reserved('FINISH'), optional(field('area', $.qualified_word)),
    )),

    gcos_send_statement: ($) => prec.right(seq(
      reserved('SEND'), field('descriptor', $.qualified_word),
      $._FROM, field('message', $.qualified_word),
      optional(seq(optional(choice($._WITH, kw('WHIT'))), field('delimiter', $.gcos_message_delimiter))),
    )),

    gcos_message_delimiter: () => choice(kw('EGI'), kw('EMI'), kw('ESI')),

    gcos_receive_statement: ($) => prec.right(seq(
      reserved('RECEIVE'), field('descriptor', $.qualified_word),
      field('unit', $.gcos_receive_unit), $._INTO, field('target', $.qualified_word),
      optional(field('no_data', $.gcos_receive_no_data)),
    )),

    gcos_receive_unit: () => choice(reserved('MESSAGE'), reserved('SEGMENT')),

    gcos_receive_no_data: ($) => prec.right(seq(
      reserved('NO'), $._DATA, repeat1(field('body', $._statement)),
    )),

    gcos_initiate_report: ($) => prec.right(seq(reserved('INITIATE'), repeat1(field('report', $.qualified_word)))),
    gcos_generate_report: ($) => seq(reserved('GENERATE'), field('group', $.qualified_word)),
    gcos_terminate_report: ($) => prec.right(seq(reserved('TERMINATE'), repeat1(field('report', $.qualified_word)))),

    _NOT_EQUAL: ($, original) => choice(original, token(prec(3, '<>'))),

    _CHARACTERS: ($, original) => choice(original, kw('CHARACTERES')),
    _RECORDS: ($, original) => choice(original, kw('RECORS')),

    _expr_is: ($, original) => choice(original, $.gcos_set_empty_condition),

    expr: ($) => choice(
      prec.right(3, seq($.NOT, $.expr)),
      ...[
        [$.AND, 2], [$.OR, 1],
      ].flatMap(([operator, priority]) => [$.expr, $.gcos_abbreviated_relation]
        .map((right) => prec.left(priority, seq($.expr, operator, right)))),
      prec.left(1, seq($.expr, $.OR, alias($._gcos_abbreviated_and, $.expr))),
      $._expr_bool,
      seq('(', $.expr, ')'),
    ),

    // The omitted subject is legal here, but not at the start of an IF.
    _gcos_abbreviated_and: ($) => choice(...[
      $.gcos_abbreviated_relation, alias($._gcos_abbreviated_and, $.expr),
    ].flatMap((left) => [$.expr, $.gcos_abbreviated_relation, $._gcos_numeric_condition]
      .map((right) => prec.left(2, seq(left, $.AND, right))))),

    gcos_abbreviated_relation: ($) => prec(-1, seq(
      field('operator', $._comparator),
      field('right', $._comparison_operand),
    )),

    _expr_compare: ($) => choice(
      $.gcos_explicit_literal_relation,
      prec.left(-1, seq($._expr_calc, $._comparator, $._comparison_operand)),
    ),

    gcos_explicit_literal_relation: ($) => prec.left(2, seq(
      field('left', $._string),
      field('operator', $._comparator),
      field('right', $._comparison_operand),
    )),
    if_header: ($) => prec(1, seq(
      choice($._IF, $.legacy_fi_if_keyword),
      field('condition', choice(
        $.legacy_not_literal_condition, $.unbalanced_boolean_condition,
        $.expr, $.unbalanced_parenthesized_condition, $._gcos_numeric_condition,
      )),
      optional($._THEN),
    )),

    else_if_header: ($) => prec.right(1, seq(
      $._ELSE, $._IF,
      field('condition', choice(
        $.unbalanced_boolean_condition, $.expr,
        $.unbalanced_parenthesized_condition, $._gcos_numeric_condition,
      )),
      optional($._THEN),
    )),

    _gcos_numeric_condition: ($) => choice(
      $.gcos_numeric_condition_reference,
      prec.right(3, seq($.NOT, $._gcos_numeric_condition)),
      seq('(', $._gcos_numeric_condition, ')'),
      $.gcos_numeric_boolean_expression,
    ),

    gcos_numeric_boolean_expression: ($) => choice(...[
      [$.AND, 2], [$.OR, 1],
    ].flatMap(([operator, priority]) => [
      [$._gcos_numeric_condition, $._gcos_numeric_condition],
      [$._gcos_numeric_condition, $.expr],
      [$._gcos_numeric_condition, $.gcos_abbreviated_relation],
      [$.expr, $._gcos_numeric_condition],
      ...(priority === 1 ? [[$._gcos_numeric_condition, alias($._gcos_abbreviated_and, $.expr)]] : []),
    ].map(([left, right]) => prec.left(priority, seq(
      field('left', left), field('operator', operator), field('right', right),
    ))))),

    gcos_set_empty_condition: ($) => prec(1, seq(
      field('set', $._expr_calc), $._IS,
      field('test', choice($.gcos_set_empty, $.gcos_set_not_empty)),
    )),

    gcos_set_empty: () => reserved('EMPTY'),
    // Match the full predicate so NOT NUMERIC still uses the base class token.
    gcos_set_not_empty: () => token(prec(2, /[Nn][Oo][Tt][ \t]+[Ee][Mm][Pp][Tt][Yy]/)),

    gcos_examine_statement: ($) => seq(
      reserved('EXAMINE'), field('target', $._identifier),
      $._REPLACING, $.ALL, field('pattern', $._x), $._BY, field('replacement', $._x),
    ),

    end_program: ($, original) => choice(original, $.gcos_end_cobol),

    gcos_end_cobol: ($) => seq($._END, kw('COBOL'), '.'),

    // CURRENT in FIND must not consume the prefix of this intrinsic.
    _CURRENT_DATE_FUNC: () => token(prec(2, choice(kw('CURRENT-DATE'), kw('CURRENT-DATE-FUNC')))),
  },
});
