#include <string.h>

#include "tree_sitter/parser.h"

enum Token {
  SEQUENCE, FORM, COMMENT, RECORD, KEY, SELECT, OMIT, JOIN, HELP, NAME,
  REFERENCE, ABSOLUTE_LENGTH, CHARACTER_CODE, ABSOLUTE_SCALE, INPUT_USAGE, ROW, COLUMN,
  OR, NEGATION, INDICATOR, SIZE, FUNCTIONS, SPACE, NEWLINE, CONTINUED_STRING,
  EMPTY_FORM, LEGACY_COMMENT, CONTINUED_IDENTIFIER, SPLIT_DSPATR, BLANK_LINE,
  COMMENT_START, EMPTY_START, KEYWORD_START, RECORD_START, KEY_START, SELECT_START,
  OMIT_START, JOIN_START, HELP_START, FIELD_START, CONSTANT_START, GUARD_MORE, GUARD_END,
  CCSID_NUMBER, ARGUMENT_GAP, NAMED_DISPLAY_SIZE, CUSTOM_DISPLAY_SIZE,
  CONTINUED_TITLE_ATTRIBUTE,
  PROTECTED_MASK_RUN, EDITABLE_MASK_RUN, MASK_CONTINUATION, COLUMN_HEADING_OPEN,
  LENGTH_INCREASE, LENGTH_DECREASE, SCALE_INCREASE, SCALE_DECREASE,
  ZONED_OR_SIGNED_CODE, DISPLAY_KEYBOARD_SHIFT, PACKED_DECIMAL_TYPE, BINARY_NUMERIC_TYPE,
  BINARY_CHARACTER_TYPE, HEXADECIMAL_TYPE, FLOATING_POINT_TYPE,
  DBCS_ONLY_TYPE, DBCS_EITHER_TYPE, DBCS_OPEN_TYPE, DBCS_GRAPHIC_TYPE,
  DATE_TYPE, TIME_TYPE, TIMESTAMP_TYPE,
  OUTPUT_USAGE, BOTH_USAGE, HIDDEN_USAGE, PROGRAM_TO_SYSTEM_USAGE, MESSAGE_USAGE, NEITHER_USAGE,
  NO_KEY_FIELD, ALTERNATE_LOCATION_START, RELATIVE_DISPLAY_GAP,
  COMMAND_ATTENTION_PREFIX, COMMAND_FUNCTION_PREFIX, EDIT_WORD_DIGIT_SLOTS,
  EDIT_WORD_STRIP_CONTINUATION, EDIT_WORD_PRESERVE_CONTINUATION, AMPERSAND_FIELD_NAME,
  DESCRIPTION_SEGMENT, DESCRIPTION_ESCAPED_QUOTE, DESCRIPTION_STRIP_CONTINUATION,
  DESCRIPTION_PRESERVE_CONTINUATION, DEFAULT_EMPTY_STRING, SIZE_NEGATION, HEXADECIMAL_BYTE,
  HEXADECIMAL_CLOSE, INTEGER_START, DECIMAL_START, FLOAT_START,
  DBCS_SHIFT_OUT, DBCS_PAYLOAD, DBCS_SHIFT_IN, DBCS_GRAPHIC_OPEN, DBCS_GRAPHIC_CLOSE,
  AND, CHOICE_LABEL_SEGMENT, CHOICE_ESCAPED_GREATER, CHOICE_MNEMONIC_CHARACTER,
  WINDOW_BORDER_CHARACTER, WINDOW_BORDER_CLOSE, CONTINUED_ALTERNATIVE_FIELD_NAME, CONTINUED_CCSID_NUMBER,
  CONTINUED_POSITIVE_INTEGER, CONTINUED_VARIABLE_STORAGE_LENGTH, CONTINUED_PARAMETER_FIELD_NAME,
  POINTER_UNSHIFTED, POINTER_SHIFTED, POINTER_LEFT_BUTTON, POINTER_MIDDLE_BUTTON, POINTER_RIGHT_BUTTON,
  POINTER_PRESS, POINTER_RELEASE, POINTER_DOUBLE_CLICK, POINTER_EVENT_ID_PREFIX,
  QUALIFICATION_SLASH, CONTINUED_QUALIFICATION_SEPARATOR,
  CONTINUED_EQ, CONTINUED_NE, CONTINUED_GT, CONTINUED_LT, CONTINUED_GE, CONTINUED_LE,
  CONTINUED_NUMERIC_DIGITS, NUMERIC_COMPONENT_CONTINUATION,
  CONTINUED_BLU, CONTINUED_GRN, CONTINUED_WHT, CONTINUED_RED, CONTINUED_TRQ, CONTINUED_YLW, CONTINUED_PNK,
  CONTINUED_HEXADECIMAL_BYTE, HEXADECIMAL_CONTINUATION, CONTINUED_HEXADECIMAL_OPEN,
  COMMAND_KEY_CONTINUATION, CONTINUED_RESPONSE_KEY_NUMBER,
  QUOTED_OBJECT_NAME, CONTINUED_QUOTED_OBJECT_NAME,
  CONTINUED_LIBRARY_LIST_SELECTOR, CONTINUED_CURRENT_LIBRARY_SELECTOR,
  BASIC_OBJECT_NAME, CONTINUED_BASIC_OBJECT_NAME,
  BASIC_SPECIFICATION_OPERAND, CONTINUED_SPECIFICATION_OPERAND, LEGACY_PARAMETER_FIELD_NAME,
  BORDER_VALUE_MARKER, CONTINUED_HELP_IDENTIFIER, CONTINUED_HELP_SEQUENCE_NUMBER,
  CONTINUED_DS3, CONTINUED_DS4, CONTINUED_CUSTOM_DISPLAY_SIZE,
  CONTINUED_DISPLAY_24, CONTINUED_DISPLAY_80, CONTINUED_DISPLAY_27, CONTINUED_DISPLAY_132,
  CONTINUED_CHECK_AB, CONTINUED_CHECK_ME, CONTINUED_CHECK_MF, CONTINUED_CHECK_M10, CONTINUED_CHECK_M10F,
  CONTINUED_CHECK_M11, CONTINUED_CHECK_M11F, CONTINUED_CHECK_VN, CONTINUED_CHECK_VNE, CONTINUED_CHECK_ER,
  CONTINUED_CHECK_FE, CONTINUED_CHECK_LC, CONTINUED_CHECK_RB, CONTINUED_CHECK_RZ, CONTINUED_CHECK_RL,
  CONTINUED_CHECK_RLTB,
  STATIC_MESSAGE_PREFIX, CONTINUED_MESSAGE_PREFIX, MESSAGE_GROUP, MESSAGE_SUBTYPE,
  CONTINUED_SYSTEM36_MESSAGE_FILE,
  POINTER_EVENT_DIGITS, CONTINUED_POINTER_PRINT, CONTINUED_POINTER_HELP, CONTINUED_POINTER_CLEAR,
  CONTINUED_POINTER_ENTER, CONTINUED_POINTER_HOME, CONTINUED_POINTER_ROLLUP, CONTINUED_POINTER_ROLLDOWN,
  CONTINUED_POINTER_QUEUE, CONTINUED_POINTER_NOQUEUE,
  CONTINUED_CCSID_MIN, CONTINUED_CCSID_LEN, CONTINUED_CCSID_CONVERT,
  CONTINUED_CCSID_NOCONVERT, CONTINUED_CCSID_NORMALIZE, CONTINUED_CCSID_REFC, CCSID_SOURCE_SIGIL,
  CONTINUED_WINDOW_DEFAULT, CONTINUED_WINDOW_MSGLIN, CONTINUED_WINDOW_NOMSGLIN,
  CONTINUED_WINDOW_RSTCSR, CONTINUED_WINDOW_NORSTCSR, CONTINUED_CLEAR_END, CONTINUED_CLEAR_NO,
  CONTINUED_CLEAR_ALL, CONTINUED_UNLOCK_ERASE, CONTINUED_UNLOCK_MDTOFF, CONTINUED_SLNO_VAR,
  CONTINUED_WINDOW_HEIGHT, CONTINUED_WINDOW_WIDTH, CONTINUED_DISPLAY_LINE_COUNT,
  CONTINUED_DATE_JOB, CONTINUED_DATE_SYS, CONTINUED_DATE_Y, CONTINUED_DATE_YY,
  CONTINUED_CONFIGURABLE_DATE, CONTINUED_FIXED_TEMPORAL_FORMAT, CONTINUED_FOUR_DIGIT_PROJECTION,
  CONTINUED_LONG_JULIAN_PROJECTION, CONTINUED_CENTURY_PROJECTION, CONTINUED_MONTH_YEAR_PROJECTION,
  CONTINUED_TIME_HMS, CONTINUED_FLOAT_SINGLE, CONTINUED_FLOAT_DOUBLE,
  CONTINUED_CURSOR_RECNAME, CONTINUED_CURSOR_WINDOW, CONTINUED_CURSOR_MOUSE,
  CONTINUED_ENTRY_CURSOR, CONTINUED_ENTRY_NO_CURSOR, CONTINUED_DATE_SEPARATOR, CONTINUED_TIME_SEPARATOR,
  CONTINUED_NULL, CONTINUED_DESCEND_OPTION, CONTINUED_INCNULL, CONTINUED_EXCNULL, CONTINUED_TAGS_ON,
  CONTINUED_TAGS_ALL, CONTINUED_TAGS_UNPROTECTED, CONTINUED_MAP_CURRENT, CONTINUED_MENU_SEPARATOR,
  CONTINUED_HELP_RCD, CONTINUED_NONE_OPTION, CONTINUED_PRINT_PROGRAM,
  CONTINUED_RESPONSE_INDICATOR, CONTINUED_ROW_28, CONTINUED_ROW_24, CONTINUED_WIDTH_132,
  CONTINUED_FILE_ORDINAL, CONTINUED_CHOICE_ORDINAL, CONTINUED_QUEUE_SHORT, CONTINUED_QUEUE_EXTENDED,
  CONTINUED_INPUT_BLINK, CONTINUED_INPUT_CS, CONTINUED_INPUT_HI, CONTINUED_INPUT_RI, CONTINUED_INPUT_UL,
  CONTINUED_AUTO_ENTER, CONTINUED_AUTO_ALIGNMENT, CONTINUED_GRID_COLOR, CONTINUED_GRID_STROKE,
  CONTINUED_GRID_PLAIN, CONTINUED_GRID_HRZ, CONTINUED_GRID_VRT, CONTINUED_GRID_HRZVRT,
  CONTINUED_GRID_EDGE, CONTINUED_HELP_LABEL, CONTINUED_HELP_DOCUMENT_NAME, CONTINUED_HELP_MODULE,
  CONTINUED_HELP_FOLDER_TAIL, CONTINUED_JOIN_FROM, CONTINUED_JOIN_TO,
  CONTINUED_DISPLAY_MDT, CONTINUED_DISPLAY_ND, CONTINUED_DISPLAY_OID,
  CONTINUED_DISPLAY_PC, CONTINUED_DISPLAY_PR, CONTINUED_DISPLAY_SP
};

enum DbcsControl { SHIFT_OUT = 0x0e, SHIFT_IN = 0x0f };

static bool blank(int32_t c) { return c == ' ' || c == '\t'; }
static bool newline(int32_t c) { return c == '\r' || c == '\n'; }
static bool digit(int32_t c) { return c >= '0' && c <= '9'; }
static int32_t upper(int32_t c) { return c >= 'a' && c <= 'z' ? c - ('a' - 'A') : c; }
static bool hex_digit(int32_t c) { return digit(c) || (upper(c) >= 'A' && upper(c) <= 'F'); }
static bool alpha(int32_t c) { return upper(c) >= 'A' && upper(c) <= 'Z'; }
static bool name_char(int32_t c) {
  return alpha(c) || digit(c) || c == '_' || c == '@' || c == '$' || c == '#' ||
    c == 0xd1 || c == 0xf1;
}
static bool name_initial(int32_t c) { return name_char(c) && !digit(c) && c != '_'; }

static bool emit(TSLexer *lexer, enum Token token) {
  lexer->mark_end(lexer);
  lexer->result_symbol = token;
  return true;
}

static void advance(TSLexer *lexer) { lexer->advance(lexer, false); }

static bool continuation_marker(int32_t c);
static bool take_continuation(TSLexer *lexer);

static bool pointer_code_part(TSLexer *lexer, const bool *valid) {
  static const char spelling[] = "USLMRPRD";
  if (continuation_marker(lexer->lookahead) && !take_continuation(lexer)) return false;
  int32_t c = upper(lexer->lookahead);
  for (unsigned i = 0; i < sizeof spelling - 1; ++i) {
    enum Token part = POINTER_UNSHIFTED + i;
    if (valid[part] && spelling[i] == c) {
      advance(lexer);
      return emit(lexer, part);
    }
  }
  return false;
}

static void eat_newline(TSLexer *lexer) {
  if (lexer->lookahead == '\r') advance(lexer);
  if (lexer->lookahead == '\n') advance(lexer);
}

static bool numeric(TSLexer *lexer, enum Token token, unsigned col, unsigned limit, bool sign) {
  if (sign && (lexer->lookahead == '+' || lexer->lookahead == '-')) {
    advance(lexer);
    ++col;
  }
  if (col >= limit || !digit(lexer->lookahead)) return false;
  while (col < limit && digit(lexer->lookahead)) {
    advance(lexer);
    ++col;
  }
  return emit(lexer, token);
}

static bool positional_symbol(TSLexer *lexer, const bool *valid, enum Token kind) {
  if (!valid[kind]) return false;
  advance(lexer);
  return emit(lexer, kind);
}

static bool key_digits(TSLexer *lexer, bool require_continuation, int minimum, int maximum) {
  const int32_t tens = lexer->lookahead;
  if (!digit(tens)) return false;
  advance(lexer);
  const bool split = continuation_marker(lexer->lookahead);
  if ((require_continuation && !split) || (split && !take_continuation(lexer))) return false;
  const int32_t ones = lexer->lookahead;
  if (!digit(ones)) return false;
  const int32_t number = 10 * (tens - '0') + ones - '0';
  advance(lexer);
  return number >= minimum && number <= maximum && !name_char(lexer->lookahead);
}

static bool command_key_family(TSLexer *lexer, const bool *valid) {
  const int32_t family = upper(lexer->lookahead);
  if (family != 'A' && family != 'F') return false;
  const enum Token kind = family == 'A' ? COMMAND_ATTENTION_PREFIX : COMMAND_FUNCTION_PREFIX;
  if (!valid[kind]) return false;
  advance(lexer);
  lexer->mark_end(lexer);
  if (continuation_marker(lexer->lookahead) && !take_continuation(lexer)) return false;
  // The ordinal is a separate token, but the prefix is only valid for an entire key.
  if (!key_digits(lexer, false, 1, 24)) return false;
  lexer->result_symbol = kind;
  return true;
}

static bool command_key_prefix(TSLexer *lexer, const bool *valid) {
  advance(lexer);
  if (continuation_marker(lexer->lookahead) && !take_continuation(lexer)) return false;
  return command_key_family(lexer, valid);
}

static bool pointer_word(TSLexer *lexer, const bool *valid, bool queue) {
  static const char words[][9] = {
    "PRINT", "HELP", "CLEAR", "ENTER", "HOME", "ROLLUP", "ROLLDOWN", "QUEUE", "NOQUEUE",
  };
  char word[9] = {0};
  unsigned length = 0;
  bool split = false;
  if (!queue) word[length++] = (char)upper(lexer->lookahead);
  advance(lexer);
  lexer->mark_end(lexer);
  if (continuation_marker(lexer->lookahead)) {
    if (!take_continuation(lexer)) return false;
    split = true;
  }
  if (!queue && word[0] == 'C' && (upper(lexer->lookahead) == 'A' || upper(lexer->lookahead) == 'F'))
    return command_key_family(lexer, valid);
  if (!queue && word[0] == 'E' && valid[POINTER_EVENT_ID_PREFIX] && digit(lexer->lookahead)) {
    lexer->result_symbol = POINTER_EVENT_ID_PREFIX;
    return key_digits(lexer, false, 0, 15);
  }
  while (alpha(lexer->lookahead)) {
    if (length == sizeof word - 1) return false;
    word[length++] = (char)upper(lexer->lookahead);
    advance(lexer);
    lexer->mark_end(lexer);
    if (continuation_marker(lexer->lookahead)) {
      if (!take_continuation(lexer) || !alpha(lexer->lookahead)) break;
      split = true;
    }
  }
  if (!split || name_char(lexer->lookahead)) return false;
  unsigned limit = queue ? sizeof words / sizeof words[0] : CONTINUED_POINTER_QUEUE - CONTINUED_POINTER_PRINT;
  for (unsigned i = queue ? CONTINUED_POINTER_QUEUE - CONTINUED_POINTER_PRINT : 0; i < limit; ++i) {
    enum Token kind = CONTINUED_POINTER_PRINT + i;
    if (valid[kind] && strcmp(word, words[i]) == 0) {
      lexer->result_symbol = kind;
      return true;
    }
  }
  return false;
}

static bool field_type(TSLexer *lexer, const bool *valid, int32_t c) {
  switch (c) {
    case 'A': return positional_symbol(lexer, valid, CHARACTER_CODE);
    case 'S': return positional_symbol(lexer, valid, ZONED_OR_SIGNED_CODE);
    case 'X': case 'N': case 'Y': case 'W': case 'I': case 'D': case 'M':
      return positional_symbol(lexer, valid, DISPLAY_KEYBOARD_SHIFT);
    case 'P': return positional_symbol(lexer, valid, PACKED_DECIMAL_TYPE);
    case 'B': return positional_symbol(lexer, valid, BINARY_NUMERIC_TYPE);
    case '5': return positional_symbol(lexer, valid, BINARY_CHARACTER_TYPE);
    case 'H': return positional_symbol(lexer, valid, HEXADECIMAL_TYPE);
    case 'F': return positional_symbol(lexer, valid, FLOATING_POINT_TYPE);
    case 'J': return positional_symbol(lexer, valid, DBCS_ONLY_TYPE);
    case 'E': return positional_symbol(lexer, valid, DBCS_EITHER_TYPE);
    case 'O': return positional_symbol(lexer, valid, DBCS_OPEN_TYPE);
    case 'G': return positional_symbol(lexer, valid, DBCS_GRAPHIC_TYPE);
    case 'L': return positional_symbol(lexer, valid, DATE_TYPE);
    case 'T': return positional_symbol(lexer, valid, TIME_TYPE);
    case 'Z': return positional_symbol(lexer, valid, TIMESTAMP_TYPE);
    default: return false;
  }
}

static bool field_direction(TSLexer *lexer, const bool *valid, int32_t c) {
  switch (c) {
    case 'I': return positional_symbol(lexer, valid, INPUT_USAGE);
    case 'O': return positional_symbol(lexer, valid, OUTPUT_USAGE);
    case 'B': return positional_symbol(lexer, valid, BOTH_USAGE);
    case 'H': return positional_symbol(lexer, valid, HIDDEN_USAGE);
    case 'P': return positional_symbol(lexer, valid, PROGRAM_TO_SYSTEM_USAGE);
    case 'M': return positional_symbol(lexer, valid, MESSAGE_USAGE);
    case 'N': return positional_symbol(lexer, valid, NEITHER_USAGE);
    default: return false;
  }
}

static bool continuation_prefix(TSLexer *lexer, bool strip) {
  for (unsigned col = 0; col < 44; ++col) {
    int32_t c = lexer->lookahead;
    if (!blank(c) && !(col == 5 && upper(c) == 'A') && !(col < 5 && digit(c)))
      return false;
    advance(lexer);
  }
  if (strip) while (blank(lexer->lookahead)) advance(lexer);
  return !lexer->eof(lexer) && !newline(lexer->lookahead);
}

static bool continuation_body(TSLexer *lexer, bool strip) {
  while (blank(lexer->lookahead)) advance(lexer);
  if (!newline(lexer->lookahead)) return false;
  eat_newline(lexer);
  return continuation_prefix(lexer, strip);
}

static bool continuation_after_marker(TSLexer *lexer, enum Token kind, bool strip) {
  return continuation_body(lexer, strip) && emit(lexer, kind);
}

static bool parameter_continuation(TSLexer *lexer, enum Token kind, bool strip) {
  advance(lexer);
  return continuation_after_marker(lexer, kind, strip);
}

static bool continuation_marker(int32_t c) { return c == '+' || c == '-'; }

static bool take_continuation(TSLexer *lexer) {
  bool strip = lexer->lookahead == '+';
  advance(lexer);
  return continuation_body(lexer, strip);
}

static bool continued_display_option(TSLexer *lexer, const bool *valid) {
  static const struct { char word[12]; enum Token token; } options[] = {
    {"MIN", CONTINUED_CCSID_MIN}, {"LEN", CONTINUED_CCSID_LEN}, {"CONVERT", CONTINUED_CCSID_CONVERT},
    {"NOCONVERT", CONTINUED_CCSID_NOCONVERT}, {"NORMALIZE", CONTINUED_CCSID_NORMALIZE}, {"REFC", CONTINUED_CCSID_REFC},
    {"DFT", CONTINUED_WINDOW_DEFAULT}, {"MSGLIN", CONTINUED_WINDOW_MSGLIN}, {"NOMSGLIN", CONTINUED_WINDOW_NOMSGLIN},
    {"RSTCSR", CONTINUED_WINDOW_RSTCSR}, {"NORSTCSR", CONTINUED_WINDOW_NORSTCSR},
    {"END", CONTINUED_CLEAR_END}, {"NO", CONTINUED_CLEAR_NO}, {"ALL", CONTINUED_CLEAR_ALL},
    {"ERASE", CONTINUED_UNLOCK_ERASE}, {"MDTOFF", CONTINUED_UNLOCK_MDTOFF}, {"VAR", CONTINUED_SLNO_VAR},
    {"JOB", CONTINUED_DATE_JOB}, {"SYS", CONTINUED_DATE_SYS}, {"Y", CONTINUED_DATE_Y}, {"YY", CONTINUED_DATE_YY},
    {"MDY", CONTINUED_CONFIGURABLE_DATE}, {"DMY", CONTINUED_CONFIGURABLE_DATE},
    {"YMD", CONTINUED_CONFIGURABLE_DATE}, {"JUL", CONTINUED_CONFIGURABLE_DATE},
    {"ISO", CONTINUED_FIXED_TEMPORAL_FORMAT}, {"USA", CONTINUED_FIXED_TEMPORAL_FORMAT},
    {"EUR", CONTINUED_FIXED_TEMPORAL_FORMAT}, {"JIS", CONTINUED_FIXED_TEMPORAL_FORMAT},
    {"MDYY", CONTINUED_FOUR_DIGIT_PROJECTION}, {"DMYY", CONTINUED_FOUR_DIGIT_PROJECTION},
    {"YYMD", CONTINUED_FOUR_DIGIT_PROJECTION}, {"LONGJUL", CONTINUED_LONG_JULIAN_PROJECTION},
    {"CMDY", CONTINUED_CENTURY_PROJECTION}, {"CDMY", CONTINUED_CENTURY_PROJECTION}, {"CYMD", CONTINUED_CENTURY_PROJECTION},
    {"MY", CONTINUED_MONTH_YEAR_PROJECTION}, {"YM", CONTINUED_MONTH_YEAR_PROJECTION},
    {"MYY", CONTINUED_MONTH_YEAR_PROJECTION}, {"YYM", CONTINUED_MONTH_YEAR_PROJECTION},
    {"HMS", CONTINUED_TIME_HMS}, {"SINGLE", CONTINUED_FLOAT_SINGLE}, {"DOUBLE", CONTINUED_FLOAT_DOUBLE},
    {"RECNAME", CONTINUED_CURSOR_RECNAME}, {"WINDOW", CONTINUED_CURSOR_WINDOW}, {"MOUSE", CONTINUED_CURSOR_MOUSE},
    {"CURSOR", CONTINUED_ENTRY_CURSOR}, {"NOCURSOR", CONTINUED_ENTRY_NO_CURSOR},
    {"NULL", CONTINUED_NULL}, {"DESCEND", CONTINUED_DESCEND_OPTION},
    {"INCNULL", CONTINUED_INCNULL}, {"EXCNULL", CONTINUED_EXCNULL},
    {"MDTON", CONTINUED_TAGS_ON}, {"ALL", CONTINUED_TAGS_ALL}, {"UNPR", CONTINUED_TAGS_UNPROTECTED},
    {"CUR", CONTINUED_MAP_CURRENT}, {"SEPARATOR", CONTINUED_MENU_SEPARATOR}, {"NOSEPARATOR", CONTINUED_MENU_SEPARATOR},
    {"RCD", CONTINUED_HELP_RCD}, {"NONE", CONTINUED_NONE_OPTION}, {"PGM", CONTINUED_PRINT_PROGRAM},
  };
  char word[12] = {0};
  unsigned length = 0;
  bool split = false;
  advance(lexer);
  while (true) {
    if (continuation_marker(lexer->lookahead)) {
      if (!take_continuation(lexer) || !alpha(lexer->lookahead)) break;
      split = true;
    }
    if (!alpha(lexer->lookahead)) break;
    if (length == sizeof word - 1) return false;
    word[length++] = (char)upper(lexer->lookahead);
    advance(lexer);
    lexer->mark_end(lexer);
  }
  if (!split || name_char(lexer->lookahead)) return false;
  for (unsigned i = 0; i < sizeof options / sizeof options[0]; ++i) {
    enum Token token = options[i].token;
    if (valid[token] && strcmp(word, options[i].word) == 0) {
      lexer->result_symbol = token;
      return true;
    }
  }
  return false;
}

static bool continued_temporal_separator(TSLexer *lexer, enum Token token) {
  bool split = false, consumed_dash = false;
  advance(lexer);
  int32_t c = lexer->lookahead;
  if (continuation_marker(c)) {
    advance(lexer);
    if (newline(lexer->lookahead) || blank(lexer->lookahead)) {
      if (!continuation_body(lexer, c == '+')) return false;
      split = true;
      c = lexer->lookahead;
    } else {
      consumed_dash = c == '-';
    }
  }
  bool shared = c == '.' || c == ',' || c == ' ';
  if (!(shared || (token == CONTINUED_DATE_SEPARATOR ? c == '-' || c == '/' : c == ':'))) return false;
  if (!consumed_dash) advance(lexer);
  if (continuation_marker(lexer->lookahead)) {
    if (!take_continuation(lexer)) return false;
    split = true;
  }
  if (!split || lexer->lookahead != '\'') return false;
  advance(lexer);
  return emit(lexer, token);
}

static bool display_size_name(TSLexer *lexer, const bool *valid) {
  bool allow_split = valid[CONTINUED_DS3] || valid[CONTINUED_DS4] || valid[CONTINUED_CUSTOM_DISPLAY_SIZE];
  bool split = false;
  advance(lexer);
  if (allow_split && continuation_marker(lexer->lookahead)) {
    if (!take_continuation(lexer)) return false;
    split = true;
  }
  if (!alpha(lexer->lookahead)) return false;
  const char *standard = "DS";
  unsigned length = 0;
  bool named = true;
  int32_t digit_suffix = 0;
  for (;;) {
    while (alpha(lexer->lookahead) || digit(lexer->lookahead) || lexer->lookahead == '_') {
      int32_t c = upper(lexer->lookahead);
      if (length < 2) named = named && c == standard[length];
      else if (length == 2) {
        digit_suffix = c;
        named = named && (c == '3' || c == '4');
      } else named = false;
      if (++length > 7) return false;
      advance(lexer);
    }
    lexer->mark_end(lexer);
    if (!allow_split || !continuation_marker(lexer->lookahead) || !take_continuation(lexer) ||
        !(alpha(lexer->lookahead) || digit(lexer->lookahead) || lexer->lookahead == '_'))
      break;
    split = true;
  }
  named = named && length == 3;
  enum Token kind = split
    ? (named ? (digit_suffix == '3' ? CONTINUED_DS3 : CONTINUED_DS4) : CONTINUED_CUSTOM_DISPLAY_SIZE)
    : (named ? NAMED_DISPLAY_SIZE : CUSTOM_DISPLAY_SIZE);
  lexer->result_symbol = kind;
  return valid[kind];
}

static bool continued_display_dimension(TSLexer *lexer, const bool *valid) {
  if (lexer->lookahead == '0') return false;
  unsigned length = 0, value = 0;
  bool split = false;
  do {
    while (digit(lexer->lookahead)) {
      if (++length > 3) return false;
      value = value * 10 + (unsigned)(lexer->lookahead - '0');
      advance(lexer);
    }
    lexer->mark_end(lexer);
    if (!continuation_marker(lexer->lookahead) || !take_continuation(lexer) || !digit(lexer->lookahead))
      break;
    split = true;
  } while (true);
  if (!split) return false;
  enum Token kind;
  switch (value) {
    case 24: kind = CONTINUED_DISPLAY_24; break;
    case 80: kind = CONTINUED_DISPLAY_80; break;
    case 27: kind = CONTINUED_DISPLAY_27; break;
    case 132: kind = CONTINUED_DISPLAY_132; break;
    default: return false;
  }
  lexer->result_symbol = kind;
  return valid[kind];
}

static bool quoted_object_name(TSLexer *lexer, const bool *valid) {
  unsigned length = 0;
  bool split = false;
  advance(lexer);
  while (lexer->lookahead != '"') {
    int32_t c = lexer->lookahead;
    if (c <= 0x20 || c == 0x7f || c == '*' || c == '?' || c == '\'') return false;
    advance(lexer);
    if (continuation_marker(c) && (blank(lexer->lookahead) || newline(lexer->lookahead))) {
      if (!continuation_body(lexer, c == '+')) return false;
      split = true;
    } else if (++length > 8) {
      return false;
    }
  }
  advance(lexer);
  enum Token kind = split ? CONTINUED_QUOTED_OBJECT_NAME : QUOTED_OBJECT_NAME;
  return length && valid[kind] && emit(lexer, kind);
}

static bool continued_system36_message_file(TSLexer *lexer, bool split);

static bool continued_file_selector(TSLexer *lexer, const bool *valid) {
  advance(lexer);
  bool split = continuation_marker(lexer->lookahead);
  if (split && !take_continuation(lexer)) return false;
  const int32_t first = upper(lexer->lookahead);
  if (first != 'L' && first != 'C')
    return valid[CONTINUED_SYSTEM36_MESSAGE_FILE] && continued_system36_message_file(lexer, split);
  enum Token kind = first == 'L' ? CONTINUED_LIBRARY_LIST_SELECTOR : CONTINUED_CURRENT_LIBRARY_SELECTOR;
  if (!valid[kind]) return false;
  const char *expected = first == 'L' ? "LIBL" : "CURLIB";
  while (*expected) {
    if (upper(lexer->lookahead) != *expected++) return false;
    advance(lexer);
    if (*expected && continuation_marker(lexer->lookahead)) {
      if (!take_continuation(lexer)) return false;
      split = true;
    }
  }
  return split && !name_char(lexer->lookahead) && emit(lexer, kind);
}

static bool bounded_name(TSLexer *lexer, const bool *valid, enum Token plain, enum Token continued) {
  const bool object = plain == BASIC_OBJECT_NAME;
  const int32_t first = upper(lexer->lookahead);
  unsigned length = 0;
  bool split = false;
  do {
    do {
      if (++length > 10 && plain != LEGACY_PARAMETER_FIELD_NAME) return false;
      advance(lexer);
    } while (name_char(lexer->lookahead) || (object && lexer->lookahead == '.'));
    if (!split && length == 1 && lexer->lookahead == '\'') {
      if (first == 'X' && valid[CONTINUED_HEXADECIMAL_OPEN]) return false;
      if (first == 'G' && valid[DBCS_GRAPHIC_OPEN]) {
        advance(lexer);
        return lexer->lookahead == SHIFT_OUT && emit(lexer, DBCS_GRAPHIC_OPEN);
      }
    }
    lexer->mark_end(lexer);
    if (!continuation_marker(lexer->lookahead) || !take_continuation(lexer)) break;
    if (!split && length == 1 && first == 'X' && lexer->lookahead == '\'' && valid[CONTINUED_HEXADECIMAL_OPEN]) {
      advance(lexer);
      return emit(lexer, CONTINUED_HEXADECIMAL_OPEN);
    }
    if (!name_char(lexer->lookahead) && !(object && lexer->lookahead == '.')) break;
    split = true;
  } while (true);
  const enum Token kind = split ? continued : plain;
  lexer->result_symbol = kind;
  return valid[kind];
}

static bool continued_color(TSLexer *lexer, const bool *valid) {
  static const char codes[][4] = {"BLU", "GRN", "WHT", "RED", "TRQ", "YLW", "PNK"};
  char spelling[3];
  bool split = false;
  for (unsigned i = 0; i < sizeof spelling; ++i) {
    if (i && continuation_marker(lexer->lookahead)) {
      if (!take_continuation(lexer)) return false;
      split = true;
    }
    if (!alpha(lexer->lookahead)) return false;
    spelling[i] = (char)upper(lexer->lookahead);
    advance(lexer);
  }
  if (!split || name_char(lexer->lookahead)) return false;
  for (unsigned i = 0; i < sizeof codes / sizeof codes[0]; ++i) {
    enum Token kind = CONTINUED_BLU + i;
    if (valid[kind] && spelling[0] == codes[i][0] && spelling[1] == codes[i][1] && spelling[2] == codes[i][2])
      return emit(lexer, kind);
  }
  return false;
}

static bool continued_bare_option(TSLexer *lexer, const bool *valid) {
  static const char codes[][5] = {
    "AB", "ME", "MF", "M10", "M10F", "M11", "M11F", "VN", "VNE", "ER", "FE", "LC", "RB", "RZ", "RL", "RLTB",
  };
  static const struct { char word[7]; enum Token token; } options[] = {
    {"BL", CONTINUED_INPUT_BLINK}, {"CS", CONTINUED_INPUT_CS}, {"HI", CONTINUED_INPUT_HI},
    {"RI", CONTINUED_INPUT_RI}, {"UL", CONTINUED_INPUT_UL},
    {"MDT", CONTINUED_DISPLAY_MDT}, {"ND", CONTINUED_DISPLAY_ND}, {"OID", CONTINUED_DISPLAY_OID},
    {"PC", CONTINUED_DISPLAY_PC}, {"PR", CONTINUED_DISPLAY_PR}, {"SP", CONTINUED_DISPLAY_SP},
    {"RA", CONTINUED_AUTO_ENTER}, {"RAB", CONTINUED_AUTO_ALIGNMENT}, {"RAZ", CONTINUED_AUTO_ALIGNMENT},
    {"BLU", CONTINUED_GRID_COLOR}, {"GRN", CONTINUED_GRID_COLOR}, {"CYAN", CONTINUED_GRID_COLOR},
    {"RED", CONTINUED_GRID_COLOR}, {"VLT", CONTINUED_GRID_COLOR}, {"YLW", CONTINUED_GRID_COLOR},
    {"WHT", CONTINUED_GRID_COLOR}, {"GRY", CONTINUED_GRID_COLOR}, {"LBLU", CONTINUED_GRID_COLOR},
    {"LGRN", CONTINUED_GRID_COLOR}, {"LTRQ", CONTINUED_GRID_COLOR}, {"LRED", CONTINUED_GRID_COLOR},
    {"LVLT", CONTINUED_GRID_COLOR}, {"LYLW", CONTINUED_GRID_COLOR}, {"HWHT", CONTINUED_GRID_COLOR},
    {"BLK", CONTINUED_GRID_COLOR}, {"NONE", CONTINUED_GRID_COLOR},
    {"SLD", CONTINUED_GRID_STROKE}, {"THK", CONTINUED_GRID_STROKE}, {"DBL", CONTINUED_GRID_STROKE},
    {"DOT", CONTINUED_GRID_STROKE}, {"DSH", CONTINUED_GRID_STROKE}, {"THKDSH", CONTINUED_GRID_STROKE},
    {"DBLDSH", CONTINUED_GRID_STROKE}, {"NONE", CONTINUED_GRID_STROKE},
    {"PLAIN", CONTINUED_GRID_PLAIN}, {"HRZ", CONTINUED_GRID_HRZ}, {"VRT", CONTINUED_GRID_VRT},
    {"HRZVRT", CONTINUED_GRID_HRZVRT}, {"UPPER", CONTINUED_GRID_EDGE}, {"LOWER", CONTINUED_GRID_EDGE},
    {"LEFT", CONTINUED_GRID_EDGE}, {"RIGHT", CONTINUED_GRID_EDGE},
  };
  char word[7] = {0};
  unsigned length = 0;
  bool split = false;
  do {
    while (alpha(lexer->lookahead) || digit(lexer->lookahead)) {
      if (length == sizeof word - 1) return false;
      word[length++] = (char)upper(lexer->lookahead);
      advance(lexer);
    }
    if (name_char(lexer->lookahead)) return false;
    lexer->mark_end(lexer);
    if (!continuation_marker(lexer->lookahead) || !take_continuation(lexer) ||
        !(alpha(lexer->lookahead) || digit(lexer->lookahead)))
      break;
    split = true;
  } while (true);
  if (!split) return false;
  for (unsigned i = 0; i < sizeof codes / sizeof codes[0]; ++i) {
    enum Token kind = CONTINUED_CHECK_AB + i;
    if (valid[kind] && strcmp(word, codes[i]) == 0) {
      lexer->result_symbol = kind;
      return true;
    }
  }
  for (unsigned i = 0; i < sizeof options / sizeof options[0]; ++i) {
    enum Token kind = options[i].token;
    if (valid[kind] && strcmp(word, options[i].word) == 0) {
      lexer->result_symbol = kind;
      return true;
    }
  }
  return false;
}

static bool message_character(TSLexer *lexer, bool (*accept)(int32_t), bool *split) {
  if (continuation_marker(lexer->lookahead)) {
    if (!take_continuation(lexer)) return false;
    *split = true;
  }
  if (!accept(lexer->lookahead)) return false;
  advance(lexer);
  return true;
}

static bool message_prefix_initial(int32_t c) {
  return alpha(c) || c == '@' || c == '$' || c == '#';
}

static bool message_prefix_character(int32_t c) {
  return message_prefix_initial(c) || digit(c) || c == '_';
}

static bool message_hex_digits(TSLexer *lexer, unsigned length) {
  bool unused = false;
  for (unsigned i = 0; i < length; ++i)
    if (!message_character(lexer, hex_digit, &unused)) return false;
  return true;
}

static bool scan_message_prefix(TSLexer *lexer, const bool *valid) {
  bool split = false;
  if (!message_character(lexer, message_prefix_initial, &split) ||
      !message_character(lexer, message_prefix_character, &split) ||
      !message_character(lexer, message_prefix_character, &split)) return false;
  lexer->mark_end(lexer);
  // Prove adjacency for the entire fixed ID before committing to its prefix.
  if (valid[STATIC_MESSAGE_PREFIX] && message_hex_digits(lexer, 4) && !name_char(lexer->lookahead)) {
    lexer->result_symbol = STATIC_MESSAGE_PREFIX;
    return true;
  }
  lexer->result_symbol = CONTINUED_MESSAGE_PREFIX;
  return split && valid[CONTINUED_MESSAGE_PREFIX];
}

static bool scan_message_suffix(TSLexer *lexer, enum Token token) {
  if (!message_hex_digits(lexer, 2)) return false;
  lexer->mark_end(lexer);
  if ((token == MESSAGE_GROUP && !message_hex_digits(lexer, 2)) || name_char(lexer->lookahead))
    return false;
  lexer->result_symbol = token;
  return true;
}

static bool continued_system36_message_file(TSLexer *lexer, bool split) {
  char family[4] = {0};
  for (unsigned i = 0; i < sizeof family - 1; ++i) {
    if (continuation_marker(lexer->lookahead)) {
      if (!take_continuation(lexer)) return false;
      split = true;
    }
    if (!alpha(lexer->lookahead)) return false;
    family[i] = (char)upper(lexer->lookahead);
    advance(lexer);
  }
  if (strcmp(family, "USR") && strcmp(family, "PGM") && strcmp(family, "SYS")) return false;
  if (continuation_marker(lexer->lookahead)) {
    if (!take_continuation(lexer)) return false;
    split = true;
  }
  if (!split || (lexer->lookahead != '1' && lexer->lookahead != '2')) return false;
  advance(lexer);
  return !name_char(lexer->lookahead) && emit(lexer, CONTINUED_SYSTEM36_MESSAGE_FILE);
}

static bool continued_comparison(TSLexer *lexer, const bool *valid, int32_t first) {
  static const struct { char first, last; enum Token relation; } codes[] = {
    {'E', 'Q', CONTINUED_EQ}, {'N', 'E', CONTINUED_NE},
    {'G', 'T', CONTINUED_GT}, {'L', 'T', CONTINUED_LT},
    {'G', 'E', CONTINUED_GE}, {'N', 'L', CONTINUED_GE},
    {'L', 'E', CONTINUED_LE}, {'N', 'G', CONTINUED_LE},
  };
  advance(lexer);
  if (!continuation_marker(lexer->lookahead) || !take_continuation(lexer)) return false;
  int32_t last = upper(lexer->lookahead);
  for (unsigned i = 0; i < sizeof codes / sizeof codes[0]; ++i) {
    if (codes[i].first != first || codes[i].last != last || !valid[codes[i].relation]) continue;
    advance(lexer);
    return !name_char(lexer->lookahead) && emit(lexer, codes[i].relation);
  }
  return false;
}

static bool qualification_separator(TSLexer *lexer, const bool *valid) {
  bool continued = continuation_marker(lexer->lookahead);
  if (continued) {
    if (!take_continuation(lexer)) return false;
    if (lexer->lookahead != '/') return valid[SPACE] && emit(lexer, SPACE);
  }
  advance(lexer);
  if (continuation_marker(lexer->lookahead)) {
    if (!take_continuation(lexer)) return false;
    continued = true;
  }
  int32_t next = lexer->lookahead;
  if (!name_char(next) && next != '"' && next != '&') return false;
  enum Token token = continued ? CONTINUED_QUALIFICATION_SEPARATOR : QUALIFICATION_SLASH;
  return valid[token] && emit(lexer, token);
}

static bool ampersand_parameter_name(TSLexer *lexer, const bool *valid) {
  // The name must start immediately after '&', before SPACE can consume a gap.
  if (lexer->lookahead == '_' && valid[LEGACY_PARAMETER_FIELD_NAME])
    return bounded_name(lexer, valid, LEGACY_PARAMETER_FIELD_NAME, LEGACY_PARAMETER_FIELD_NAME);
  return name_initial(lexer->lookahead) &&
    bounded_name(lexer, valid, AMPERSAND_FIELD_NAME, CONTINUED_PARAMETER_FIELD_NAME);
}

static bool ccsid_number(TSLexer *lexer, const bool *valid) {
  unsigned digits = 0;
  bool continued = false;
  for (;;) {
    while (digit(lexer->lookahead)) {
      advance(lexer);
      if (++digits > 5) return false;
    }
    lexer->mark_end(lexer);
    int32_t marker = lexer->lookahead;
    if (!valid[CONTINUED_CCSID_NUMBER] || (marker != '+' && marker != '-')) break;
    advance(lexer);
    while (blank(lexer->lookahead)) advance(lexer);
    if (!newline(lexer->lookahead)) break;
    eat_newline(lexer);
    if (!continuation_prefix(lexer, marker == '+') || !digit(lexer->lookahead)) break;
    continued = true;
  }
  enum Token token = continued ? CONTINUED_CCSID_NUMBER : CCSID_NUMBER;
  lexer->result_symbol = token;
  return valid[token];
}

static bool continued_positive_integer(TSLexer *lexer, enum Token token) {
  unsigned limit = token == CONTINUED_HELP_SEQUENCE_NUMBER ? 2 : token == CONTINUED_HELP_IDENTIFIER ? 3 :
    token == CONTINUED_VARIABLE_STORAGE_LENGTH ? 5 : 0;
  unsigned maximum = token == CONTINUED_WINDOW_HEIGHT ? 25 : token == CONTINUED_WINDOW_WIDTH ? 128 :
    token == CONTINUED_DISPLAY_LINE_COUNT ? 27 : token == CONTINUED_ROW_28 ? 28 : token == CONTINUED_ROW_24 ? 24 :
    token == CONTINUED_WIDTH_132 ? 132 : token == CONTINUED_FILE_ORDINAL ? 256 :
    token == CONTINUED_CHOICE_ORDINAL ? 99 : token == CONTINUED_QUEUE_SHORT ? 276 :
    token == CONTINUED_JOIN_FROM ? 255 : token == CONTINUED_JOIN_TO ? 256 : 0;
  unsigned value = 0;
  unsigned significant_digits = 0;
  bool continued = false;
  for (;;) {
    while (digit(lexer->lookahead)) {
      if (significant_digits || lexer->lookahead != '0') ++significant_digits;
      if (limit && significant_digits > limit) return false;
      if (maximum) {
        value = value * 10 + (unsigned)(lexer->lookahead - '0');
        if (value > maximum) return false;
      }
      advance(lexer);
    }
    lexer->mark_end(lexer);
    int32_t marker = lexer->lookahead;
    if (marker != '+' && marker != '-') break;
    advance(lexer);
    while (blank(lexer->lookahead)) advance(lexer);
    if (!newline(lexer->lookahead)) break;
    eat_newline(lexer);
    if (!continuation_prefix(lexer, marker == '+') || !digit(lexer->lookahead)) break;
    continued = true;
  }
  if (token == CONTINUED_QUEUE_SHORT) {
    if (value != 10 && value != 276) return false;
    token = value == 10 ? CONTINUED_QUEUE_SHORT : CONTINUED_QUEUE_EXTENDED;
  }
  if (token == CONTINUED_JOIN_TO && value < 2) return false;
  lexer->result_symbol = token;
  return continued && (significant_digits > 0 || token == CONTINUED_HELP_SEQUENCE_NUMBER);
}

static bool help_name_character(enum Token token, int32_t c, unsigned length) {
  if (token == CONTINUED_HELP_MODULE) return alpha(c) || (length && digit(c));
  if (token == CONTINUED_HELP_LABEL && !length) return alpha(c) || c == '@' || c == '$' || c == '#';
  if (c <= ' ' || c == 0x7f || c == 0xa0 || c == 0x1680 || c == 0xfeff ||
      (c >= 0x2000 && c <= 0x200a) || c == 0x2028 || c == 0x2029 || c == 0x202f ||
      c == 0x205f || c == 0x3000 || c == '\'' || c == ',' || c == '(' || c == ')') return false;
  return token == CONTINUED_HELP_LABEL || (c != '*' && c != '/' && c != '?');
}

static bool continued_help_name(TSLexer *lexer, const bool *valid, enum Token token) {
  unsigned length = 0, extension = 0;
  bool split = false, dot = false;
  while (true) {
    int32_t c = lexer->lookahead;
    bool marker = continuation_marker(c);
    if (!marker && !help_name_character(token, c, length)) break;
    advance(lexer);
    if (marker && (blank(lexer->lookahead) || newline(lexer->lookahead))) {
      if (!length && valid[SPACE]) return continuation_after_marker(lexer, SPACE, c == '+');
      if (!length || !continuation_body(lexer, c == '+') ||
          !help_name_character(token, lexer->lookahead, length)) break;
      split = true;
      continue;
    }
    if (!help_name_character(token, c, length)) return false;
    if ((token == CONTINUED_HELP_DOCUMENT_NAME || token == CONTINUED_HELP_FOLDER_TAIL) && c == '.') {
      if (!length || dot) return false;
      dot = true;
    } else if (dot) {
      if (++extension > 3) return false;
    } else {
      unsigned maximum = token == CONTINUED_HELP_MODULE ? 32 : token == CONTINUED_HELP_LABEL ? 10 : 8;
      if (++length > maximum) return false;
    }
    lexer->mark_end(lexer);
  }
  lexer->result_symbol = token;
  return split && length && (!dot || extension);
}

static bool continued_numeric_digits(TSLexer *lexer) {
  bool split = false;
  do {
    do { advance(lexer); } while (digit(lexer->lookahead));
    lexer->mark_end(lexer);
    if (!continuation_marker(lexer->lookahead) || !take_continuation(lexer) || !digit(lexer->lookahead))
      break;
    split = true;
  } while (true);
  lexer->result_symbol = CONTINUED_NUMERIC_DIGITS;
  return split;
}

static int32_t next_numeric_character(TSLexer *lexer) {
  // A sign is a continuation only at the end of a physical row.
  while (!lexer->eof(lexer)) {
    int32_t c = lexer->lookahead;
    advance(lexer);
    if (!continuation_marker(c) || (!blank(lexer->lookahead) && !newline(lexer->lookahead))) return c;
    if (!continuation_body(lexer, c == '+')) return 0;
  }
  return 0;
}

static bool numeric_literal_start(TSLexer *lexer, const bool *valid) {
  // Validate the spelling before returning a zero-width classifier.
  // The grammar then gives separate ranges to the numeric components.
  lexer->mark_end(lexer);
  int32_t c = lexer->lookahead;
  if (c == '+' || c == '-') {
    advance(lexer);
    if (valid[SPACE] && (blank(lexer->lookahead) || newline(lexer->lookahead)))
      return continuation_after_marker(lexer, SPACE, c == '+');
  }
  c = next_numeric_character(lexer);
  bool whole = digit(c);
  enum Token kind = INTEGER_START;
  while (digit(c)) c = next_numeric_character(lexer);
  if (c == '.' || (whole && c == ',')) {
    c = next_numeric_character(lexer);
    if (digit(c)) {
      kind = DECIMAL_START;
      do { c = next_numeric_character(lexer); } while (digit(c));
    } else if (!whole) {
      return false;
    } else {
      lexer->result_symbol = INTEGER_START;
      return valid[INTEGER_START];
    }
  } else if (!whole) {
    return false;
  }
  if (whole && upper(c) == 'E') {
    c = next_numeric_character(lexer);
    if (continuation_marker(c)) c = next_numeric_character(lexer);
    if (digit(c)) kind = FLOAT_START;
  }
  lexer->result_symbol = kind;
  return valid[kind];
}

static bool description_literal(TSLexer *lexer, const bool *valid, enum Token segment) {
  bool choice = segment == CHOICE_LABEL_SEGMENT;
  if (choice && lexer->lookahead == '>') {
    advance(lexer);
    if (!valid[CHOICE_ESCAPED_GREATER] || lexer->lookahead != '>') return false;
    advance(lexer);
    return emit(lexer, CHOICE_ESCAPED_GREATER);
  }
  if (lexer->lookahead == '\'') {
    advance(lexer);
    if (!valid[DESCRIPTION_ESCAPED_QUOTE] || lexer->lookahead != '\'') return false;
    advance(lexer);
    return emit(lexer, DESCRIPTION_ESCAPED_QUOTE);
  }

  bool has_segment = false;
  while (!lexer->eof(lexer) && !newline(lexer->lookahead) && lexer->lookahead != '\'' &&
         lexer->lookahead != SHIFT_OUT && lexer->lookahead != SHIFT_IN &&
         (!choice || lexer->lookahead != '>')) {
    int32_t c = lexer->lookahead;
    if (c == '+' || c == '-') {
      lexer->mark_end(lexer);
      advance(lexer);
      while (blank(lexer->lookahead)) advance(lexer);
      if (newline(lexer->lookahead)) {
        // Return any text preceding the marker before scanning the marker itself.
        if (has_segment) {
          lexer->result_symbol = segment;
          return true;
        }
        bool strip = c == '+';
        enum Token mode = strip ? DESCRIPTION_STRIP_CONTINUATION : DESCRIPTION_PRESERVE_CONTINUATION;
        eat_newline(lexer);
        return valid[mode] && continuation_prefix(lexer, strip) && emit(lexer, mode);
      }
    } else {
      advance(lexer);
    }
    has_segment = true;
  }
  return has_segment && emit(lexer, segment);
}

static bool single_literal_character(TSLexer *lexer, const bool *valid, enum Token token) {
  int32_t c = lexer->lookahead;
  bool closing = token == WINDOW_BORDER_CLOSE;
  if (token == CHOICE_MNEMONIC_CHARACTER) {
    if (c <= ' ' || c == '>' || c == 0x7f) return false;
  } else if (!c || newline(c) || c == SHIFT_OUT || c == SHIFT_IN) {
    return false;
  }
  if (closing && c != '\'' && c != '+' && c != '-') return false;
  advance(lexer);
  if (c == '\'') {
    if (closing) return emit(lexer, token);
    if (lexer->lookahead != '\'') return false;
    advance(lexer);
  } else if (c == '+' || c == '-') {
    lexer->mark_end(lexer);
    while (blank(lexer->lookahead)) advance(lexer);
    if (newline(lexer->lookahead)) {
      bool strip = c == '+';
      enum Token mode = strip ? DESCRIPTION_STRIP_CONTINUATION : DESCRIPTION_PRESERVE_CONTINUATION;
      eat_newline(lexer);
      return valid[mode] && continuation_prefix(lexer, strip) && emit(lexer, mode);
    }
    if (closing) return false;
    lexer->result_symbol = token;
    return true;
  }
  return emit(lexer, token);
}

static unsigned scan_dbcs_payload(TSLexer *lexer) {
  unsigned count = 0;
  while (!lexer->eof(lexer) && !newline(lexer->lookahead) &&
         lexer->lookahead != SHIFT_IN && lexer->lookahead != SHIFT_OUT) {
    advance(lexer);
    ++count;
  }
  return lexer->lookahead == SHIFT_IN ? count : 0;
}

static bool quoted_string(TSLexer *lexer, bool heading) {
  bool continued = false;
  int32_t last = 0;
  unsigned length = 0, blanks = 0;
  advance(lexer);
  // Check a heading's decoded width, but consume only its opener so the
  // grammar can parse the literal into individual segments afterwards.
  if (heading) lexer->mark_end(lexer);
  while (!lexer->eof(lexer)) {
    int32_t c = lexer->lookahead;
    if (c == SHIFT_OUT) {
      advance(lexer);
      unsigned characters = scan_dbcs_payload(lexer);
      if (!characters) return false;
      advance(lexer);
      length += blanks + characters + 2;
      blanks = 0;
      last = SHIFT_IN;
    } else if (c == SHIFT_IN) {
      return false;
    } else if (c == '\'') {
      advance(lexer);
      if (lexer->lookahead != '\'') {
        if (!heading) return continued && emit(lexer, CONTINUED_STRING);
        lexer->result_symbol = COLUMN_HEADING_OPEN;
        return length + blanks <= 20;
      }
      advance(lexer);
      length += blanks + 1;
      blanks = 0;
      last = c;
    } else if (newline(c)) {
      if (last != '+' && last != '-') return false;
      eat_newline(lexer);
      if (!continuation_prefix(lexer, last == '+')) return false;
      continued = true;
      --length;
      blanks = 0;
      last = 0;
    } else {
      if (blank(c)) {
        ++blanks;
      } else {
        length += blanks + 1;
        blanks = 0;
        last = c;
      }
      advance(lexer);
    }
  }
  return false;
}

static bool continued_identifier(TSLexer *lexer, const bool *valid, bool alias) {
  bool continued = false;
  char code[4] = {0};
  unsigned length = 0, alias_length = 0;
  do {
    while (name_char(lexer->lookahead)) {
      if (alias) {
        int32_t c = lexer->lookahead;
        if (!(alpha(c) || digit(c) || c == '_') || ++alias_length > 30) return false;
      }
      if (length < 3) code[length++] = (char)upper(lexer->lookahead);
      else length = 4;
      advance(lexer);
    }
    lexer->mark_end(lexer);
    int32_t marker = lexer->lookahead;
    if (!continuation_marker(marker)) break;
    if (!take_continuation(lexer)) break;
    if (!alias && valid[CONTINUED_HEXADECIMAL_OPEN] && !continued &&
        length == 1 && code[0] == 'X' && lexer->lookahead == '\'') {
      advance(lexer);
      return emit(lexer, CONTINUED_HEXADECIMAL_OPEN);
    }
    if (!name_char(lexer->lookahead)) break;
    continued = true;
  } while (true);
  if (!continued) return false;
  const bool title = length == 2 &&
    ((code[0] == 'B' && code[1] == 'L') || (code[0] == 'C' && code[1] == 'S') ||
     (code[0] == 'H' && code[1] == 'I') || (code[0] == 'N' && code[1] == 'D') ||
     (code[0] == 'R' && code[1] == 'I') || (code[0] == 'U' && code[1] == 'L'));
  enum Token token = alias ? CONTINUED_ALTERNATIVE_FIELD_NAME :
    valid[CONTINUED_TITLE_ATTRIBUTE] && title ? CONTINUED_TITLE_ATTRIBUTE : CONTINUED_IDENTIFIER;
  lexer->result_symbol = token;
  return valid[token];
}

static bool split_dspatr(TSLexer *lexer) {
  const char *expected = "*DSPATR";
  bool continued = false;
  while (*expected) {
    int32_t c = upper(lexer->lookahead);
    if (c == *expected) {
      ++expected;
      advance(lexer);
    } else if (c == '+' || c == '-') {
      advance(lexer);
      while (blank(lexer->lookahead)) advance(lexer);
      if (!newline(lexer->lookahead)) return false;
      eat_newline(lexer);
      if (!continuation_prefix(lexer, c == '+')) return false;
      continued = true;
    } else {
      return false;
    }
  }
  return continued && !name_char(lexer->lookahead) && emit(lexer, SPLIT_DSPATR);
}

static bool next_line_starts_constant(TSLexer *lexer) {
  // Blank and comment rows can separate a coordinate entry from its source.
  do {
    eat_newline(lexer);
    int32_t previous = 0;
    for (unsigned col = 0; col < 44 && !lexer->eof(lexer) && !newline(lexer->lookahead); ++col) {
      int32_t c = upper(lexer->lookahead);
      if ((col == 6 && c == '*') ||
          (col == 5 && previous == '*' && (c == '*' || c == 'A'))) {
        while (!lexer->eof(lexer) && !newline(lexer->lookahead)) advance(lexer);
        break;
      }
      if (col == 5 && c == '*') {
        advance(lexer);
        if (lexer->lookahead != '*') return false;
        continue;
      }
      if (!blank(c) && !(col == 5 && c == 'A') && !(col < 5 && digit(c)) && !(col == 4 && c == '*'))
        return false;
      previous = c;
      advance(lexer);
    }
    while (blank(lexer->lookahead)) advance(lexer);
  } while (newline(lexer->lookahead));
  if (lexer->lookahead == '\'') return true;
  char word[8];
  unsigned length = 0;
  while (name_char(lexer->lookahead) && length < sizeof(word)) {
    word[length++] = (char)upper(lexer->lookahead);
    advance(lexer);
  }
  if (name_char(lexer->lookahead)) return false;
  return (length == 3 && !memcmp(word, "DFT", 3) && lexer->lookahead == '(') ||
    (length == 4 && (!memcmp(word, "DATE", 4) || !memcmp(word, "TIME", 4) || !memcmp(word, "USER", 4))) ||
    (length == 6 && !memcmp(word, "MSGCON", 6)) ||
    (length == 7 && !memcmp(word, "SYSNAME", 7));
}

static enum Token inspect_location_tail(TSLexer *lexer, unsigned col, bool labeled) {
  bool row = false, column = false, relative = false;
  while (col < 44 && !lexer->eof(lexer) && !newline(lexer->lookahead)) {
    const int32_t c = lexer->lookahead;
    if (!blank(c)) {
      if (col >= 41 && !column && !relative && c == '+') relative = true;
      else {
        if (!digit(c)) return CONSTANT_START;
        if (col < 41) row = true;
        else column = true;
      }
    }
    ++col;
    advance(lexer);
  }
  while (blank(lexer->lookahead)) advance(lexer);
  if (!(row || relative) || !column || !(lexer->eof(lexer) || newline(lexer->lookahead)))
    return CONSTANT_START;
  // An unmarked position plus a following output-only keyword defines a new constant.
  if (!labeled && newline(lexer->lookahead) && next_line_starts_constant(lexer)) return CONSTANT_START;
  return ALTERNATE_LOCATION_START;
}

static enum Token inspect_line(TSLexer *lexer, unsigned *width, bool check_alternate) {
  bool prefix_content = false, guard_content = false, body_content = false;
  bool alternate = check_alternate, size_ended = false, size_negated = false;
  unsigned size_length = 0;
  int32_t previous = 0;
  enum Token kind = KEYWORD_START;
  unsigned col = 0;
  for (; !lexer->eof(lexer) && !newline(lexer->lookahead); ++col) {
    int32_t c = upper(lexer->lookahead);
    if (col >= 7 && col < 16) {
      if (col == 7 && c == 'N') size_negated = true;
      else if (blank(c)) size_ended |= size_length > 0 || size_negated;
      else {
        alternate &= !size_ended && (size_length ? name_char(c) : c == '*');
        ++size_length;
      }
    }
    if (!blank(c)) {
      if (col < 6) prefix_content = true;
      else if (col < 16) guard_content = true;
      else body_content = true;
      if ((col == 6 && c == '*') ||
          (col == 5 && previous == '*' && (c == '*' || c == 'A')) ||
          (col == 6 && previous == '*' && c == '*')) {
        kind = COMMENT_START;
        break;
      }
      if (col == 16) {
        switch (c) {
          case 'R': kind = RECORD_START; break;
          case 'K': kind = KEY_START; break;
          case 'S': kind = SELECT_START; break;
          case 'O': kind = OMIT_START; break;
          case 'J': kind = JOIN_START; break;
          case 'H': kind = HELP_START; break;
        }
        if (kind != KEYWORD_START) break;
      }
      if (col >= 18 && col < 28) { kind = FIELD_START; break; }
      if ((col == 6 || (col >= 16 && col < 38))) alternate = false;
      if (col >= 38 && col < 44) {
        kind = alternate && (!size_negated || size_length > 1) && size_length != 1 && size_length <= 8
          ? inspect_location_tail(lexer, col, size_length > 0) : CONSTANT_START;
        break;
      }
      if (col >= 44) break;
    }
    previous = c;
    advance(lexer);
  }
  *width = col;
  if (kind == COMMENT_START) return kind;
  if (!body_content && guard_content) return GUARD_MORE;
  if (!body_content) return prefix_content ? EMPTY_START : BLANK_LINE;
  return kind;
}

static bool line_kind(TSLexer *lexer, const bool *valid) {
  // Look through the guard rows to their target before deciding ownership.
  // The first physical row remains unconsumed for individual column tokens.
  lexer->mark_end(lexer);
  unsigned width;
  enum Token kind = inspect_line(lexer, &width, valid[ALTERNATE_LOCATION_START]);
  if (valid[GUARD_END] || valid[GUARD_MORE]) {
    kind = kind == GUARD_MORE ? GUARD_MORE : GUARD_END;
    if (!valid[kind]) return false;
    lexer->result_symbol = kind;
    return true;
  }
  bool preceded_by_guard = false;
  while (kind == GUARD_MORE && newline(lexer->lookahead)) {
    preceded_by_guard = true;
    eat_newline(lexer);
    kind = inspect_line(lexer, &width, false);
  }
  if (kind == BLANK_LINE) {
    if (preceded_by_guard || !valid[BLANK_LINE] || (width == 0 && lexer->eof(lexer))) return false;
    eat_newline(lexer);
    return emit(lexer, BLANK_LINE);
  }
  if (preceded_by_guard && (kind == COMMENT_START || kind == EMPTY_START)) return false;
  if (!valid[kind]) return false;
  lexer->result_symbol = kind;
  return true;
}

void *tree_sitter_dds_external_scanner_create(void) { return NULL; }
void tree_sitter_dds_external_scanner_destroy(void *payload) { (void)payload; }
unsigned tree_sitter_dds_external_scanner_serialize(void *payload, char *buffer) {
  (void)payload; (void)buffer;
  return 0;
}
void tree_sitter_dds_external_scanner_deserialize(void *payload, const char *buffer, unsigned length) {
  (void)payload; (void)buffer; (void)length;
}

bool tree_sitter_dds_external_scanner_scan(void *payload, TSLexer *lexer, const bool *valid) {
  (void)payload;
  unsigned col = lexer->get_column(lexer);
  const unsigned initial_col = col;
  if (col >= 44 && !valid[NEWLINE]) {
    if (valid[DBCS_GRAPHIC_OPEN] && !valid[BASIC_SPECIFICATION_OPERAND] && upper(lexer->lookahead) == 'G') {
      advance(lexer);
      if (lexer->lookahead != '\'') return false;
      advance(lexer);
      return lexer->lookahead == SHIFT_OUT && emit(lexer, DBCS_GRAPHIC_OPEN);
    }
    if (valid[DBCS_SHIFT_OUT] && lexer->lookahead == SHIFT_OUT) {
      advance(lexer);
      return emit(lexer, DBCS_SHIFT_OUT);
    }
    if (valid[DBCS_PAYLOAD]) return scan_dbcs_payload(lexer) && emit(lexer, DBCS_PAYLOAD);
    if (valid[DBCS_SHIFT_IN]) {
      if (lexer->lookahead != SHIFT_IN) return false;
      advance(lexer);
      return emit(lexer, DBCS_SHIFT_IN);
    }
    if (valid[DBCS_GRAPHIC_CLOSE]) {
      if (lexer->lookahead != '\'') return false;
      advance(lexer);
      return emit(lexer, DBCS_GRAPHIC_CLOSE);
    }
  }
  if (valid[HEXADECIMAL_BYTE] && !valid[NEWLINE] && col >= 44) {
    if (valid[HEXADECIMAL_CLOSE] && lexer->lookahead == '\'') {
      advance(lexer);
      return emit(lexer, HEXADECIMAL_CLOSE);
    }
    // Continue only at a physical line break, never across logical whitespace.
    if (valid[HEXADECIMAL_CONTINUATION] && continuation_marker(lexer->lookahead)) {
      return take_continuation(lexer) &&
        (hex_digit(lexer->lookahead) || (valid[HEXADECIMAL_CLOSE] && lexer->lookahead == '\'')) &&
        emit(lexer, HEXADECIMAL_CONTINUATION);
    }
    if (!hex_digit(lexer->lookahead)) return false;
    advance(lexer);
    bool split = continuation_marker(lexer->lookahead);
    if (split && (!valid[CONTINUED_HEXADECIMAL_BYTE] || !take_continuation(lexer))) return false;
    if (!hex_digit(lexer->lookahead)) return false;
    advance(lexer);
    return emit(lexer, split ? CONTINUED_HEXADECIMAL_BYTE : HEXADECIMAL_BYTE);
  }
  if (!valid[NEWLINE] && col >= 44) {
    if (valid[WINDOW_BORDER_CLOSE]) return single_literal_character(lexer, valid, WINDOW_BORDER_CLOSE);
    if (valid[WINDOW_BORDER_CHARACTER]) return single_literal_character(lexer, valid, WINDOW_BORDER_CHARACTER);
    if (valid[CHOICE_MNEMONIC_CHARACTER]) return single_literal_character(lexer, valid, CHOICE_MNEMONIC_CHARACTER);
    if (valid[CHOICE_LABEL_SEGMENT]) return description_literal(lexer, valid, CHOICE_LABEL_SEGMENT);
    if (valid[DESCRIPTION_SEGMENT]) return description_literal(lexer, valid, DESCRIPTION_SEGMENT);
  }
  if (valid[DEFAULT_EMPTY_STRING] && !valid[NEWLINE] && col >= 44 && lexer->lookahead == '\'') {
    advance(lexer);
    if (lexer->lookahead != '\'') return false;
    advance(lexer);
    // A third quote means the first two are not a complete empty literal.
    return lexer->lookahead != '\'' && emit(lexer, DEFAULT_EMPTY_STRING);
  }
  if (col == 0) {
    if (valid[ALTERNATE_LOCATION_START]) return line_kind(lexer, valid);
    for (enum Token kind = BLANK_LINE; kind <= GUARD_END; ++kind)
      if (valid[kind]) return line_kind(lexer, valid);
  }
  if (col >= 44 && !valid[NEWLINE] && lexer->lookahead == '\'' &&
      (valid[CONTINUED_DATE_SEPARATOR] || valid[CONTINUED_TIME_SEPARATOR]))
    return continued_temporal_separator(lexer, valid[CONTINUED_DATE_SEPARATOR] ? CONTINUED_DATE_SEPARATOR :
                                        CONTINUED_TIME_SEPARATOR);
  if ((valid[CONTINUED_STRING] || valid[COLUMN_HEADING_OPEN]) && col >= 44 && lexer->lookahead == '\'')
    return quoted_string(lexer, valid[COLUMN_HEADING_OPEN]);
  if (col >= 44 && !valid[NEWLINE] && lexer->lookahead == '"' &&
      (valid[QUOTED_OBJECT_NAME] || valid[CONTINUED_QUOTED_OBJECT_NAME]))
    return quoted_object_name(lexer, valid);
  if (col >= 44 && !valid[NEWLINE] && lexer->lookahead == '*' &&
      (valid[CONTINUED_LIBRARY_LIST_SELECTOR] || valid[CONTINUED_CURRENT_LIBRARY_SELECTOR] ||
       valid[CONTINUED_SYSTEM36_MESSAGE_FILE]))
    return continued_file_selector(lexer, valid);
  if (col >= 44 && !valid[NEWLINE] && name_initial(lexer->lookahead)) {
    if (valid[BASIC_OBJECT_NAME] || valid[CONTINUED_BASIC_OBJECT_NAME])
      return bounded_name(lexer, valid, BASIC_OBJECT_NAME, CONTINUED_BASIC_OBJECT_NAME);
    if (valid[BASIC_SPECIFICATION_OPERAND] || valid[CONTINUED_SPECIFICATION_OPERAND])
      return bounded_name(lexer, valid, BASIC_SPECIFICATION_OPERAND, CONTINUED_SPECIFICATION_OPERAND);
  }
  if (col >= 44 && !valid[NEWLINE]) {
    if ((valid[STATIC_MESSAGE_PREFIX] || valid[CONTINUED_MESSAGE_PREFIX]) && message_prefix_initial(lexer->lookahead))
      return scan_message_prefix(lexer, valid);
    if ((valid[MESSAGE_GROUP] || valid[MESSAGE_SUBTYPE]) &&
        (hex_digit(lexer->lookahead) || continuation_marker(lexer->lookahead)))
      return scan_message_suffix(lexer, valid[MESSAGE_GROUP] ? MESSAGE_GROUP : MESSAGE_SUBTYPE);
  }
  if (valid[EDIT_WORD_DIGIT_SLOTS] && col >= 44 && lexer->lookahead == ' ') {
    do { advance(lexer); } while (lexer->lookahead == ' ');
    return emit(lexer, EDIT_WORD_DIGIT_SLOTS);
  }
  if (col >= 44 && valid[EDIT_WORD_STRIP_CONTINUATION] && lexer->lookahead == '+')
    return parameter_continuation(lexer, EDIT_WORD_STRIP_CONTINUATION, true);
  if (col >= 44 && valid[EDIT_WORD_PRESERVE_CONTINUATION] && lexer->lookahead == '-')
    return parameter_continuation(lexer, EDIT_WORD_PRESERVE_CONTINUATION, false);
  if (valid[CONTINUED_ALTERNATIVE_FIELD_NAME] && !valid[NEWLINE] && col >= 44 && alpha(lexer->lookahead))
    return continued_identifier(lexer, valid, true);
  if (col >= 44 && !valid[NEWLINE] && alpha(lexer->lookahead)) {
    for (enum Token kind = CONTINUED_CHECK_AB; kind <= CONTINUED_CHECK_RLTB; ++kind)
      if (valid[kind]) return continued_bare_option(lexer, valid);
    for (enum Token kind = CONTINUED_INPUT_BLINK; kind <= CONTINUED_GRID_EDGE; ++kind)
      if (valid[kind]) return continued_bare_option(lexer, valid);
    for (enum Token kind = CONTINUED_DISPLAY_MDT; kind <= CONTINUED_DISPLAY_SP; ++kind)
      if (valid[kind]) return continued_bare_option(lexer, valid);
  }
  if (col >= 44 && !valid[NEWLINE]) {
    for (enum Token kind = CONTINUED_HELP_LABEL; kind <= CONTINUED_HELP_FOLDER_TAIL; ++kind)
      if (valid[kind] && help_name_character(kind, lexer->lookahead, 0))
        return continued_help_name(lexer, valid, kind);
  }
  if ((valid[CONTINUED_IDENTIFIER] || valid[CONTINUED_TITLE_ATTRIBUTE] ||
       (valid[CONTINUED_HEXADECIMAL_OPEN] && upper(lexer->lookahead) == 'X')) && col >= 44 &&
      name_char(lexer->lookahead) && !digit(lexer->lookahead))
    return continued_identifier(lexer, valid, false);
  if (col >= 44 && (valid[PROTECTED_MASK_RUN] || valid[EDITABLE_MASK_RUN] || valid[MASK_CONTINUATION])) {
    int32_t c = lexer->lookahead;
    if ((valid[PROTECTED_MASK_RUN] && c == '&') || (valid[EDITABLE_MASK_RUN] && c == ' ')) {
      do { advance(lexer); } while (lexer->lookahead == c);
      return emit(lexer, c == '&' ? PROTECTED_MASK_RUN : EDITABLE_MASK_RUN);
    }
    if (valid[MASK_CONTINUATION] && (c == '+' || c == '-'))
      return parameter_continuation(lexer, MASK_CONTINUATION, c == '+');
  }
  if ((valid[NAMED_DISPLAY_SIZE] || valid[CUSTOM_DISPLAY_SIZE] || valid[CONTINUED_DS3] ||
       valid[CONTINUED_DS4] || valid[CONTINUED_CUSTOM_DISPLAY_SIZE]) && col >= 44 && lexer->lookahead == '*')
    return display_size_name(lexer, valid);
  if (valid[SPLIT_DSPATR] && col >= 44 && lexer->lookahead == '*')
    return split_dspatr(lexer);
  if (col >= 44 && !valid[NEWLINE] && lexer->lookahead == '*') {
    for (enum Token token = CONTINUED_CCSID_MIN; token <= CONTINUED_CCSID_REFC; ++token)
      if (valid[token]) return continued_display_option(lexer, valid);
    for (enum Token token = CONTINUED_WINDOW_DEFAULT; token <= CONTINUED_SLNO_VAR; ++token)
      if (valid[token]) return continued_display_option(lexer, valid);
    for (enum Token token = CONTINUED_DATE_JOB; token <= CONTINUED_ENTRY_NO_CURSOR; ++token)
      if (valid[token]) return continued_display_option(lexer, valid);
    for (enum Token token = CONTINUED_NULL; token <= CONTINUED_PRINT_PROGRAM; ++token)
      if (valid[token]) return continued_display_option(lexer, valid);
  }
  if (valid[CCSID_NUMBER] && col >= 44 && digit(lexer->lookahead))
    return ccsid_number(lexer, valid);
  if (col >= 44 && !valid[NEWLINE] && valid[CCSID_SOURCE_SIGIL] && lexer->lookahead == '&') {
    advance(lexer);
    if (continuation_marker(lexer->lookahead) && !take_continuation(lexer)) return false;
    return name_char(lexer->lookahead) && !digit(lexer->lookahead) && emit(lexer, CCSID_SOURCE_SIGIL);
  }
  if (col >= 44 && digit(lexer->lookahead)) {
    if (!valid[NEWLINE] && valid[CONTINUED_RESPONSE_INDICATOR])
      return key_digits(lexer, true, 1, 99) && emit(lexer, CONTINUED_RESPONSE_INDICATOR);
    for (enum Token token = CONTINUED_ROW_28; token <= CONTINUED_CHOICE_ORDINAL; ++token)
      if (valid[token]) return continued_positive_integer(lexer, token);
    if (valid[CONTINUED_QUEUE_SHORT] || valid[CONTINUED_QUEUE_EXTENDED])
      return continued_positive_integer(lexer, CONTINUED_QUEUE_SHORT) && valid[lexer->result_symbol];
    if (valid[CONTINUED_JOIN_FROM] || valid[CONTINUED_JOIN_TO])
      return continued_positive_integer(lexer, valid[CONTINUED_JOIN_FROM] ? CONTINUED_JOIN_FROM : CONTINUED_JOIN_TO);
    for (enum Token token = CONTINUED_WINDOW_HEIGHT; token <= CONTINUED_DISPLAY_LINE_COUNT; ++token)
      if (valid[token]) return continued_positive_integer(lexer, token);
    if (valid[CONTINUED_DISPLAY_24] || valid[CONTINUED_DISPLAY_80] ||
        valid[CONTINUED_DISPLAY_27] || valid[CONTINUED_DISPLAY_132])
      return continued_display_dimension(lexer, valid);
    if (!valid[NEWLINE] && valid[CONTINUED_NUMERIC_DIGITS]) return continued_numeric_digits(lexer);
    if (valid[CONTINUED_POSITIVE_INTEGER])
      return continued_positive_integer(lexer, CONTINUED_POSITIVE_INTEGER);
    if (valid[CONTINUED_VARIABLE_STORAGE_LENGTH])
      return continued_positive_integer(lexer, CONTINUED_VARIABLE_STORAGE_LENGTH);
    if (valid[CONTINUED_HELP_IDENTIFIER])
      return continued_positive_integer(lexer, CONTINUED_HELP_IDENTIFIER);
    if (valid[CONTINUED_HELP_SEQUENCE_NUMBER])
      return continued_positive_integer(lexer, CONTINUED_HELP_SEQUENCE_NUMBER);
  }
  if (col >= 44 && !valid[NEWLINE] && valid[NUMERIC_COMPONENT_CONTINUATION] &&
      continuation_marker(lexer->lookahead)) {
    if (!take_continuation(lexer)) return false;
    int32_t next = lexer->lookahead;
    return (digit(next) || next == '.' || next == ',' || upper(next) == 'E' || continuation_marker(next)) &&
      emit(lexer, NUMERIC_COMPONENT_CONTINUATION);
  }
  if ((valid[AMPERSAND_FIELD_NAME] || valid[CONTINUED_PARAMETER_FIELD_NAME] ||
       valid[LEGACY_PARAMETER_FIELD_NAME]) && col >= 44)
    return ampersand_parameter_name(lexer, valid);
  // Read the event letters before SPACE can split the code.
  if (col >= 44 && !valid[NEWLINE] &&
      (valid[POINTER_UNSHIFTED] || valid[POINTER_LEFT_BUTTON] || valid[POINTER_PRESS]))
    return pointer_code_part(lexer, valid);
  if (col >= 44 && !valid[NEWLINE] && valid[POINTER_EVENT_DIGITS]) {
    if (continuation_marker(lexer->lookahead) && !take_continuation(lexer)) return false;
    return key_digits(lexer, false, 0, 15) && emit(lexer, POINTER_EVENT_DIGITS);
  }
  if (col >= 44 && !valid[NEWLINE] && (valid[INTEGER_START] || valid[DECIMAL_START] || valid[FLOAT_START]) &&
      (digit(lexer->lookahead) || lexer->lookahead == '+' || lexer->lookahead == '-' || lexer->lookahead == '.'))
    return numeric_literal_start(lexer, valid);
  bool qualify = col >= 44 && !valid[NEWLINE] &&
    (valid[QUALIFICATION_SLASH] || valid[CONTINUED_QUALIFICATION_SEPARATOR]);
  if (qualify && (lexer->lookahead == '/' || continuation_marker(lexer->lookahead)))
    return qualification_separator(lexer, valid);
  if (col >= 44 && !valid[NEWLINE] && valid[COMMAND_KEY_CONTINUATION] &&
      continuation_marker(lexer->lookahead))
    return take_continuation(lexer) && digit(lexer->lookahead) && emit(lexer, COMMAND_KEY_CONTINUATION);
  if ((valid[SPACE] || valid[ARGUMENT_GAP]) && col >= 44) {
    if (blank(lexer->lookahead)) {
      do { advance(lexer); } while (blank(lexer->lookahead));
      enum Token gap = valid[ARGUMENT_GAP] && !lexer->eof(lexer) && !newline(lexer->lookahead) &&
        lexer->lookahead != ')' ? ARGUMENT_GAP : SPACE;
      if (!valid[gap] || (qualify && lexer->lookahead == '/')) return false;
      lexer->mark_end(lexer);
      if (valid[BORDER_VALUE_MARKER] && continuation_marker(lexer->lookahead)) {
        advance(lexer);
        while (blank(lexer->lookahead)) advance(lexer);
        if (newline(lexer->lookahead)) {
          eat_newline(lexer);
          return emit(lexer, BORDER_VALUE_MARKER);
        }
        lexer->result_symbol = gap;
        return true;
      }
      if (qualify && continuation_marker(lexer->lookahead) && take_continuation(lexer) && lexer->lookahead == '/')
        return false;
      lexer->result_symbol = gap;
      return true;
    }
    if (valid[SPACE] && (lexer->lookahead == '+' || lexer->lookahead == '-'))
      return parameter_continuation(lexer, SPACE, lexer->lookahead == '+');
  }
  while (blank(lexer->lookahead)) {
    lexer->advance(lexer, true);
    ++col;
  }
  int32_t c = upper(lexer->lookahead);
  if (col >= 44 && !valid[NEWLINE] && (c == 'E' || c == 'N' || c == 'G' || c == 'L') &&
      (valid[CONTINUED_EQ] || valid[CONTINUED_NE] || valid[CONTINUED_GT] ||
       valid[CONTINUED_LT] || valid[CONTINUED_GE] || valid[CONTINUED_LE]))
    return continued_comparison(lexer, valid, c);
  if (col >= 44 && !valid[NEWLINE] && alpha(c) && (valid[CONTINUED_BLU] || valid[CONTINUED_GRN] ||
      valid[CONTINUED_WHT] || valid[CONTINUED_RED] || valid[CONTINUED_TRQ] || valid[CONTINUED_YLW] || valid[CONTINUED_PNK]))
    return continued_color(lexer, valid);
  if (valid[NEWLINE] && newline(c)) {
    eat_newline(lexer);
    return emit(lexer, NEWLINE);
  }
  if (valid[NEWLINE] && initial_col > 0 && lexer->eof(lexer))
    return emit(lexer, NEWLINE);
  if (lexer->eof(lexer)) return false;
  if (valid[FUNCTIONS] && col >= 44 && !newline(c)) return emit(lexer, FUNCTIONS);
  if (col >= 44 && !valid[NEWLINE]) {
    if (c == '*' && (valid[CONTINUED_POINTER_QUEUE] || valid[CONTINUED_POINTER_NOQUEUE]))
      return pointer_word(lexer, valid, true);
    if (c == 'E' && valid[POINTER_EVENT_ID_PREFIX]) return pointer_word(lexer, valid, false);
    if (alpha(c)) {
      for (enum Token kind = CONTINUED_POINTER_PRINT; kind <= CONTINUED_POINTER_ROLLDOWN; ++kind)
        if (valid[kind]) return pointer_word(lexer, valid, false);
    }
  }
  if (col >= 44 && c == 'C' && (valid[COMMAND_ATTENTION_PREFIX] || valid[COMMAND_FUNCTION_PREFIX]))
    return command_key_prefix(lexer, valid);
  if (col >= 44 && !valid[NEWLINE] && valid[CONTINUED_RESPONSE_KEY_NUMBER] && digit(c))
    return key_digits(lexer, true, 1, 24) && emit(lexer, CONTINUED_RESPONSE_KEY_NUMBER);
  if (valid[SEQUENCE] && col < 5 && digit(c)) return numeric(lexer, SEQUENCE, col, 5, false);
  if ((valid[FORM] || valid[EMPTY_FORM]) && col == 5 && c == 'A') {
    advance(lexer);
    lexer->mark_end(lexer);
    if (valid[EMPTY_FORM]) {
      while (blank(lexer->lookahead)) advance(lexer);
      if (newline(lexer->lookahead) || lexer->eof(lexer)) {
        lexer->result_symbol = EMPTY_FORM;
        return true;
      }
    }
    if (valid[FORM]) {
      lexer->result_symbol = FORM;
      return true;
    }
    return false;
  }
  if (valid[LEGACY_COMMENT] && (col == 4 || col == 5) && c == '*') {
    advance(lexer);
    if (lexer->lookahead != '*' && !(col == 4 && upper(lexer->lookahead) == 'A')) return false;
    do { advance(lexer); } while (!lexer->eof(lexer) && !newline(lexer->lookahead));
    return emit(lexer, LEGACY_COMMENT);
  }
  if (valid[COMMENT] && col == 6 && c == '*') {
    do { advance(lexer); } while (!lexer->eof(lexer) && !newline(lexer->lookahead));
    return emit(lexer, COMMENT);
  }
  if (valid[OR] && col == 6 && c == 'O') {
    advance(lexer);
    return emit(lexer, OR);
  }
  if (valid[AND] && col == 6 && c == 'A') {
    advance(lexer);
    return emit(lexer, AND);
  }
  if (c == 'N' && ((valid[NEGATION] && (col == 7 || col == 10 || col == 13)) ||
                    (valid[SIZE_NEGATION] && col == 7))) {
    advance(lexer);
    if (valid[SIZE_NEGATION] && col == 7 && lexer->lookahead == '*') return emit(lexer, SIZE_NEGATION);
    return valid[NEGATION] && digit(lexer->lookahead) && emit(lexer, NEGATION);
  }
  if (valid[INDICATOR] && (col == 8 || col == 11 || col == 14) && digit(c)) {
    advance(lexer);
    if (!digit(lexer->lookahead) || (c == '0' && lexer->lookahead == '0')) return false;
    advance(lexer);
    return emit(lexer, INDICATOR);
  }
  if (valid[SIZE] && col >= 7 && col < 16 && c == '*') {
    unsigned length = 0;
    advance(lexer);
    ++col;
    while (col < 16 && name_char(lexer->lookahead)) {
      advance(lexer);
      ++col;
      ++length;
    }
    return length >= 1 && length <= 7 && emit(lexer, SIZE);
  }
  if (col == 16) {
    enum Token token;
    switch (c) {
      case 'R': token = RECORD; break;
      case 'K': token = KEY; break;
      case 'S': token = SELECT; break;
      case 'O': token = OMIT; break;
      case 'J': token = JOIN; break;
      case 'H': token = HELP; break;
      default: return false;
    }
    if (!valid[token]) return false;
    advance(lexer);
    return emit(lexer, token);
  }
  if (valid[NAME] && col >= 18 && col < 28 && name_initial(c)) {
    do {
      advance(lexer);
      ++col;
    } while (col < 28 && name_char(lexer->lookahead));
    return emit(lexer, NAME);
  }
  if (valid[NO_KEY_FIELD] && col >= 18 && col <= 23 && c == '*') {
    for (const char *p = "*NONE"; *p; ++p) {
      if (upper(lexer->lookahead) != *p) return false;
      advance(lexer);
    }
    return !name_char(lexer->lookahead) && emit(lexer, NO_KEY_FIELD);
  }
  if (valid[REFERENCE] && col == 28 && c == 'R') {
    advance(lexer);
    return emit(lexer, REFERENCE);
  }
  if (col >= 29 && col < 34 && (digit(c) || c == '+' || c == '-')) {
    enum Token kind = c == '+' ? LENGTH_INCREASE : c == '-' ? LENGTH_DECREASE : ABSOLUTE_LENGTH;
    return valid[kind] && numeric(lexer, kind, col, 34, !digit(c));
  }
  if (col == 34) return field_type(lexer, valid, c);
  if (col >= 35 && col < 37 && (digit(c) || c == '+' || c == '-')) {
    enum Token kind = c == '+' ? SCALE_INCREASE : c == '-' ? SCALE_DECREASE : ABSOLUTE_SCALE;
    return valid[kind] && numeric(lexer, kind, col, 37, !digit(c));
  }
  if (col == 37) return field_direction(lexer, valid, c);
  if (valid[ROW] && col >= 38 && col < 41 && digit(c))
    return numeric(lexer, ROW, col, 41, false);
  if (valid[RELATIVE_DISPLAY_GAP] && col >= 41 && col < 43 && c == '+') {
    unsigned gap = 0;
    advance(lexer);
    for (++col; col < 44 && digit(lexer->lookahead); ++col) {
      gap = gap * 10 + (unsigned)(lexer->lookahead - '0');
      advance(lexer);
    }
    return gap > 0 && !digit(lexer->lookahead) && emit(lexer, RELATIVE_DISPLAY_GAP);
  }
  if (valid[COLUMN] && col >= 41 && col < 44 && digit(c))
    return numeric(lexer, COLUMN, col, 44, false);
  return false;
}
