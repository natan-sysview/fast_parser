const keyword = word => new RegExp([...word].map(c => /[A-Z]/.test(c) ? `[${c}${c.toLowerCase()}]` : c === '*' ? '\\*' : c).join(''));

const doGroup = ($, start) => seq(
  field('start', start),
  repeat1($._newline),
  repeat(seq(field('body', $._statement), repeat1($._newline))),
  field('end', $.end_do),
);

const wrappedCommand = ($, key) => seq(keyword(key), '(', $.command, ')');
const parameter = (key, value) => seq(keyword(key), '(', value, ')');
const typedParameter = ($, keys, value) => seq(
  field('keyword', alias(Array.isArray(keys) ? choice(...keys.map(keyword)) : keyword(keys), $.name)),
  field('value', value),
);
const areaArguments = ($, key, role, value) => {
  const namedArea = seq(keyword('DTAARA'), $.data_area_reference);
  const namedValue = field(role, parameter(key, value));
  return choice(
    seq(field('area', choice(namedArea, $.data_area_reference, alias($._bare_data_area, $.data_area_reference))),
      choice(namedValue, field(role, value))),
    seq(namedValue, field('area', namedArea)),
  );
};
const permutations = items => items.length <= 1 ? [items] : items.flatMap((item, i) =>
  permutations(items.filter((_, j) => i !== j)).map(rest => [item, ...rest]));
const namedParameters = (required, optionalParameter) => choice(
  ...[...permutations(required), ...permutations([...required, optionalParameter])].map(parts => seq(...parts)),
);
const selectGroup = ($, start) => seq(
  start, repeat1($._newline),
  repeat1(seq(field('case', $.when_clause), repeat1($._newline))),
  optional(seq(field('otherwise', $.otherwise_clause), repeat1($._newline))),
  field('end', $.end_select),
);
const conditionalAction = $ => choice(
  seq(field('condition', $._condition), optional(field('consequence', choice(
    alias($._then_do_group, $.do_group), alias($._then_select_group, $.select_group),
    $.command, seq('(', $.command, ')'), wrappedThen($),
  )))),
  seq(field('consequence', wrappedThen($)), field('condition', namedCondition($))),
  field('consequence', choice(
    alias($._reordered_then_do_group, $.do_group),
    alias($._reordered_then_select_group, $.select_group),
  )),
);
const wrappedThen = $ => parameter('THEN', optional($.command));
const namedCondition = $ => seq(keyword('COND'), $.parenthesized_expression);
const parameterMessageList = $ => seq(keyword('MSGID'), $.message_list);
const monitorTail = $ => seq(
  optional(seq(field('comparison', $._monitor_comparison),
    optional(field('handler', choice(
      alias($._positional_monitor_do_group, $.do_group),
      alias($._positional_monitor_select_group, $.select_group),
      seq('(', $.command, ')'),
    ))))),
  repeat($._named_monitor_option),
);
const decimal = String.raw`(?:[0-9]+(?:\.[0-9]*)?|\.[0-9]+)(?:[Ee][+-]?[0-9]+)?`;
// Preserve the observed national letter in decoded CL variable names.
const variableCharacters = String.raw`[A-Za-z0-9_#$@.\u00D1\u00F1]+`;
const variable = new RegExp(`&${variableCharacters}`);
const continuedVariable = new RegExp(String.raw`&${variableCharacters}(?:\+[ \t]*\r?\n[ \t]*${variableCharacters}|-[ \t]*\r?\n${variableCharacters})+`);
const concatenationOperator = () => choice('||', '|>', '|<', '!!', '!>', '!<', ...['*CAT', '*BCAT', '*TCAT'].map(keyword));
const binaryOperator = ($, priority, operator, operand) => prec.left(priority, seq(
  field('left', operand), field('operator', alias(operator, $.operator)), field('right', operand),
));

module.exports = grammar({
  name: 'cl',

  extras: $ => [/[ \t\f\v]+/, $.comment, $.continuation],
  conflicts: $ => [
    [$.monitored_statement], [$.procedure_monitors],
    [$.if_statement, $.conditional_chain], [$.conditional_chain],
    [$.if_statement, $._chain_alternative],
    [$.command, $._embedded_if_command], [$._then_do_inner, $._nested_then_do_wrapper],
    [$.command, $._monitored_target], [$.command, $._declaration_command], [$.command, $._monitor_command],
    [$._statement, $._scoped_monitor],
    [$._pc_document_atom, $._value],
    [$._job_reference_parts, $._job_component],
  ],

  rules: {
    source_file: $ => seq(
      repeat($._newline),
      optional(choice($.program, $._implicit_prologue, $._body)),
      optional(seq($.legacy_eof_marker, repeat($._newline))),
    ),

    program: $ => seq($.program_start, optional(seq(repeat1($._newline), optional(choice(
      $._body,
      $._implicit_prologue,
      seq($.procedure_monitors, optional(seq(repeat1($._newline), optional($._body)))),
    ))))),
    _implicit_prologue: $ => seq(
      repeat1(seq(alias($._declaration_command, $.command), repeat1($._newline))),
      $.procedure_monitors,
      optional(seq(repeat1($._newline), optional($._body))),
    ),
    procedure_monitors: $ => prec.dynamic(2, seq(
      $._scoped_monitor,
      repeat($._following_monitor),
    )),

    program_start: $ => seq(
      optional(field('label', $.label)),
      keyword('PGM'),
      optional(field('parameters', choice($.variable, $.program_parameters, seq(keyword('PARM'), $.program_parameters)))),
    ),
    late_program_start: $ => $.program_start,
    program_parameters: $ => seq('(', repeat(field('variable', $.variable)), ')'),
    program_end: $ => seq(
      optional(field('label', $.label)),
      keyword('ENDPGM'),
    ),

    _body: $ => choice(
      $._program_tail,
      seq(
        $._statement,
        repeat(seq(repeat1($._newline), choice($.late_program_start, $._statement))),
        optional(seq(repeat1($._newline), optional($._program_tail))),
      ),
    ),

    _program_tail: $ => seq(
      $.program_end,
      optional(seq(repeat1($._newline), optional($.post_program_source))),
    ),

    post_program_source: $ => seq(
      choice($._statement, $.program_end),
      repeat(seq(repeat1($._newline), choice($._statement, $.program_end))),
      repeat($._newline),
    ),

    _statement: $ => choice(
      $.do_group, $.select_group, $.subroutine, $.monitored_statement, $.command, $.label, $.legacy_terminator,
    ),
    legacy_terminator: $ => prec(-1, seq(
      optional(field('label', $.label)),
      field('name', alias(choice(keyword('ENDDO'), keyword('ENDSELECT'), keyword('ENDSUBR')), $.name)),
    )),

    _command_prefix: $ => choice(
      seq($.command_prompt, optional(field('label', $.label))),
      seq(field('label', $.label), optional($.command_prompt)),
    ),
    command: $ => seq(optional($._command_prefix),
      choice(
        $.if_statement, $.conditional_chain, $.else_statement, $.goto_statement, $.subroutine_call, $.subroutine_return,
        field('name', alias(keyword('RETURN'), $.name)),
        $._declaration, $.message_monitor, $._monitorable_payload,
      ),
    ),
    _declaration: $ => choice($.variable_declaration, $.file_declaration),
    _declaration_command: $ => seq(optional($._command_prefix), $._declaration),
    _monitorable_payload: $ => choice(
      $.assignment, $.program_call, $.program_transfer, $.procedure_call, $.submit_job, $.schedule_job, $._database_override,
      $.retrieve_data_area, $.change_data_area, $._send_program_message, $._object_lock_command, $._open_query_file,
      $._receive_message, $._retrieve_message, $._copy_file, $._run_query, $._add_logical_member, $._start_query_management,
      $._convert_date, $._change_library_list, $._add_library_entry, $._delete_override, $._copy_to_document, $._create_physical_file,
      $._copy_spooled_file, $._delete_spooled_file, $._display_job, $._send_user_message,
      $._display_to_file, $._send_network_file,
      seq(field('name', choice($.name, $.qualified_name)), repeat(field('argument', $._argument))),
    ),
    _monitored_target: $ => seq(optional($._command_prefix), $._monitorable_payload),
    _monitor_command: $ => seq(optional($._command_prefix), $.message_monitor),
    monitored_statement: $ => prec.dynamic(2, seq(
      field('statement', alias($._monitored_target, $.command)),
      repeat1($._following_monitor),
    )),
    _following_monitor: $ => prec.dynamic(1, seq(
      repeat1($._newline), $._scoped_monitor,
    )),
    _scoped_monitor: $ => seq(
      repeat(seq(field('label', $.label), repeat1($._newline))),
      field('monitor', alias($._monitor_command, $.command)),
    ),

    if_statement: $ => seq(
      $._if_head,
      optional(prec.dynamic(1, seq(repeat1($._newline), field('alternative', $.else_statement)))),
    ),
    _if_head: $ => seq(field('name', alias(keyword('IF'), $.name)), conditionalAction($)),
    conditional_chain: $ => choice(
      prec.dynamic(3, seq(
        field('head', alias($._nested_if_head, $.if_statement)),
        repeat1($._chain_alternative),
      )),
      prec.dynamic(2, seq(
        field('head', alias($._if_head, $.if_statement)),
        $._chain_alternative, repeat1($._chain_alternative),
      )),
    ),
    _chain_alternative: $ => prec.dynamic(1, seq(repeat1($._newline), field('alternative', $.else_statement))),
    _nested_if_head: $ => seq(field('name', alias(keyword('IF'), $.name)), choice(
      seq(field('condition', $._condition), field('consequence', choice(
        $._embedded_if,
        seq(optional(keyword('THEN')), '(', $._embedded_if, ')'),
        alias($._nested_then_do_group, $.do_group),
      ))),
      seq(field('consequence', parameter('THEN', $._embedded_if)), field('condition', namedCondition($))),
    )),
    _embedded_if: $ => alias($._embedded_if_command, $.command),
    _embedded_if_command: $ => seq(optional($._command_prefix), $.if_statement),
    _nested_then_do_group: $ => doGroup($, alias($._nested_then_do_wrapper, $.wrapped_do_header)),
    _nested_then_do_wrapper: $ => seq(optional(keyword('THEN')), '(', field('header', $.nested_if_do_header), ')'),
    _condition: $ => choice($.variable, $.number, $.string, $.special_value, $.parenthesized_expression,
      namedCondition($)),

    select_group: $ => selectGroup($, seq(
      optional(field('label', $.label)),
      keyword('SELECT'),
    )),
    _then_select_group: $ => selectGroup($,
      choice(keyword('SELECT'), seq(optional(keyword('THEN')), '(', keyword('SELECT'), ')'))),
    _monitor_select_group: $ => selectGroup($, parameter('EXEC', keyword('SELECT'))),
    _positional_monitor_select_group: $ => selectGroup($, seq('(', keyword('SELECT'), ')')),
    _reordered_then_select_group: $ => selectGroup($,
      field('start', alias($._reordered_then_select_header, $.reordered_then_header))),
    _reordered_then_select_header: $ => seq(
      parameter('THEN', keyword('SELECT')), field('condition', namedCondition($)),
    ),
    _reordered_monitor_select_group: $ => selectGroup($,
      field('start', alias($._reordered_monitor_select_header, $.reordered_monitor_header))),
    _reordered_monitor_select_header: $ => seq(parameter('EXEC', keyword('SELECT')), $._monitor_header_suffix),
    when_clause: $ => seq(keyword('WHEN'), conditionalAction($)),
    otherwise_clause: $ => seq(keyword('OTHERWISE'), optional(field('alternative', choice(
      alias($._else_do_group, $.do_group), $.command, seq('(', $.command, ')'), wrappedCommand($, 'CMD'),
    )))),
    end_select: $ => seq(optional(field('label', $.label)), keyword('ENDSELECT')),

    subroutine: $ => seq(
      optional(field('label', $.label)),
      keyword('SUBR'), field('name', $._subroutine_name), repeat1($._newline),
      repeat(seq(field('body', $._statement), repeat1($._newline))),
      field('end', $.end_subroutine),
    ),
    _subroutine_name: $ => choice($.name, parameter('SUBR', $.name), seq('(', $.name, ')')),
    end_subroutine: $ => seq(
      optional(field('label', $.label)), keyword('ENDSUBR'),
      optional(field('value', parameter('RTNVAL', choice($.number, $.variable)))),
    ),
    subroutine_call: $ => seq(
      field('name', alias(keyword('CALLSUBR'), $.name)),
      field('target', $._subroutine_name),
      optional(field('result', parameter('RTNVAL', $.variable))),
    ),
    subroutine_return: $ => seq(
      field('name', alias(keyword('RTNSUBR'), $.name)),
      optional(field('value', parameter('RTNVAL', choice($.number, $.variable)))),
    ),

    else_statement: $ => seq(
      field('name', alias(keyword('ELSE'), $.name)),
      optional(field('alternative', choice(
        alias($._else_do_group, $.do_group),
        $.command, seq('(', $.command, ')'), wrappedCommand($, 'CMD'),
      ))),
    ),

    do_group: $ => doGroup($, $.do_header),
    _then_do_group: $ => doGroup($, $._then_do_start),
    _reordered_then_do_group: $ => doGroup($, alias($._reordered_then_do_header, $.reordered_then_header)),
    _reordered_then_do_header: $ => seq(
      alias($._named_then_do_wrapper, $.wrapped_do_header),
      field('condition', namedCondition($)),
    ),
    _then_do_start: $ => choice(
      $.do_header,
      alias($._then_do_wrapper, $.wrapped_do_header),
    ),
    _then_do_wrapper: $ => seq(optional(keyword('THEN')), $._then_do_inner),
    _named_then_do_wrapper: $ => seq(keyword('THEN'), $._then_do_inner),
    _then_do_inner: $ => seq('(', field('header', choice($.do_header, $.nested_if_do_header)), ')'),
    nested_if_do_header: $ => seq(
      field('name', alias(keyword('IF'), $.name)),
      field('condition', $._condition),
      field('consequence', $._then_do_start),
    ),
    _else_do_group: $ => doGroup($, choice($.do_header, alias($._else_do_wrapper, $.wrapped_do_header))),
    _else_do_wrapper: $ => seq(optional(keyword('CMD')), '(', field('header', $.do_header), ')'),
    _monitor_do_group: $ => doGroup($, alias($._monitor_do_wrapper, $.wrapped_do_header)),
    _positional_monitor_do_group: $ => doGroup($, alias($._positional_monitor_do_wrapper, $.wrapped_do_header)),
    _reordered_monitor_do_group: $ => doGroup($, alias($._reordered_monitor_do_header, $.reordered_monitor_header)),
    _reordered_monitor_do_header: $ => seq(
      alias($._monitor_do_wrapper, $.wrapped_do_header), $._monitor_header_suffix,
    ),
    _monitor_do_wrapper: $ => seq(keyword('EXEC'), '(', field('header', $.do_header), ')'),
    _positional_monitor_do_wrapper: $ => seq('(', field('header', $.do_header), ')'),
    do_header: $ => seq(
      optional(field('label', $.label)),
      choice(
        field('name', alias(keyword('DO'), $.name)),
        seq(field('name', alias(choice(keyword('DOWHILE'), keyword('DOUNTIL')), $.name)),
            field('condition', $._condition)),
        seq(field('name', alias(keyword('DOFOR'), $.name)),
          choice(
            seq(field('variable', choice($.variable, parameter('VAR', $.variable))),
              field('initial', choice($._loop_value, parameter('FROM', $._loop_value))),
              field('limit', choice($._loop_value, parameter('TO', $._loop_value))),
              optional(field('step', choice($.number, parameter('BY', $.number))))),
            namedParameters([
              field('variable', parameter('VAR', $.variable)),
              field('initial', parameter('FROM', $._loop_value)),
              field('limit', parameter('TO', $._loop_value)),
            ], field('step', parameter('BY', $.number))),
          )),
      ),
    ),
    _loop_value: $ => choice($.number, $.variable),
    end_do: $ => seq(optional(field('label', $.label)), alias(keyword('ENDDO'), $.name)),

    assignment: $ => seq(
      field('name', alias(keyword('CHGVAR'), $.name)),
      choice(
        seq(field('target', choice($._assignment_target, seq(optional(keyword('VAR')), '(', $._assignment_target, ')'))),
            field('value', choice($._expression, seq(keyword('VALUE'), $.parenthesized_expression)))),
        seq(field('value', seq(keyword('VALUE'), $.parenthesized_expression)),
            field('target', parameter('VAR', $._assignment_target))),
      ),
    ),
    _assignment_target: $ => choice($.variable, $.builtin_function),

    retrieve_data_area: $ => seq(
      field('name', alias(keyword('RTVDTAARA'), $.name)),
      areaArguments($, 'RTNVAR', 'receiver', $.variable),
    ),
    change_data_area: $ => seq(
      field('name', alias(keyword('CHGDTAARA'), $.name)),
      areaArguments($, 'VALUE', 'value', choice($._expression, $.qualified_name, $.computed_qualified_name)),
    ),
    data_area_reference: $ => seq('(',
      field('object', choice($._data_area_object, seq('(', $._data_area_object, ')'))),
      optional(choice(field('segment', $.data_area_segment), field('scope', alias(keyword('*ALL'), $.special_value)))),
    ')'),
    _bare_data_area: $ => field('object', $._data_area_object),
    _data_area_object: $ => choice($._call_target, $.special_value),
    data_area_segment: $ => seq('(', field('start', $._offset), field('length', $._offset), ')'),
    _offset: $ => choice($.number, $.variable),

    program_call: $ => seq(
      field('name', alias(keyword('CALL'), $.name)),
      choice(
        seq(field('target', choice($._call_target, seq(optional(keyword('PGM')), '(', $._call_target, ')'))),
            optional(field('arguments', choice($.call_arguments, seq(keyword('PARM'), $.call_arguments), $.legacy_empty_call_parm)))),
        seq(field('arguments', seq(keyword('PARM'), $.call_arguments)),
            field('target', parameter('PGM', $._call_target))),
      ),
    ),
    _call_target: $ => choice($.name, $.variable, $.string, $.qualified_name, $.computed_qualified_name),
    program_transfer: $ => seq(
      field('name', alias(keyword('TFRCTL'), $.name)),
      choice(
        seq(field('target', choice($._call_target, seq(optional(keyword('PGM')), '(', $._call_target, ')'))),
          optional(choice(
            field('arguments', choice($.transfer_arguments, alias($._forwarded_variable, $.transfer_arguments))),
            alias(keyword('*N'), $.special_value), $._named_transfer_arguments,
          ))),
        seq($._named_transfer_arguments,
          field('target', parameter('PGM', $._call_target))),
      ),
    ),
    _named_transfer_arguments: $ => choice(
      field('arguments', seq(keyword('PARM'), $.transfer_arguments)),
      seq(keyword('PARM'), $._omitted_parameter_value),
    ),
    transfer_arguments: $ => seq('(', repeat1($._forwarded_variable), ')'),
    _forwarded_variable: $ => field('variable', choice($.variable, $.continued_variable)),
    call_arguments: $ => seq('(', repeat(choice(
      $._procedure_argument_value, $.qualified_name, $.computed_qualified_name, $.program_argument, $.legacy_call_plus,
    )), ')'),
    program_argument: $ => seq(
      '(', field('value', $._expression), optional(field('type', $.argument_type)), ')',
    ),
    legacy_call_plus: _ => '+',
    legacy_empty_call_parm: _ => keyword('PARM'),

    procedure_call: $ => seq(
      field('name', alias(keyword('CALLPRC'), $.name)),
      choice(
        seq(field('target', choice($._procedure_target, parameter('PRC', $._procedure_target))),
          optional(field('arguments', $.procedure_arguments)),
          optional(field('result', $._procedure_result)), repeat($._procedure_option)),
        seq(repeat1($._procedure_option), field('target', parameter('PRC', $._procedure_target)),
          repeat($._procedure_option)),
      ),
    ),
    _procedure_option: $ => choice(
      field('arguments', seq(keyword('PARM'), $.procedure_arguments)),
      field('result', parameter('RTNVAL', $._procedure_result)),
    ),
    _procedure_target: $ => choice($.name, $.string, $.variable),
    _procedure_result: $ => choice($.variable, $.special_value, $.builtin_function),
    procedure_arguments: $ => seq('(', repeat(choice($._procedure_argument_value, $.procedure_argument)), ')'),
    procedure_argument: $ => seq(
      '(',
      field('value', $._expression),
      optional(field('mode', alias(choice(keyword('*BYVAL'), keyword('*BYREF')), $.special_value))),
      optional(field('type', $.argument_type)),
      ')',
    ),
    _procedure_argument_value: $ => choice($.name, $.number, $.string, $.hex_string, $.variable, $.special_value, $.builtin_function),
    argument_type: $ => seq('(', field('type', $.special_value), repeat(field('length', $.number)), ')'),

    variable_declaration: $ => seq(
      field('name', alias(keyword('DCL'), $.name)),
      choice(
        seq(field('variable', choice($.variable, parameter('VAR', $.variable), seq('(', $.variable, ')'))),
          choice(
            seq(field('type', choice($.special_value, parameter('TYPE', $.special_value))),
              optional(seq(field('length', choice($.number, $.declaration_length)),
                optional(field('initial', $._value))))),
            $._declaration_attribute,
          )),
        seq(repeat1($._declaration_option), field('variable', parameter('VAR', $.variable))),
      ),
      repeat($._declaration_option),
    ),
    _declaration_option: $ => choice(
      field('type', parameter('TYPE', $.special_value)),
      $._declaration_attribute,
    ),
    _declaration_attribute: $ => choice(
      field('length', seq(keyword('LEN'), $.declaration_length)),
      field('initial', parameter('VALUE', $._value)),
      field('storage', parameter('STG', $.special_value)),
      field('base_pointer', parameter('BASPTR', $.variable)),
      field('address', seq(keyword('ADDRESS'), $.pointer_address)),
      field('defined_on', seq(keyword('DEFVAR'), $.defined_variable)),
    ),
    defined_variable: $ => seq('(', field('base', $.variable), optional(field('start', $.number)), ')'),
    pointer_address: $ => seq('(', choice(
      field('null', alias(keyword('*NULL'), $.special_value)),
      seq(field('base', $.variable), optional(field('offset', $.number))),
    ), ')'),
    declaration_length: $ => seq('(', field('size', $.number), optional(field('scale', $.number)), ')'),

    file_declaration: $ => seq(
      field('name', alias(keyword('DCLF'), $.name)),
      choice(
        seq(field('file', choice($._call_target, seq(optional(keyword('FILE')), '(', $._call_target, ')'))),
          optional(field('record_formats', $._value))),
        seq(repeat1($._file_declaration_option), field('file', parameter('FILE', $._call_target))),
      ),
      repeat($._file_declaration_option),
    ),
    _file_declaration_option: $ => choice(
      field('record_formats', seq(keyword('RCDFMT'), $.group)),
      field('open_id', parameter('OPNID', $.name)),
      ...['ALWVARLEN', 'ALWNULL', 'ALWGRAPHIC', 'DCLBINFLD'].map(key =>
        alias(seq(field('keyword', alias(keyword(key), $.name)), field('value', $.group)), $.keyword_parameter)),
    ),

    submit_job: $ => seq(
      field('name', alias(keyword('SBMJOB'), $.name)),
      repeat(choice(field('submitted_command', wrappedCommand($, 'CMD')), field('argument', $._argument))),
    ),

    schedule_job: $ => choice(
      seq(field('name', alias(keyword('ADDJOBSCDE'), $.name)), choice(
        seq(field('job', $._schedule_name), optional(choice(
          seq('(', field('scheduled_command', $.command), ')', repeat($._schedule_argument)),
          seq($._first_schedule_keyword, repeat($._schedule_argument)),
        ))),
        optional(seq($._first_schedule_keyword, repeat($._schedule_argument))),
      )),
      seq(field('name', alias(keyword('CHGJOBSCDE'), $.name)), repeat($._schedule_argument)),
    ),
    _schedule_name: $ => choice($.name, $.variable, alias(keyword('*JOBD'), $.special_value), alias(keyword('CMD'), $.name)),
    // An adjacent parenthesis starts a keyword value; a separated one can start positional CMD.
    _first_schedule_keyword: $ => choice(
      field('scheduled_command', seq(keyword('CMD'), token.immediate('('), $.command, ')')),
      field('argument', alias($._adjacent_keyword_parameter, $.keyword_parameter)),
    ),
    _adjacent_keyword_parameter: $ => seq(
      optional($.parameter_prompt), field('keyword', $.name),
      field('value', alias($._immediate_group, $.group)),
    ),
    _immediate_group: $ => seq(token.immediate('('), repeat(choice($._value, $.operator, ',')), ')'),
    _schedule_argument: $ => choice(field('scheduled_command', wrappedCommand($, 'CMD')), field('argument', $._argument)),

    goto_statement: $ => seq(
      field('name', alias(keyword('GOTO'), $.name)),
      field('target', choice($.name, seq(optional(keyword('CMDLBL')), '(', $.name, ')'))),
    ),

    message_monitor: $ => seq(
      field('name', alias(keyword('MONMSG'), $.name)),
      choice(
        seq(field('messages', choice($.name, $.message_list)), monitorTail($)),
        seq(optional($._monitor_named_comparison), choice(
          seq(field('messages', parameterMessageList($)), monitorTail($)),
          seq(field('handler', wrappedCommand($, 'EXEC')), $._monitor_header_suffix),
          field('handler', choice(
            alias($._reordered_monitor_do_group, $.do_group),
            alias($._reordered_monitor_select_group, $.select_group),
          )),
        ))),
    ),
    _monitor_header_suffix: $ => choice(
      seq($._monitor_named_comparison, field('messages', parameterMessageList($))),
      seq(field('messages', parameterMessageList($)), optional($._monitor_named_comparison)),
    ),
    _monitor_comparison: $ => choice($.string, $.special_value, $.name, $.number, $.hex_string),
    _monitor_named_comparison: $ => field('comparison', parameter('CMPDTA', $._value)),
    _named_monitor_option: $ => choice(
      $._monitor_named_comparison,
      field('handler', choice(
        alias($._monitor_do_group, $.do_group),
        alias($._monitor_select_group, $.select_group),
        wrappedCommand($, 'EXEC'),
      )),
    ),
    message_list: $ => seq('(', repeat1(choice($.name, $.variable)), ')'),

    parenthesized_expression: $ => seq('(', $._expression, ')'),
    _expression: $ => choice(
      $.parenthesized_expression, $.variable, $.builtin_function,
      alias(new RegExp(decimal), $.number), $.name, $.special_value,
      $.string, $.hex_string, $.unary_expression, $.binary_expression,
    ),
    unary_expression: $ => choice(
      prec(8, seq(field('operator', alias(choice('+', '-'), $.operator)), field('operand', $._expression))),
      prec(3, seq(field('operator', alias(choice('¬', '^', keyword('*NOT')), $.operator)), field('operand', $._expression))),
    ),
    binary_expression: $ => choice(
      ...[
        [1, choice('|', '!', keyword('*OR'))],
        [2, choice('&', keyword('*AND'))],
        [4, choice('=', '>', '<', '>=', '<=', '<>', '¬=', '¬>', '¬<', '^=', '^>', '^<',
          ...['*EQ', '*NE', '*GT', '*LT', '*GE', '*LE', '*NG', '*NL'].map(keyword))],
        [5, concatenationOperator()],
        [6, choice('+', '-')],
        [7, choice('*', '/')],
      ].map(([priority, operator]) => binaryOperator($, priority, operator, $._expression)),
    ),

    label: _ => token(prec(2, /[A-Za-z_#$@][A-Za-z0-9_#$@]*:/)),
    _argument: $ => choice($.keyword_parameter, $._value),

    _send_program_message: $ => seq(
      field('name', alias(keyword('SNDPGMMSG'), $.name)),
      repeat(field('argument', choice(
        alias($._program_message_expression, $.keyword_parameter),
        alias($._program_message_destination, $.keyword_parameter),
        $._argument,
      ))),
    ),
    _program_message_expression: $ => typedParameter($, ['MSG', 'MSGDTA'], $.parenthesized_expression),
    _program_message_destination: $ => typedParameter($, 'TOPGMQ', $.program_message_queue),
    program_message_queue: $ => seq('(', choice(
      field('external', alias(keyword('*EXT'), $.special_value)),
      seq(field('relationship', choice($.variable, alias(choice(keyword('*PRV'), keyword('*SAME')), $.special_value))),
        optional(field('entry', $.call_stack_entry))),
    ), ')'),
    call_stack_entry: $ => choice(
      field('procedure', $._stack_entry_name),
      seq('(', field('procedure', $._stack_entry_name),
        optional(seq(field('module', $._stack_qualifier), optional(field('program', $._stack_qualifier)))), ')'),
    ),
    _stack_entry_name: $ => choice($._call_target, $.special_value, alias('*', $.special_value)),
    _stack_qualifier: $ => choice($._call_target, $.special_value),

    _receive_message: $ => seq(
      field('name', alias(keyword('RCVMSG'), $.name)),
      repeat(field('argument', choice(
        alias($._receive_message_output, $.keyword_parameter),
        alias($._receive_program_queue, $.keyword_parameter),
        alias($._receive_named_queue, $.keyword_parameter),
        $._argument,
      ))),
    ),
    _retrieve_message: $ => seq(
      field('name', alias(keyword('RTVMSG'), $.name)),
      repeat(field('argument', choice(
        alias($._retrieve_message_output, $.keyword_parameter),
        alias($._message_substitution_parameter, $.keyword_parameter),
        $._argument,
      ))),
    ),
    _receive_message_output: $ => typedParameter($, [
      'KEYVAR', 'MSG', 'MSGLEN', 'SECLVL', 'SECLVLLEN', 'MSGDTA', 'MSGDTALEN', 'MSGID', 'SEV',
      'SENDER', 'RTNTYPE', 'ALROPT', 'MSGF', 'MSGFLIB', 'SNDMSGFLIB', 'TXTCCSID', 'DTACCSID',
    ], $.message_receiver),
    _retrieve_message_output: $ => typedParameter($, [
      'MSG', 'MSGLEN', 'SECLVL', 'SECLVLLEN', 'SEV', 'ALROPT', 'LOGPRB', 'TXTCCSID', 'DTACCSID',
    ], $.message_receiver),
    _receive_program_queue: $ => typedParameter($, 'PGMQ', $.program_message_queue),
    _receive_named_queue: $ => typedParameter($, 'MSGQ', $.receive_message_queue),
    _message_substitution_parameter: $ => typedParameter($, 'MSGDTA', $.message_substitution),
    message_receiver: $ => seq('(', field('variable', choice($.variable, $.continued_variable)), ')'),
    receive_message_queue: $ => seq('(', field('queue', choice($._call_target, $.special_value)), ')'),
    message_substitution: $ => seq('(', field('input', $._expression), ')'),

    _copy_spooled_file: $ => seq(
      field('name', alias(keyword('CPYSPLF'), $.name)),
      repeat(field('argument', choice(alias($._job_parameter, $.keyword_parameter), $._argument))),
    ),
    _delete_spooled_file: $ => seq(
      field('name', alias(keyword('DLTSPLF'), $.name)),
      optional(seq(field('argument', $._value), optional(seq(
        field('argument', choice($.job_reference, alias($._job_reference_parts, $.job_reference))),
        optional(field('argument', $._value)),
      )))),
      repeat($._job_named_argument),
    ),
    _display_job: $ => seq(
      field('name', alias(keyword('DSPJOB'), $.name)),
      optional(field('argument', choice($.job_reference, alias($._job_reference_parts, $.job_reference)))),
      repeat($._job_named_argument),
    ),
    _job_named_argument: $ => field('argument', choice(alias($._job_parameter, $.keyword_parameter), $.keyword_parameter)),
    _job_parameter: $ => typedParameter($, 'JOB', $.job_reference),
    job_reference: $ => seq('(', $._job_reference_parts, ')'),
    _job_reference_parts: $ => choice(
      field('mode', alias(choice('*', keyword('*N')), $.special_value)),
      field('name', $._job_component),
      seq(field('user', $._job_component), '/', field('name', $._job_component)),
      seq(field('number', choice(alias(/[0-9]{1,6}/, $.number), $.variable, $.continued_variable)),
        '/', field('user', $._job_component), '/', field('name', $._job_component)),
    ),
    _job_component: $ => choice($.name, $.variable, $.continued_variable, $.string),

    _send_user_message: $ => seq(
      field('name', alias(keyword('SNDUSRMSG'), $.name)),
      optional(field('argument', choice($.parenthesized_expression, $._character_value,
        $.builtin_function, alias(keyword('*N'), $.special_value)))),
      repeat(field('argument', choice(
        alias($._program_message_expression, $.keyword_parameter),
        alias($._user_message_reply_values, $.keyword_parameter),
        alias($._user_message_reply_default, $.keyword_parameter),
        alias($._user_message_receiver, $.keyword_parameter),
        $.keyword_parameter,
      ))),
    ),
    _user_message_reply_values: $ => typedParameter($, 'VALUES', $.message_reply_values),
    _user_message_reply_default: $ => typedParameter($, 'DFT', $.message_reply_default),
    _user_message_receiver: $ => typedParameter($, 'MSGRPY',
      choice($.message_receiver, alias($._omitted_parameter_value, $.group))),
    _omitted_parameter_value: $ => seq('(', alias(keyword('*N'), $.special_value), ')'),
    message_reply_values: $ => seq('(', choice(
      field('mode', alias(keyword('*NONE'), $.special_value)),
      repeat1(field('value', $._character_value)),
    ), ')'),
    message_reply_default: $ => seq('(', field('value', choice(
      $._character_value, alias(choice(keyword('*MSGDFT'), keyword('*N')), $.special_value),
    )), ')'),
    _character_value: $ => choice($.name, $.variable, $.continued_variable, $.string, $.hex_string, $.number),

    _display_to_file: $ => seq(
      field('name', alias(choice(...['DSPOBJD', 'DSPFD', 'DSPDBR'].map(keyword)), $.name)),
      repeat(field('argument', choice(
        alias($._report_output_file_parameter, $.keyword_parameter),
        alias($._report_output_member_parameter, $.keyword_parameter),
        $._argument,
      ))),
    ),
    _report_output_file_parameter: $ => typedParameter($, 'OUTFILE', $.report_output_file),
    _report_output_member_parameter: $ => typedParameter($, 'OUTMBR', $.report_output_member),
    report_output_file: $ => seq('(', field('file', choice($._call_target, $.builtin_function,
      alias(keyword('*N'), $.special_value))), ')'),
    report_output_member: $ => seq('(',
      field('member', choice($._library_name, alias(choice(keyword('*FIRST'), keyword('*N')), $.special_value))),
      optional(choice(field('mode', alias(choice(keyword('*ADD'), keyword('*REPLACE')), $.special_value)),
        alias(keyword('*N'), $.special_value))),
      ')'),

    _send_network_file: $ => seq(
      field('name', alias(keyword('SNDNETF'), $.name)),
      optional(seq(field('argument', $._call_target), optional(seq(
        field('argument', $.network_recipient_list), optional(field('argument', choice($._call_target, $.special_value))),
      )))),
      repeat(field('argument', choice(
        alias($._network_recipients_parameter, $.keyword_parameter),
        alias($._other_network_parameter, $.keyword_parameter),
      ))),
    ),
    _network_recipients_parameter: $ => typedParameter($, 'TOUSRID', $.network_recipient_list),
    _other_network_parameter: $ => typedParameter($, ['FILE', 'MBR', 'TOTYPE', 'CLASS', 'FORMAT', 'PTY'], $.group),
    network_recipient_list: $ => seq('(', choice(
      repeat1(field('recipient', $.network_recipient)),
      field('recipient', alias($._network_recipient_fields, $.network_recipient)),
    ), ')'),
    network_recipient: $ => seq('(', $._network_recipient_fields, ')'),
    _network_recipient_fields: $ => seq(field('user', $._character_value), field('address', $._character_value)),

    _copy_file: $ => seq(
      field('name', alias(keyword('CPYF'), $.name)),
      repeat(field('argument', choice(
        alias($._copy_character_parameter, $.keyword_parameter),
        alias($._copy_field_parameter, $.keyword_parameter),
        alias($._copy_key_parameter, $.keyword_parameter),
        alias($._copy_format_parameter, $.keyword_parameter),
        $._argument,
      ))),
    ),
    _copy_character_parameter: $ => typedParameter($, 'INCCHAR', $.copy_character_filter),
    _copy_field_parameter: $ => typedParameter($, 'INCREL', $.copy_field_filter),
    _copy_key_parameter: $ => typedParameter($, ['FROMKEY', 'TOKEY'], $.copy_record_key),
    _copy_format_parameter: $ => typedParameter($, 'FMTOPT', $.copy_format_options),
    copy_format_options: $ => seq('(', choice(
      field('mode', alias(choice(...['*NONE', '*NOCHK', '*CVTSRC', '*N'].map(keyword)), $.special_value)),
      seq(field('option', $._copy_format_option), optional(field('option', $._copy_format_option))),
    ), ')'),
    _copy_format_option: $ => alias(choice(...['*MAP', '*DROP', '*CVTFLOAT', '*NULLFLAGS'].map(keyword)), $.special_value),
    copy_character_filter: $ => seq('(', choice(
      field('mode', alias(keyword('*NONE'), $.special_value)),
      seq(
        field('selector', choice($._copy_field_name, alias(choice(keyword('*RCD'), keyword('*FLD')), $.special_value))),
        field('position', $._offset),
        field('comparator', choice($._copy_comparator, alias(keyword('*CT'), $.operator))),
        field('value', $._copy_value),
      ),
    ), ')'),
    copy_field_filter: $ => seq('(', choice(
      field('mode', alias(keyword('*NONE'), $.special_value)),
      seq(field('test', alias($._first_copy_field_test, $.copy_field_test)), repeat(field('test', $.copy_field_test))),
      field('test', alias($._first_copy_field_fields, $.copy_field_test)),
    ), ')'),
    _first_copy_field_test: $ => seq('(', $._first_copy_field_fields, ')'),
    _first_copy_field_fields: $ => seq(field('connector', alias(keyword('*IF'), $.operator)), $._copy_field_fields),
    copy_field_test: $ => seq('(',
      field('connector', alias(choice(keyword('*AND'), keyword('*OR')), $.operator)), $._copy_field_fields, ')'),
    _copy_field_fields: $ => seq(
      field('field', $._copy_field_name), field('comparator', $._copy_comparator), field('value', $._copy_value),
    ),
    _copy_field_name: $ => choice($.name, $.variable),
    _copy_comparator: $ => alias(choice(...['*EQ', '*GT', '*LT', '*NE', '*GE', '*NL', '*LE', '*NG'].map(keyword)), $.operator),
    _copy_value: $ => choice($._call_target, $.number, $.hex_string, $.special_value, $.builtin_function),
    copy_record_key: $ => seq('(', choice(
      field('mode', alias(keyword('*NONE'), $.special_value)),
      seq(choice(field('count', $._offset), field('mode', alias(keyword('*BLDKEY'), $.special_value))),
        field('values', choice($.copy_key_values, alias($._direct_copy_key_values, $.copy_key_values)))),
    ), ')'),
    copy_key_values: $ => seq('(', $._direct_copy_key_values, ')'),
    _direct_copy_key_values: $ => repeat1(field('item', $._copy_value)),

    _run_query: $ => seq(
      field('name', alias(keyword('RUNQRY'), $.name)),
      choice(
        seq(field('argument', choice($._call_target, $.special_value)),
          optional(seq(field('argument', $.query_override_list), optional(field('argument', $._query_component)))),
          repeat($._run_query_named_argument)),
        optional(seq(field('argument', choice(
          alias($._run_query_file_parameter, $.keyword_parameter),
          alias($._adjacent_keyword_parameter, $.keyword_parameter),
        )), repeat($._run_query_named_argument))),
      ),
    ),
    _run_query_named_argument: $ => field('argument', choice(
      alias($._run_query_file_parameter, $.keyword_parameter), $.keyword_parameter,
    )),
    _run_query_file_parameter: $ => typedParameter($, 'QRYFILE', $.query_override_list),
    query_override_list: $ => seq('(', choice(
      repeat1(field('item', $.query_file_override)),
      field('item', alias($._query_override_fields, $.query_file_override)),
    ), ')'),
    query_file_override: $ => seq('(', $._query_override_fields, ')'),
    _query_override_fields: $ => seq(
      field('file', choice($._call_target, alias(keyword('*SAME'), $.special_value))),
      optional(field('member', $._query_component)),
    ),

    _add_logical_member: $ => seq(
      field('name', alias(keyword('ADDLFM'), $.name)),
      choice(
        seq(field('argument', alias($._bare_logical_file, $.logical_file_reference)),
          optional(field('argument', alias($._bare_logical_member, $.logical_member_reference))),
          repeat($._logical_member_argument)),
        repeat($._logical_member_argument),
      ),
    ),
    _logical_member_argument: $ => field('argument', choice(
      alias($._logical_file_parameter, $.keyword_parameter),
      alias($._logical_member_parameter, $.keyword_parameter),
      alias($._logical_backing_parameter, $.keyword_parameter),
      $.keyword_parameter,
    )),
    _logical_file_parameter: $ => typedParameter($, 'FILE', $.logical_file_reference),
    _logical_member_parameter: $ => typedParameter($, 'MBR', $.logical_member_reference),
    _logical_backing_parameter: $ => typedParameter($, 'DTAMBRS', $.logical_backing_files),
    logical_file_reference: $ => seq('(', $._bare_logical_file, ')'),
    logical_member_reference: $ => seq('(', $._bare_logical_member, ')'),
    _bare_logical_file: $ => field('file', $._call_target),
    _bare_logical_member: $ => field('member', $._query_component),
    logical_backing_files: $ => seq('(', choice(
      field('mode', alias(keyword('*ALL'), $.special_value)),
      repeat1(field('item', $.physical_file_members)),
      field('item', alias($._physical_file_fields, $.physical_file_members)),
    ), ')'),
    physical_file_members: $ => seq('(', $._physical_file_fields, ')'),
    _physical_file_fields: $ => seq(
      field('file', choice($._call_target, alias($._continued_physical_file, $.qualified_name))),
      optional(choice(
        field('members', $.physical_members),
        field('member_mode', alias(keyword('*NONE'), $.special_value)),
        field('members', alias($._physical_member, $.physical_members)),
      )),
    ),
    _continued_physical_file: $ => seq(
      field('qualifier', $._qualifier),
      field('separator', alias(token.immediate('/'), '/')),
      field('object', alias(token.immediate(continuedVariable), $.continued_variable)),
    ),
    physical_members: $ => seq('(', repeat1($._physical_member), ')'),
    _physical_member: $ => field('member', choice($.name, $.variable, $.string)),

    _start_query_management: $ => seq(
      field('name', alias(keyword('STRQMQRY'), $.name)),
      repeat(field('argument', choice(alias($._query_substitution_parameter, $.keyword_parameter), $._argument))),
    ),
    _query_substitution_parameter: $ => typedParameter($, 'SETVAR', $.query_substitutions),
    query_substitutions: $ => seq('(', choice(
      repeat1(field('item', $.query_substitution)),
      field('item', alias($._query_substitution_fields, $.query_substitution)),
    ), ')'),
    query_substitution: $ => seq('(', $._query_substitution_fields, ')'),
    _query_substitution_fields: $ => seq(
      field('name', choice($.name, $.string, $.variable)), field('value', $._copy_value),
    ),

    _object_lock_command: $ => seq(
      field('name', alias(choice(keyword('ALCOBJ'), keyword('DLCOBJ')), $.name)),
      choice(
        seq(field('argument', $.object_lock_list), repeat(field('argument', $._argument))),
        repeat(field('argument', choice(alias($._object_lock_parameter, $.keyword_parameter), $.keyword_parameter))),
      ),
    ),
    _object_lock_parameter: $ => typedParameter($, 'OBJ', $.object_lock_list),
    object_lock_list: $ => seq('(', choice(
      repeat1(field('item', $.locked_object)),
      field('item', alias($._locked_object_fields, $.locked_object)),
    ), ')'),
    locked_object: $ => seq('(', $._locked_object_fields, ')'),
    _locked_object_fields: $ => seq(
      field('object', $._call_target),
      field('type', choice($.special_value, $.variable)),
      field('state', choice($.variable,
        alias(choice(...['*SHRRD', '*SHRNUP', '*SHRUPD', '*EXCLRD', '*EXCL'].map(keyword)), $.special_value))),
      optional(field('member', choice($.name, $.variable, $.string, $.special_value))),
    ),

    _open_query_file: $ => seq(
      field('name', alias(keyword('OPNQRYF'), $.name)),
      choice(
        seq(field('argument', choice($.query_file_list, alias($._single_query_file, $.query_file))),
          repeat(field('argument', choice($._query_named_argument, $._value)))),
        repeat(field('argument', $._query_named_argument)),
      ),
    ),
    _query_named_argument: $ => choice(
      alias($._query_file_parameter, $.keyword_parameter),
      alias($._query_key_parameter, $.keyword_parameter),
      alias($._query_map_parameter, $.keyword_parameter),
      $.keyword_parameter,
    ),
    _query_file_parameter: $ => typedParameter($, 'FILE', $.query_file_list),
    _query_key_parameter: $ => typedParameter($, 'KEYFLD', $.query_key_list),
    _query_map_parameter: $ => typedParameter($, 'MAPFLD', $.query_mapping_list),
    query_file_list: $ => seq('(', choice(
      repeat1(field('item', $.query_file)),
      field('item', alias($._query_file_fields, $.query_file)),
    ), ')'),
    query_file: $ => seq('(', $._query_file_fields, ')'),
    _single_query_file: $ => field('file', $._call_target),
    _query_file_fields: $ => seq(
      $._single_query_file,
      optional(seq(field('member', $._query_component), optional(field('format', $._query_component)))),
    ),
    _query_component: $ => choice($.name, $.variable, $.string, $.special_value),
    query_key_list: $ => seq('(', choice(
      field('mode', alias(choice(keyword('*NONE'), keyword('*FILE')), $.special_value)),
      repeat1(field('item', choice($.query_key, alias($._query_key_fields, $.query_key)))),
    ), ')'),
    query_key: $ => seq('(', $._query_key_fields, ')'),
    _query_key_fields: $ => seq(field('key', $._query_field_name),
      optional(field('order', alias(choice(keyword('*ASCEND'), keyword('*DESCEND')), $.special_value))),
      optional(field('absolute', alias(keyword('*ABSVAL'), $.special_value)))),
    _query_field_name: $ => choice($._call_target, $.query_field_reference),
    query_field_reference: $ => seq(
      field('qualifier', $.number), field('separator', alias(token.immediate('/'), '/')),
      field('field', alias(token.immediate(/[A-Za-z_#$@][A-Za-z0-9_#$@.]*/), $.name)),
    ),
    query_mapping_list: $ => seq('(', choice(
      repeat1(field('item', $.query_mapping)),
      field('item', alias($._query_mapping_fields, $.query_mapping)),
    ), ')'),
    query_mapping: $ => seq('(', $._query_mapping_fields, ')'),
    _query_mapping_fields: $ => seq(
      field('field', $.name), field('definition', choice($._query_field_name, $.special_value)),
      optional(seq(field('type', $.special_value),
        optional(seq(field('length', $._offset),
          optional(seq(field('decimal_positions', $._offset),
            optional(field('ccsid', choice($._offset, $.special_value))))))))),
    ),

    _database_override: $ => seq(
      field('name', alias(keyword('OVRDBF'), $.name)),
      optional(seq(field('argument', $._value),
        optional(seq(field('argument', choice($.computed_file_reference, $._value)), repeat(field('argument', $._value)))))),
      repeat(field('argument', choice(
        alias($._position_parameter, $.keyword_parameter), alias($._override_file_parameter, $.keyword_parameter), $.keyword_parameter,
      ))),
    ),
    _override_file_parameter: $ => typedParameter($, 'TOFILE', $.override_file_target),
    override_file_target: $ => seq('(', field('file', choice(
      $._call_target, $.builtin_function, $.special_value, $.computed_file_reference,
    )), ')'),
    computed_file_reference: $ => seq(
      field('qualifier', $.builtin_function),
      field('separator', alias(token.immediate('/'), '/')),
      field('object', choice($.name, $.variable, $.string, $.builtin_function, $.group)),
    ),
    _position_parameter: $ => seq(
      field('keyword', alias(keyword('POSITION'), $.name)),
      field('value', $.record_position),
    ),
    record_position: $ => seq('(', choice(
      field('mode', alias(choice(...['*NONE', '*START', '*END'].map(keyword)), $.special_value)),
      seq(field('mode', alias(keyword('*RRN'), $.special_value)),
        field('relative_record', choice($.number, $.variable, $.builtin_function))),
      seq(field('mode', alias(choice(...['*KEY', '*KEYA', '*KEYAE', '*KEYB', '*KEYBE'].map(keyword)), $.special_value)),
        field('key_count', choice($.number, $.variable, $.special_value, $.builtin_function)),
        field('format', choice($.name, $.variable, $.special_value, $.builtin_function)),
        field('key', choice($.name, $.number, $.string, $.hex_string, $.variable, $.special_value, $.builtin_function))),
      field('value', choice($.variable, $.builtin_function, alias(keyword('*N'), $.special_value))),
    ), ')'),

    _convert_date: $ => seq(
      field('name', alias(keyword('CVTDAT'), $.name)),
      optional(seq(
        field('argument', alias($._date_input, $.date_conversion_input)),
        optional(seq(
          field('argument', alias($._date_receiver, $.date_conversion_receiver)),
          optional(seq(field('argument', $._date_format),
            optional(seq(field('argument', $._date_format),
              optional(field('argument', alias($._date_separator, $.date_separator))))))),
        )),
      )),
      repeat(field('argument', choice(
        alias($._convert_date_input_parameter, $.keyword_parameter),
        alias($._convert_date_output_parameter, $.keyword_parameter),
        alias($._convert_date_separator_parameter, $.keyword_parameter),
        $.keyword_parameter,
      ))),
    ),
    _convert_date_input_parameter: $ => typedParameter($, 'DATE', $.date_conversion_input),
    _convert_date_output_parameter: $ => typedParameter($, 'TOVAR', $.date_conversion_receiver),
    _convert_date_separator_parameter: $ => typedParameter($, 'TOSEP', $.date_separator),
    date_conversion_input: $ => seq('(', $._date_input, ')'),
    _date_input: $ => field('input', choice($.variable, $.continued_variable, $.name, $.number, $.string, $.hex_string)),
    date_conversion_receiver: $ => seq('(', $._date_receiver, ')'),
    _date_receiver: $ => field('variable', choice($.variable, $.continued_variable)),
    _date_format: $ => choice($.special_value, $.variable),
    date_separator: $ => seq('(', $._date_separator, ')'),
    _date_separator: $ => field('separator', choice(
      $.date_separator_character,
      $.variable,
      alias(choice(...['*BLANK', '*JOB', '*NONE', '*SYSVAL', '*N'].map(keyword)), $.special_value),
    )),
    date_separator_character: _ => choice(/[-/.,]/, /'[-/., ]'/),

    _change_library_list: $ => seq(
      field('name', alias(keyword('CHGLIBL'), $.name)),
      optional(seq(
        field('argument', choice($.library_list, alias($._single_library_list, $.library_list))),
        optional(field('argument', choice($._library_name, $.special_value))),
      )),
      repeat(field('argument', choice(alias($._library_list_parameter, $.keyword_parameter), $.keyword_parameter))),
    ),
    _library_list_parameter: $ => typedParameter($, 'LIBL', $.library_list),
    library_list: $ => seq('(', choice(
      $._library_list_mode,
      repeat1($._library_list_entry),
    ), ')'),
    _single_library_list: $ => choice($._library_list_mode, $._library_list_entry),
    _library_list_mode: $ => field('mode', alias(choice(...['*NONE', '*SAME', '*N'].map(keyword)), $.special_value)),
    _library_list_entry: $ => field('library', $._library_name),
    _library_name: $ => choice($.name, $.variable, $.continued_variable, $.string),

    _add_library_entry: $ => seq(
      field('name', alias(keyword('ADDLIBLE'), $.name)),
      optional(seq(field('argument', $._library_name),
        optional(field('argument', choice($.library_position, alias($._library_end_position, $.library_position)))))),
      repeat(field('argument', choice(
        alias($._library_position_parameter, $.keyword_parameter), alias($._add_library_parameter, $.keyword_parameter),
      ))),
    ),
    _add_library_parameter: $ => typedParameter($, 'LIB', $.group),
    _library_position_parameter: $ => typedParameter($, 'POSITION', $.library_position),
    library_position: $ => seq('(', choice(
      $._library_end_position,
      seq(field('mode', alias(choice(...['*AFTER', '*BEFORE', '*REPLACE'].map(keyword)), $.special_value)),
        field('reference_library', $._library_name)),
    ), ')'),
    _library_end_position: $ => field('mode', alias(choice(...['*FIRST', '*LAST', '*N'].map(keyword)), $.special_value)),

    _delete_override: $ => seq(
      field('name', alias(keyword('DLTOVR'), $.name)),
      optional(field('argument', choice($.override_removal_targets, alias($._single_override_target, $.override_removal_targets)))),
      repeat(field('argument', choice(
        alias($._override_removal_parameter, $.keyword_parameter), alias($._override_level_parameter, $.keyword_parameter),
        $.keyword_parameter,
      ))),
    ),
    _override_removal_parameter: $ => typedParameter($, 'FILE', $.override_removal_targets),
    _override_level_parameter: $ => typedParameter($, 'LVL', $.override_level),
    override_removal_targets: $ => seq('(', choice($._override_all, repeat1($._override_removal_file)), ')'),
    _single_override_target: $ => choice($._override_all, $._override_removal_file),
    _override_all: $ => field('mode', alias(keyword('*ALL'), $.special_value)),
    _override_removal_file: $ => field('file', choice($._library_name, alias(keyword('*PRTF'), $.special_value))),
    override_level: $ => seq('(', field('level', alias(choice('*', keyword('*ACTGRPDFN'), keyword('*JOB')), $.special_value)), ')'),

    _copy_to_document: $ => seq(
      field('name', alias(keyword('CPYTOPCD'), $.name)),
      optional(seq(field('argument', $._value), optional(seq(field('argument', $._value),
        optional(seq(field('argument', $._value), optional(seq(
          field('argument', choice(
            $.pc_document_destination, alias($._bare_pc_document, $.pc_document_destination),
            alias($._pc_document_group, $.group),
          )),
          optional(field('argument', $._value)),
        )))),
      )))),
      repeat(field('argument', choice(alias($._pc_document_parameter, $.keyword_parameter), $.keyword_parameter))),
    ),
    _pc_document_parameter: $ => typedParameter($, 'TODOC',
      choice($.pc_document_destination, alias($._pc_document_group, $.group))),
    _pc_document_group: $ => seq('(', repeat(choice(
      $._value, $.operator, alias(concatenationOperator(), $.operator), ',',
    )), ')'),
    pc_document_destination: $ => prec.dynamic(2, seq('(', choice(
      $._bare_pc_document, field('document', alias($._pc_document_concat, $.binary_expression)),
    ), ')')),
    _bare_pc_document: $ => choice(
      field('mode', alias(choice(keyword('*FROMMBR'), keyword('*N')), $.special_value)),
      field('document', $._pc_document_atom),
    ),
    _pc_document_atom: $ => choice($.name, $.variable, $.continued_variable, $.string, $.builtin_function),
    _pc_document_operand: $ => choice($._pc_document_atom, alias($._pc_document_concat, $.binary_expression)),
    _pc_document_concat: $ => binaryOperator($, 5, concatenationOperator(), $._pc_document_operand),

    _create_physical_file: $ => seq(
      field('name', alias(keyword('CRTPF'), $.name)),
      repeat(field('argument', choice(alias($._physical_member_size_parameter, $.keyword_parameter), $._argument))),
    ),
    _physical_member_size_parameter: $ => typedParameter($, 'SIZE', $.physical_member_size),
    physical_member_size: $ => seq('(', choice(
      seq(field('mode', alias(keyword('*NOMAX'), $.special_value)), optional(seq(
        alias(keyword('*N'), $.special_value), optional(alias(keyword('*N'), $.special_value)),
      ))),
      seq(field('initial_records', $._physical_size_count), optional(seq(
        field('increment_records', $._physical_size_count), optional(field('max_increments', $._physical_size_count)),
      ))),
    ), ')'),
    _physical_size_count: $ => choice(alias(/[+-]?[0-9]+/, $.number), $.variable, alias(keyword('*N'), $.special_value)),

    keyword_parameter: $ => prec.right(1, choice(
      seq(field('keyword', $.name), field('value', $.group)),
      seq($.parameter_prompt, field('keyword', $.name), optional(field('value', $.group))),
    )),

    command_prompt: _ => '?',
    parameter_prompt: _ => token(/\?[?*-]/),
    group: $ => seq('(', repeat(choice($._value, $.operator, ',')), ')'),

    _value: $ => choice(
      $.qualified_name, $.computed_qualified_name, $.name, $.variable, $.special_value, $.number,
      $.string, $.hex_string, $.group, $.builtin_function,
    ),

    qualified_name: $ => seq(
      field('qualifier', $._qualifier),
      field('separator', alias(token.immediate('/'), '/')),
      field('object', choice(
        alias(token.immediate(/[A-Za-z0-9_#$@.]+\*?/), $.name),
        alias(token.immediate(variable), $.variable),
        alias(token.immediate(/\*[A-Za-z0-9_#$@.]+/), $.special_value),
        alias(token.immediate(/'(?:[^'\r\n]|'')*'/), $.string),
      )),
    ),

    computed_qualified_name: $ => seq(
      field('qualifier', $._qualifier),
      field('separator', alias(token.immediate('/'), '/')),
      field('object', $.group),
    ),

    _qualifier: $ => choice($.name, $.variable, $.special_value, $.string),

    builtin_function: $ => choice(
      seq(field('name', alias(choice(keyword('%SST'), keyword('%SUBSTRING')), $.builtin_name)),
        field('arguments', $.substring_arguments)),
      seq(field('name', alias(choice(keyword('%BIN'), keyword('%BINARY')), $.builtin_name)),
        field('arguments', $.binary_arguments)),
      seq(field('name', alias(choice(keyword('%TRIM'), keyword('%TRIML'), keyword('%TRIMR')), $.builtin_name)),
        field('arguments', $.trim_arguments)),
      seq(field('name', /%[A-Za-z][A-Za-z0-9]*/), field('arguments', $.group)),
    ),
    substring_arguments: $ => seq('(', field('input', choice(
      $.variable, $.continued_variable, alias(keyword('*LDA'), $.special_value),
    )),
      field('start', $._offset), field('length', $._offset), ')'),
    binary_arguments: $ => seq('(', field('input', choice($.variable, $.continued_variable)),
      optional(seq(field('start', $._offset), field('length', $._offset))), ')'),
    trim_arguments: $ => seq('(', field('input', $.variable),
      optional(field('characters', choice($.variable, $.string, $.hex_string))), ')'),
    number: _ => new RegExp('[+-]?' + decimal),
    name: _ => /[A-Za-z_#$@][A-Za-z0-9_#$@.]*\*?|[0-9]+[A-Za-z_#$@][A-Za-z0-9_#$@.]*/,
    variable: _ => variable,
    continued_variable: _ => continuedVariable,
    special_value: _ => /\*[A-Za-z0-9_#$@.]+/,
    string: _ => token(/'(?:[^'\r\n]|''|[+-][ \t]*\r?\n)*'/),
    hex_string: _ => token(/[xX]'(?:[0-9a-fA-F]|[+-][ \t]*\r?\n[ \t]*)*'/),
    operator: _ => /\|\|[<>]?|&&?|[=<>\u00ac][=<>]?|[+*/\-|!^~]/,
    comment: _ => token(/\/\*[^*]*\*+([^/*][^*]*\*+)*\//),
    continuation: _ => token(prec(2, /[+-][ \t]*\r?\n/)),
    legacy_eof_marker: _ => '\x1a',
    _newline: _ => /\r?\n/,
  },
});
