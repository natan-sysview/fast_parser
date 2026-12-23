#include "tree_sitter/parser.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

// Keep the order synchronized with grammar.js.
enum Token {
  END_OF_INPUT, H, F, D, I, C, O, P, FIXED_COMMENT, DIRECTIVE_PREFIX,
  DATA_MARKER, DATA_RECORD, C_CONTINUATION, CONTROL, CONDITION, FACTOR1,
  KEYED, FILE_IO, CALL, BRANCH, EXTENDED, TRADITIONAL, FACTOR2,
  RESULT, LENGTH, DECIMALS, HIGH, LOW, EQUAL, TRAILING, FNAME, FTYPE,
  FDESIGNATION, FEOF, FADDITION, FSEQUENCE, FFORMAT, FRECLEN, FLIMITS,
  FKEYLEN, FADDRESS, FORGANIZATION, FDEVICE, DNAME, DEXT, DSTRUCT, DKIND,
  DFROM, DTO, DTYPE, DDEC, PNAME, PBOUNDARY,
  SEQUENCE_AREA, EXTENDED_LINE_BREAK, FULLY_FREE, ASSIGNMENT, PROCEDURE_CALL, COMPARISON,
  ANNOTATION_LINE, TRADITIONAL_COMMENT,
  MOVE, NUMERIC, INDICATOR_SETTING, RECORD_OUTPUT,
  IF, IF_COMPARISON, ELSEIF, ELSE, DO, LOOP_EXPRESSION, LOOP_COMPARISON, FOR,
  SELECT, WHEN, WHEN_COMPARISON, OTHER, SUBROUTINE_START, SUBROUTINE_END,
  CASE, MONITOR, ON_ERROR_OP, CONNECTOR, END, ENDIF, ENDDO, ENDFOR, ENDSL, ENDCS, ENDMON,
  C_IF, C_ELSEIF, C_ELSE, C_LOOP, C_FOR, C_SELECT, C_WHEN, C_OTHER,
  C_SUBROUTINE, C_CASE, C_MONITOR, C_HANDLER, C_CONNECTOR, C_END, C_GENERIC_END,
  PARM, PLIST, KLIST, KFLD, C_CALL, C_PARM, C_PLIST, C_KLIST, C_KFLD, PARAMETER_GAP, KEY_LIST_GAP,
  C_INITIALIZE, C_OCCURRENCE, C_DEFINE,
  CLEAR, RESET, OCCUR, DEFINE, NO_KEY, ALL_OCCURRENCES, DEFINE_LIKE, DEFINE_DATA_AREA,
  I_RECORD, I_LINK, O_RECORD, O_LINK,
  INAME, ISEQ, ICOUNT, IOPTION, IO_LINK, IREC_INDICATOR, ISEL_POS, ISEL_NEG, ISEL_PART, ISEL_CHAR,
  IEXT_FIELD, IATTR, ISEPARATOR, IFORMAT, IFROM, ITO, IDEC, IFIELD,
  ICONTROL, IMATCH, IRELATION, IPLUS, IMINUS, IZERO,
  ONAME, OTYPE, OACTION, OCOND_NEG, OCOND_VALUE, OEXCEPT, OSPACE_BEFORE, OSPACE_AFTER,
  OSKIP_BEFORE, OSKIP_AFTER, OFIELD, OEDIT, OBLANK, OEND, OFORMAT_LEN, OFORMAT, OTEXT,
  ARRAY_DATA_MARKER, COLLATION_MARKER, FILE_TRANSLATION_MARKER,
  C_SIMPLE_ROLE, C_NAMED_FACTORS, C_SPLIT_FIRST, C_DATA_AREA,
  CLOCK, REMAINDER, ARRAY_SUM, BITS, NUMERIC_TEST, EXCEPT, DUMP, COMPARE, LOOKUP, CONCAT, CHECK_TEXT,
  SCAN, TRANSLATE, SUBSTRING, ADD_DURATION, SUBTRACT_DURATION, EXTRACT_DURATION, READ_AREA, WRITE_AREA, LOCK_DATA_AREA,
  F1_LEFT, F1_SEPARATOR, F1_RIGHT, F2_LEFT, F2_SEPARATOR, F2_RIGHT, RESULT_LEFT, RESULT_SEPARATOR, F2_UNIT, RESULT_UNIT,
  CORRELATION, DATA_INTO, DATA_GEN, XML_INTO, XML_SAX, SORT, DISPLAY, DEALLOCATION, ALLOCATION,
  NEWLINE, FREE_LINE_BREAK, DIRECTIVE_SLASH,
  D_STRUCTURE, D_MEMBER, D_KEYWORDS, D_MEMBER_GAP, D_KEYWORD_GAP, D_PREDEFINED, D_MEMBER_LENGTH,
  D_STRUCTURE_SEQUENCE, D_MEMBER_SEQUENCE, D_KEYWORDS_SEQUENCE,
  D_PROTOTYPE, D_INTERFACE, D_PROTOTYPE_SEQUENCE, D_INTERFACE_SEQUENCE,
  P_BEGIN, P_END, P_KEYWORDS, P_NAME_LINE,
  P_BEGIN_SEQUENCE, P_END_SEQUENCE, P_KEYWORDS_SEQUENCE, P_NAME_SEQUENCE,
  P_KEYWORD_GAP, C_ON_EXIT, ON_EXIT, RETURN_OP,
  D_NAME_LINE, D_NAME_SEQUENCE, FREE_NAME_BREAK, FREE_ROW_SEQUENCE,
  D_OVERLOADED_PROTOTYPE, D_OVERLOADED_PROTOTYPE_SEQUENCE,
  STRUCTURE_DIRECTIVE_SEQUENCE,
  OPERAND_NAME, OPERAND_NUMBER, OPERAND_STRING, OPERAND_SPECIAL,
  OPERAND_IN, OPERAND_INDICATOR, OPERAND_LIBRARY, OPERAND_FILL,
  OPERAND_DOT, OPERAND_SLASH, OPERAND_OPEN, OPERAND_CLOSE, OPERAND_ALL, OPERAND_RAW, OPERAND_INTEGER,
  ROUND_ASSIGNMENT, FREE_SQL_BEGIN, FIXED_SQL_BEGIN, SQL_END,
  FIXED_SQL_CONTINUATION, FIXED_SQL_COMMENT, FIXED_SQL_SUFFIX, SQL_LINE_COMMENT, SQL_BLOCK_COMMENT,
  WHEN_IS, WHEN_IN, C_FOR_EACH, FOR_EACH,
  D_ENUM_CONSTANT_KIND,
  C_MESSAGE_OPERATION, ASSERTION_OP, SEND_MESSAGE_OP,
  ON_EXCP_OP, FREE_MONITOR_PREFIX,
  FILE_NO_RECORD, FILE_ERROR, FILE_EQUAL, FILE_EOF, FILE_BOF,
  BOUND_CALL,
  ENTRY_LIST_START, OMIT_PARAMETER_START,
  COMMIT_OP, ROLLBACK_OP, POST_OP, NEXT_OP, FORCE_OP, SHUTDOWN_OP,
  TEMPORAL_TEST_OP, BIT_TEST_OP, ZONE_TEST_OP, ZONE_MOVE_OP,
  UNRECOGNIZED,
  // Internal classifications; the parser still receives KEYED or FILE_IO.
  KEYED_EQUAL, KEYED_NEXT, KEYED_PREVIOUS,
  FILE_NOT_FOUND, FILE_NEXT, FILE_PREVIOUS,
};

#define OPERAND_WIDTH 14
enum SqlMode { SQL_NONE, SQL_FREE, SQL_FIXED };
enum FileStatus { STATUS_NONE, STATUS_ERROR, STATUS_NOT_FOUND, STATUS_EQUAL, STATUS_EOF, STATUS_BOF };
enum ParameterMode { PARAMETERS_NONE, PARAMETERS_PROGRAM, PARAMETERS_ENTRY, PARAMETERS_ALLOW_OMIT };
typedef struct { uint8_t kind, gap, size; } OperandPart;
typedef struct { enum Token token; unsigned start; unsigned end; } Slot;
typedef struct {
  bool fully_free;
  bool extended;
  bool line_bound;
  bool member_has_start;
  bool definition_member;
  bool definition_name_pending;
  enum SqlMode sql_mode;
  enum FileStatus file_status;
  enum ParameterMode parameters;
  bool parameter_has_copy;
  uint8_t operand_next, operand_count;
  OperandPart operand[OPERAND_WIDTH];
} Scanner;

// Zero-based, half-open columns. IBM's RPG reference numbers from one.
static const Slot slots[] = {
  {CONTROL,6,8},{CONDITION,8,11},{FACTOR1,11,25},{FACTOR2,35,49},
  {RESULT,49,63},{LENGTH,63,68},{DECIMALS,68,70},{HIGH,70,72},
  {LOW,72,74},{EQUAL,74,76},{TRADITIONAL_COMMENT,76,UINT32_MAX},{TRAILING,80,UINT32_MAX},
  {FNAME,6,16},{FTYPE,16,17},{FDESIGNATION,17,18},{FEOF,18,19},
  {FADDITION,19,20},{FSEQUENCE,20,21},{FFORMAT,21,22},{FRECLEN,22,27},
  {FLIMITS,27,28},{FKEYLEN,28,33},{FADDRESS,33,34},{FORGANIZATION,34,35},
  {FDEVICE,35,42},
  {DNAME,6,21},{DEXT,21,22},{DSTRUCT,22,23},{DKIND,23,25},
  {DFROM,25,32},{D_MEMBER_LENGTH,32,39},{DTO,32,39},{DTYPE,39,40},{DDEC,40,42},
  {PNAME,6,21},{PBOUNDARY,23,24},
  {INAME,6,16},{ISEQ,16,18},{ICOUNT,18,19},{IOPTION,19,20},{IO_LINK,15,18},{IREC_INDICATOR,20,22},
  {ISEL_POS,22,27},{ISEL_NEG,27,28},{ISEL_PART,28,29},{ISEL_CHAR,29,30},
  {ISEL_POS,30,35},{ISEL_NEG,35,36},{ISEL_PART,36,37},{ISEL_CHAR,37,38},
  {ISEL_POS,38,43},{ISEL_NEG,43,44},{ISEL_PART,44,45},{ISEL_CHAR,45,46},
  {IEXT_FIELD,20,30},{IATTR,30,34},{ISEPARATOR,34,35},{IFORMAT,35,36},{IFROM,36,41},
  {ITO,41,46},{IDEC,46,48},{IFIELD,48,62},{ICONTROL,62,64},{IMATCH,64,66},
  {IRELATION,66,68},{IPLUS,68,70},{IMINUS,70,72},{IZERO,72,74},
  {ONAME,6,16},{OTYPE,16,17},{OACTION,17,20},
  {OCOND_NEG,20,21},{OCOND_VALUE,21,23},{OCOND_NEG,23,24},{OCOND_VALUE,24,26},
  {OCOND_NEG,26,27},{OCOND_VALUE,27,29},{OEXCEPT,29,39},
  {OSPACE_BEFORE,39,42},{OSPACE_AFTER,42,45},{OSKIP_BEFORE,45,48},{OSKIP_AFTER,48,51},
  {OFIELD,29,43},{OEDIT,43,44},{OBLANK,44,45},{OFORMAT_LEN,46,51},{OEND,46,51},
  {OFORMAT,51,52},{OTEXT,52,80},
};

static bool eol(int32_t c) { return !c || c == '\n' || c == '\r'; }
static bool space(int32_t c) { return c == ' ' || c == '\t'; }
static bool digit(int32_t c) { return c >= '0' && c <= '9'; }
static int32_t upper(int32_t c) { return (c >= 'a' && c <= 'z') ? c - 'a' + 'A' : c; }
static bool letter(int32_t c) { c = upper(c); return c >= 'A' && c <= 'Z'; }
static bool output_type(int32_t c) {
  c = upper(c);
  return c == 'H' || c == 'D' || c == 'T' || c == 'E';
}

static bool emit(TSLexer *lexer, enum Token token) {
  lexer->result_symbol = token;
  return true;
}

static bool in_catalog(const char *word, const char *catalog) {
  size_t n = strlen(word);
  for (const char *p = catalog; *p;) {
    const char *end = strchr(p, ' ');
    size_t size = end ? (size_t)(end - p) : strlen(p);
    if (size == n && memcmp(p, word, n) == 0) return true;
    if (!end) break;
    p = end + 1;
  }
  return false;
}

static enum Token operation(const char *word) {
  static const struct { const char *name; enum Token token; } blocks[] = {
    {"IF",IF},{"ELSEIF",ELSEIF},{"ELSE",ELSE},{"DO",DO},{"DOW",LOOP_EXPRESSION},
    {"DOU",LOOP_EXPRESSION},{"FOR",FOR},{"FOR-EACH",FOR_EACH},{"SELECT",SELECT},{"WHEN",WHEN},{"OTHER",OTHER},
    {"WHEN-IS",WHEN_IS},{"WHEN-IN",WHEN_IN},
    {"ASSERT-F",ASSERTION_OP},{"ASSERT-T",ASSERTION_OP},{"SND-MSG",SEND_MESSAGE_OP},
    {"BEGSR",SUBROUTINE_START},{"ENDSR",SUBROUTINE_END},{"MONITOR",MONITOR},
    {"ON-ERROR",ON_ERROR_OP},{"ON-EXCP",ON_EXCP_OP},{"ON-EXIT",ON_EXIT},{"RETURN",RETURN_OP},
    {"END",END},{"ENDIF",ENDIF},{"ENDDO",ENDDO},
    {"ENDFOR",ENDFOR},{"ENDSL",ENDSL},{"ENDCS",ENDCS},{"ENDMON",ENDMON},
    {"CLEAR",CLEAR},{"RESET",RESET},{"OCCUR",OCCUR},{"DEFINE",DEFINE},
    {"TIME",CLOCK},{"MVR",REMAINDER},{"XFOOT",ARRAY_SUM},{"TESTN",NUMERIC_TEST},
    {"EXCEPT",EXCEPT},{"DUMP",DUMP},{"COMP",COMPARE},{"LOOKUP",LOOKUP},
    {"CAT",CONCAT},{"CHECK",CHECK_TEXT},{"CHECKR",CHECK_TEXT},{"SCAN",SCAN},
    {"XLATE",TRANSLATE},{"SUBST",SUBSTRING},{"ADDDUR",ADD_DURATION},
    {"SUBDUR",SUBTRACT_DURATION},{"EXTRCT",EXTRACT_DURATION},{"IN",READ_AREA},{"OUT",WRITE_AREA},
    {"EVAL-CORR",CORRELATION},{"DATA-INTO",DATA_INTO},{"DATA-GEN",DATA_GEN},
    {"XML-INTO",XML_INTO},{"XML-SAX",XML_SAX},{"SORTA",SORT},{"DSPLY",DISPLAY},
    {"DEALLOC",DEALLOCATION},{"ALLOC",ALLOCATION},{"REALLOC",ALLOCATION},
    {"COMMIT",COMMIT_OP},{"ROLBK",ROLLBACK_OP},{"POST",POST_OP},{"NEXT",NEXT_OP},
    {"FORCE",FORCE_OP},{"SHTDN",SHUTDOWN_OP},{"TEST",TEMPORAL_TEST_OP},
    {"TESTB",BIT_TEST_OP},{"TESTZ",ZONE_TEST_OP},
  };
  for (size_t i = 0; i < sizeof(blocks) / sizeof(blocks[0]); ++i) {
    if (strcmp(word, blocks[i].name) == 0) return blocks[i].token;
  }
  if (in_catalog(word, "IFEQ IFNE IFGT IFGE IFLT IFLE")) return IF_COMPARISON;
  if (in_catalog(word, "WHENEQ WHENNE WHENGT WHENGE WHENLT WHENLE")) return WHEN_COMPARISON;
  if (in_catalog(word, "DOWEQ DOWNE DOWGT DOWGE DOWLT DOWLE DOUEQ DOUNE DOUGT DOUGE DOULT DOULE"))
    return LOOP_COMPARISON;
  if (in_catalog(word, "ANDEQ ANDNE ANDGT ANDGE ANDLT ANDLE OREQ ORNE ORGT ORGE ORLT ORLE"))
    return CONNECTOR;
  if (in_catalog(word, "CAS CASEQ CASNE CASGT CASGE CASLT CASLE")) return CASE;
  if (strcmp(word, "EVAL") == 0) return ASSIGNMENT;
  if (strcmp(word, "EVALR") == 0) return ROUND_ASSIGNMENT;
  if (strcmp(word, "CALLP") == 0) return PROCEDURE_CALL;
  if (in_catalog(word, "MOVE MOVEL MOVEA")) return MOVE;
  if (in_catalog(word, "BITON BITOFF")) return BITS;
  if (in_catalog(word, "ADD DIV MULT SQRT SUB Z-ADD Z-SUB")) return NUMERIC;
  if (in_catalog(word, "SETON SETOFF")) return INDICATOR_SETTING;
  if (in_catalog(word, "UPDATE EXFMT")) return RECORD_OUTPUT;
  if (in_catalog(word, "CHAIN SETGT")) return KEYED;
  if (strcmp(word, "SETLL") == 0) return KEYED_EQUAL;
  if (strcmp(word, "READE") == 0) return KEYED_NEXT;
  if (strcmp(word, "READPE") == 0) return KEYED_PREVIOUS;
  if (in_catalog(word, "ACQ OPEN CLOSE REL UNLOCK FEOD")) return FILE_IO;
  if (strcmp(word, "DELETE") == 0) return FILE_NOT_FOUND;
  if (in_catalog(word, "READ READC WRITE")) return FILE_NEXT;
  if (strcmp(word, "READP") == 0) return FILE_PREVIOUS;
  if (strcmp(word, "CALL") == 0) return CALL;
  if (strcmp(word, "CALLB") == 0) return BOUND_CALL;
  if (strcmp(word, "PARM") == 0) return PARM;
  if (strcmp(word, "PLIST") == 0) return PLIST;
  if (strcmp(word, "KLIST") == 0) return KLIST;
  if (strcmp(word, "KFLD") == 0) return KFLD;
  if (in_catalog(word, "EXSR GOTO TAG LEAVE LEAVESR ITER")) return BRANCH;
  if (in_catalog(word, "CAB CABEQ CABGE CABGT CABLE CABLT CABNE")) return COMPARISON;
  if (strcmp(word, "THROW") == 0) return EXTENDED;
  if (in_catalog(word, "MHHZO MHLZO MLHZO MLLZO")) return ZONE_MOVE_OP;
  if (strcmp(word, "TESTDE") == 0) return TRADITIONAL;
  return UNRECOGNIZED;
}

static enum Token read_opcode_marking_prefix(TSLexer *lexer, unsigned prefix_width) {
  char word[11];
  unsigned n = 0;
  if (!letter(lexer->lookahead)) return UNRECOGNIZED;
  while (n < sizeof(word) - 1 && (letter(lexer->lookahead) ||
         digit(lexer->lookahead) || lexer->lookahead == '-')) {
    word[n++] = (char)upper(lexer->lookahead);
    lexer->advance(lexer, false);
    if (n == prefix_width) lexer->mark_end(lexer);
  }
  if (letter(lexer->lookahead) || digit(lexer->lookahead) || lexer->lookahead == '-') return UNRECOGNIZED;
  word[n] = '\0';
  return operation(word);
}

static enum Token read_opcode(TSLexer *lexer) {
  return read_opcode_marking_prefix(lexer, 0);
}

static bool scan_free_monitor_prefix(TSLexer *lexer) {
  enum Token opcode = read_opcode_marking_prefix(lexer, 3);
  return (opcode == ON_ERROR_OP || opcode == ON_EXCP_OP) && emit(lexer, FREE_MONITOR_PREFIX);
}

static enum Token c_row_marker(enum Token token) {
  switch (token) {
    case IF: case IF_COMPARISON: return C_IF;
    case ELSEIF: return C_ELSEIF;
    case ELSE: return C_ELSE;
    case DO: case LOOP_EXPRESSION: case LOOP_COMPARISON: return C_LOOP;
    case FOR: return C_FOR;
    case FOR_EACH: return C_FOR_EACH;
    case ASSERTION_OP: case SEND_MESSAGE_OP: return C_MESSAGE_OPERATION;
    case SELECT: return C_SELECT;
    case WHEN: case WHEN_COMPARISON: case WHEN_IS: case WHEN_IN: return C_WHEN;
    case OTHER: return C_OTHER;
    case SUBROUTINE_START: return C_SUBROUTINE;
    case CASE: return C_CASE;
    case MONITOR: return C_MONITOR;
    case ON_ERROR_OP: case ON_EXCP_OP: return C_HANDLER;
    case ON_EXIT: return C_ON_EXIT;
    case CONNECTOR: return C_CONNECTOR;
    case END: return C_GENERIC_END;
    case ENDIF: case ENDDO: case ENDFOR: case ENDSL: case ENDCS: case ENDMON:
    case SUBROUTINE_END: return C_END;
    case CALL: case BOUND_CALL: return C_CALL;
    case PARM: return C_PARM;
    case PLIST: return C_PLIST;
    case KLIST: return C_KLIST;
    case KFLD: return C_KFLD;
    case CLEAR: case RESET: return C_INITIALIZE;
    case OCCUR: return C_OCCURRENCE;
    case DEFINE: return C_DEFINE;
    case CLOCK: case REMAINDER: case ARRAY_SUM: case BITS: case NUMERIC_TEST: case EXCEPT:
    case EXTRACT_DURATION: case DEALLOCATION: case ALLOCATION: return C_SIMPLE_ROLE;
    case DUMP: case COMPARE: case LOOKUP: case CONCAT: case CHECK_TEXT: case SUBSTRING:
    case ADD_DURATION: case SUBTRACT_DURATION: case DISPLAY: return C_NAMED_FACTORS;
    case COMMIT_OP: case ROLLBACK_OP: case POST_OP: case NEXT_OP: case FORCE_OP:
    case SHUTDOWN_OP: case TEMPORAL_TEST_OP: case BIT_TEST_OP: case ZONE_TEST_OP:
    case ZONE_MOVE_OP: return C_NAMED_FACTORS;
    case SCAN: case TRANSLATE: return C_SPLIT_FIRST;
    case READ_AREA: case WRITE_AREA: return C_DATA_AREA;
    default: return C;
  }
}

static bool c_opcode(Scanner *scanner, TSLexer *lexer, const bool *valid) {
  enum Token token = read_opcode(lexer);
  enum FileStatus status = STATUS_NONE;
  switch (token) {
    case KEYED: status = STATUS_NOT_FOUND; break;
    case KEYED_EQUAL: token = KEYED; status = STATUS_EQUAL; break;
    case KEYED_NEXT: token = KEYED; status = STATUS_EOF; break;
    case KEYED_PREVIOUS: token = KEYED; status = STATUS_BOF; break;
    case FILE_NOT_FOUND: token = FILE_IO; status = STATUS_NOT_FOUND; break;
    case FILE_NEXT: token = FILE_IO; status = STATUS_EOF; break;
    case FILE_PREVIOUS: token = FILE_IO; status = STATUS_BOF; break;
    case FILE_IO: case RECORD_OUTPUT: status = STATUS_ERROR; break;
    default: break;
  }
  if (token == UNRECOGNIZED || !valid[token]) return false;
  if (token == CALL) scanner->parameters = PARAMETERS_PROGRAM;
  if (token == BOUND_CALL || (token == PLIST && scanner->parameters != PARAMETERS_ENTRY))
    scanner->parameters = PARAMETERS_ALLOW_OMIT;
  scanner->file_status = status;
  scanner->extended = token == EXTENDED || token == ASSIGNMENT || token == ROUND_ASSIGNMENT || token == PROCEDURE_CALL ||
    token == IF || token == ELSEIF || token == LOOP_EXPRESSION || token == FOR || token == FOR_EACH ||
    token == ASSERTION_OP || token == SEND_MESSAGE_OP ||
    token == SELECT || token == WHEN || token == WHEN_IS || token == WHEN_IN ||
    token == ON_ERROR_OP || token == ON_EXCP_OP || token == ON_EXIT || token == RETURN_OP || token == CORRELATION ||
    token == DATA_INTO || token == DATA_GEN || token == XML_INTO || token == XML_SAX || token == SORT;
  lexer->mark_end(lexer);
  return emit(lexer, token);
}

static enum Token file_indicator(enum FileStatus status, enum Token position) {
  if (status == STATUS_NONE || position < HIGH || position > EQUAL) return position;
  if (position == LOW) return FILE_ERROR;
  if (position == HIGH) {
    return status == STATUS_NOT_FOUND || status == STATUS_EQUAL ? FILE_NO_RECORD : UNRECOGNIZED;
  }
  switch (status) {
    case STATUS_EQUAL: return FILE_EQUAL;
    case STATUS_EOF: return FILE_EOF;
    case STATUS_BOF: return FILE_BOF;
    default: return UNRECOGNIZED;
  }
}

static bool calculation_modifier(TSLexer *lexer, const bool *valid, unsigned col, unsigned end) {
  ++col;
  lexer->advance(lexer, false);
  char word[9];
  unsigned n = 0;
  while (col < end && letter(lexer->lookahead) && n < sizeof(word) - 1) {
    word[n++] = (char)upper(lexer->lookahead);
    lexer->advance(lexer, false);
    ++col;
  }
  if (col < end && !space(lexer->lookahead) && !eol(lexer->lookahead)) return false;
  word[n] = '\0';
  enum Token token;
  if (strcmp(word, "NOKEY") == 0 && end == 25) token = NO_KEY;
  else if (strcmp(word, "ALL") == 0 && end == 49) token = ALL_OCCURRENCES;
  else if (strcmp(word, "LIKE") == 0 && end == 25) token = DEFINE_LIKE;
  else if (strcmp(word, "DTAARA") == 0 && end == 25) token = DEFINE_DATA_AREA;
  else if (strcmp(word, "LOCK") == 0 && end == 25) token = LOCK_DATA_AREA;
  else if ((end == 49 || end == 63) && in_catalog(word,
           "Y YEARS M MONTHS D DAYS H HOURS MN MINUTES S SECONDS MS MSECONDS"))
    token = end == 49 ? F2_UNIT : RESULT_UNIT;
  else return false;
  return valid[token] && emit(lexer, token);
}

static bool operand_name_start(int32_t c) {
  return letter(c) || (c && c < 128 && strchr("_#$@", c)) ||
    (c >= 0xc0 && c <= 0xff && c != 0xd7 && c != 0xf7);
}

static bool operand_word(const int32_t *s, unsigned n, const char *word) {
  if (strlen(word) != n) return false;
  for (unsigned i = 0; i < n; ++i)
    if (upper(s[i]) != word[i]) return false;
  return true;
}

static unsigned operand_quote(const int32_t *s, unsigned n) {
  if (n && s[0] == '\'') return 1;
  if (n > 1 && s[1] == '\'' && upper(s[0]) < 128 &&
      s[0] && strchr("XDTZUG", upper(s[0]))) return 2;
  return 0;
}

static unsigned operand_number(const int32_t *s, unsigned n) {
  bool leading_sign = s[0] == '+' || s[0] == '-';
  unsigned i = leading_sign, digits = 0;
  while (i < n && digit(s[i])) ++i, ++digits;
  if (i + 1 < n && (s[i] == '.' || s[i] == ',') && digit(s[i + 1])) {
    ++i;
    while (i < n && digit(s[i])) ++i, ++digits;
  }
  if (!digits) return 0;
  if (i < n && upper(s[i]) == 'E') {
    unsigned exponent = i + 1;
    if (exponent < n && (s[exponent] == '+' || s[exponent] == '-')) ++exponent;
    unsigned first = exponent;
    while (exponent < n && digit(s[exponent])) ++exponent;
    if (exponent == first) return 0;
    return exponent;
  }
  if (!leading_sign && i < n && (s[i] == '+' || s[i] == '-')) ++i;
  return i;
}

static enum Token operand_atom(const int32_t *s, unsigned n, unsigned *size) {
  unsigned i = operand_quote(s, n);
  if (i) {
    for (; i < n; ++i) {
      if (s[i] != '\'') continue;
      if (i + 1 < n && s[i + 1] == '\'') ++i;
      else { *size = i + 1; return OPERAND_STRING; }
    }
    return UNRECOGNIZED;
  }
  i = operand_number(s, n);
  if (i) {
    *size = i;
    for (unsigned j = 0; j < i; ++j)
      if (!digit(s[j])) return OPERAND_NUMBER;
    return OPERAND_INTEGER;
  }
  if (operand_name_start(s[0])) {
    for (i = 1; i < n && (operand_name_start(s[i]) || digit(s[i])); ++i) {}
    *size = i;
    return OPERAND_NAME;
  }
  *size = 1;
  switch (s[0]) {
    case '.': return OPERAND_DOT;
    case '/': return OPERAND_SLASH;
    case '(': return OPERAND_OPEN;
    case ')': return OPERAND_CLOSE;
    case '*':
      if (n > 4 && operand_word(s, 4, "*ALL") && operand_quote(s + 4, n - 4)) {
        *size = 4;
        return OPERAND_FILL;
      }
      for (i = 1; i < n && (operand_name_start(s[i]) || digit(s[i])); ++i) {}
      *size = i;
      if (i == 1) return OPERAND_ALL;
      if (operand_word(s, i, "*IN")) return OPERAND_IN;
      if (i == 5 && operand_word(s, 3, "*IN")) return OPERAND_INDICATOR;
      if (operand_word(s, i, "*LIBL") || operand_word(s, i, "*CURLIB")) return OPERAND_LIBRARY;
      return OPERAND_SPECIAL;
    default: return UNRECOGNIZED;
  }
}

static enum Token operand_kind(OperandPart part) { return (enum Token)(OPERAND_NAME + part.kind); }

static bool operand_index(const OperandPart *parts, unsigned n) {
  if (n < 3 || operand_kind(parts[0]) != OPERAND_OPEN || operand_kind(parts[2]) != OPERAND_CLOSE) return false;
  enum Token index = operand_kind(parts[1]);
  return index == OPERAND_NAME || index == OPERAND_INTEGER || index == OPERAND_ALL;
}

// Only commit to the structured lexer path when the entire slot fits its token shapes.
static bool valid_operand_parts(const OperandPart *parts, unsigned n) {
  enum Token first = operand_kind(parts[0]);
  if (n == 1) return first <= OPERAND_LIBRARY || first == OPERAND_INTEGER;
  if (first == OPERAND_FILL) return n == 2 && operand_kind(parts[1]) == OPERAND_STRING;
  if (first == OPERAND_IN) return n == 4 && operand_index(parts + 1, 3);
  if ((first == OPERAND_NAME || first == OPERAND_LIBRARY) && operand_kind(parts[1]) == OPERAND_SLASH)
    return n == 3 && operand_kind(parts[2]) == OPERAND_NAME;
  for (unsigned i = 0; i < n;) {
    if (operand_kind(parts[i++]) != OPERAND_NAME) return false;
    if (operand_index(parts + i, n - i)) i += 3;
    if (i == n) return true;
    if (operand_kind(parts[i++]) != OPERAND_DOT) return false;
  }
  return false;
}

static unsigned plan_operand(const int32_t *s, unsigned n, OperandPart *parts) {
  unsigned count = 0, i = 0;
  while (i < n) {
    unsigned gap = 0, size = 0;
    while (i < n && space(s[i])) ++i, ++gap;
    if (i == n) break;
    enum Token kind = operand_atom(s + i, n - i, &size);
    if (kind == UNRECOGNIZED) break;
    parts[count++] = (OperandPart){kind - OPERAND_NAME, gap, size};
    i += size;
  }
  if (i == n && count && valid_operand_parts(parts, count)) return count;
  parts[0] = (OperandPart){OPERAND_RAW - OPERAND_NAME, 0, n};
  return 1;
}

// Scan only one physical slot. Top-level colons still delimit the existing subfactors.
static bool fixed_operand(Scanner *scanner, TSLexer *lexer, const bool *valid,
                          enum Token token, unsigned col, unsigned end, bool split) {
  if (end <= col || end - col > OPERAND_WIDTH) return false;
  int32_t text[OPERAND_WIDTH];
  unsigned size = 0, trimmed = 0;
  bool quoted = false;
  unsigned depth = 0;
  lexer->mark_end(lexer);
  while (col < end && !eol(lexer->lookahead)) {
    int32_t c = lexer->lookahead;
    if (split) {
      if (c == '\'') quoted = !quoted;
      else if (!quoted) {
        if (c == '(' || c == '[') ++depth;
        else if (c == ')' || c == ']') {
          if (!depth) return false;
          --depth;
        } else if (c == ':' && !depth) break;
      }
    }
    text[size++] = c;
    lexer->advance(lexer, false);
    ++col;
    if (!space(c)) trimmed = size;
  }
  if (!trimmed || quoted || depth) return false;
  // These markers change the enclosing list or argument shape, not just its value.
  if (token == FACTOR1 && valid[ENTRY_LIST_START] && operand_word(text, trimmed, "*ENTRY"))
    token = ENTRY_LIST_START;
  if (token == RESULT) {
    if (valid[OMIT_PARAMETER_START] && scanner->parameters == PARAMETERS_ALLOW_OMIT &&
        !scanner->parameter_has_copy &&
        operand_word(text, trimmed, "*OMIT"))
      token = OMIT_PARAMETER_START;
    if (scanner->parameters == PARAMETERS_ENTRY) {
      unsigned width = 0;
      if (operand_atom(text, trimmed, &width) != OPERAND_NAME || width != trimmed) return false;
    }
  }
  if (!valid[token]) return false;
  if (token == ENTRY_LIST_START) scanner->parameters = PARAMETERS_ENTRY;
  if ((token == FACTOR1 || token == FACTOR2) && scanner->parameters != PARAMETERS_NONE)
    scanner->parameter_has_copy = true;
  scanner->operand_next = 0;
  scanner->operand_count = plan_operand(text, trimmed, scanner->operand);
  return emit(lexer, token);
}

static bool scan_operand_part(Scanner *scanner, TSLexer *lexer, const bool *valid) {
  OperandPart part = scanner->operand[scanner->operand_next];
  enum Token kind = operand_kind(part);
  if (!valid[kind]) return false;
  for (unsigned i = 0; i < part.gap + part.size; ++i) {
    if (eol(lexer->lookahead)) return false;
    lexer->advance(lexer, i < part.gap);
  }
  if (++scanner->operand_next == scanner->operand_count) scanner->operand_next = scanner->operand_count = 0;
  lexer->mark_end(lexer);
  return emit(lexer, kind);
}

static bool split_separator(TSLexer *lexer, enum Token token) {
  if (lexer->lookahead != ':') return false;
  lexer->advance(lexer, false);
  return emit(lexer, token);
}

typedef struct {
  bool found;
  bool quoted;
  unsigned depth;
} OverloadProbe;

static void probe_overload(OverloadProbe *probe, const char *text, size_t size) {
  static const char word[] = "OVERLOAD";
  for (size_t i = 0; i < size && !probe->found;) {
    char c = text[i++];
    if (c == '\'') probe->quoted = !probe->quoted;
    else if (!probe->quoted) {
      if (c == '/' && i < size && text[i] == '/') break;
      if (c == '(') ++probe->depth;
      else if (c == ')' && probe->depth) --probe->depth;
      else if (!probe->depth && (letter(c) || strchr("_#$@", c))) {
        size_t start = i - 1;
        while (i < size && (letter(text[i]) || digit(text[i]) || strchr("_#$@", text[i]))) ++i;
        probe->found = i - start == sizeof(word) - 1 && memcmp(text + start, word, sizeof(word) - 1) == 0;
      }
    }
  }
}

static enum Token declaration_layout(TSLexer *lexer, enum Token form, bool *has_start, bool *has_name,
                                     OverloadProbe *probe) {
  unsigned first = 80, dots = 0;
  bool gap = false, interrupted = false;
  int32_t kind[2] = {' ', ' '};
  char keywords[80 - 43];
  size_t keyword_count = 0;
  for (unsigned col = 6; col < 80 && !eol(lexer->lookahead); ++col) {
    int32_t c = lexer->lookahead;
    lexer->advance(lexer, false);
    if (probe && col >= 43) keywords[keyword_count++] = c <= 127 ? (char)upper(c) : '_';
    if (space(c)) {
      gap |= first != 80;
      continue;
    }
    if (first == 80) first = col;
    if (col >= 23 && col < 25) kind[col - 23] = upper(c);
    if (has_start && col >= 25 && col < 32) *has_start = true;
    interrupted |= gap;
    dots = c == '.' ? dots + 1 : 0;
  }
  if (has_name) *has_name = first < 21;
  if (first < 21 && !interrupted && dots == 3)
    return form == D ? D_NAME_LINE : P_NAME_LINE;
  if (form == P) {
    if (kind[0] == 'B') return P_BEGIN;
    if (kind[0] == 'E') return P_END;
    return first >= 43 && first < 80 ? P_KEYWORDS : P;
  }
  // Preserve the distinction between an empty D row and one carrying a trailing comment.
  if (kind[0] == 'D' && kind[1] == 'S') return D_STRUCTURE;
  if (kind[0] == 'P' && kind[1] == 'R') {
    if (probe) probe_overload(probe, keywords, keyword_count);
    return D_PROTOTYPE;
  }
  if (kind[0] == 'P' && kind[1] == 'I') return D_INTERFACE;
  if (kind[0] != ' ' || kind[1] != ' ') return D;
  if (first < 43) return D_MEMBER;
  if (first < 80) {
    if (probe) probe_overload(probe, keywords, keyword_count);
    return D_KEYWORDS;
  }
  while (space(lexer->lookahead)) lexer->advance(lexer, false);
  return eol(lexer->lookahead) ? D : D_KEYWORDS;
}

// Classify the PR before assigning subsequent D rows as parameters or keywords.
static bool prototype_has_overload(TSLexer *lexer, OverloadProbe *probe) {
  while (!probe->found && !lexer->eof(lexer)) {
    while (!eol(lexer->lookahead)) lexer->advance(lexer, false);
    if (lexer->lookahead == '\r') lexer->advance(lexer, false);
    if (lexer->lookahead != '\n') break;
    lexer->advance(lexer, false);
    bool blank = true;
    for (unsigned col = 0; col < 5 && !eol(lexer->lookahead); ++col) {
      blank &= space(lexer->lookahead);
      lexer->advance(lexer, false);
    }
    if (blank && eol(lexer->lookahead)) continue;
    int32_t form = upper(lexer->lookahead);
    if (form != 'D' && form != '*' && form != ' ') break;
    lexer->advance(lexer, false);
    if (form == '*' || lexer->lookahead == '*') continue;
    if (form == ' ') {
      while (space(lexer->lookahead)) lexer->advance(lexer, false);
      if (eol(lexer->lookahead)) continue;
      break;
    }
    if (declaration_layout(lexer, D, NULL, NULL, probe) != D_KEYWORDS) return false;
  }
  return probe->found;
}

static bool predefined_subfield(TSLexer *lexer, unsigned col) {
  char word[15] = {'*'};
  size_t n = 1;
  lexer->advance(lexer, false);
  for (++col; col < 39 && letter(lexer->lookahead); ++col) {
    word[n++] = (char)upper(lexer->lookahead);
    lexer->advance(lexer, false);
  }
  word[n] = '\0';
  if ((!eol(lexer->lookahead) && !space(lexer->lookahead) && col < 39) ||
      !in_catalog(word, "*PROC *PROGRAM *STATUS *ROUTINE *PARMS *FILE *OPCODE *RECORD *SIZE *INP *OUT *MODE"))
    return false;
  lexer->mark_end(lexer);
  return emit(lexer, D_PREDEFINED);
}

// Look beyond a trivia token without moving its end. A directive is not trivia.
static enum Token next_list_element(TSLexer *lexer, const bool *valid, bool at_line_start) {
  bool continued_name = false;
  while (!lexer->eof(lexer)) {
    if (!at_line_start) {
      if (lexer->lookahead == '\r') lexer->advance(lexer, false);
      if (lexer->lookahead != '\n') break;
      lexer->advance(lexer, false);
    }
    at_line_start = false;
    unsigned col = 0;
    bool blank = true;
    for (; col < 5 && !eol(lexer->lookahead); ++col) {
      blank &= space(lexer->lookahead);
      lexer->advance(lexer, false);
    }
    if (blank && eol(lexer->lookahead)) continue;
    int32_t form = upper(lexer->lookahead);
    if (form != 'C' && form != ' ' && form != '*' &&
        !((valid[D_MEMBER_GAP] || valid[D_KEYWORD_GAP] || valid[P_KEYWORD_GAP]) &&
          form && strchr("HFDIOP", form))) break;
    lexer->advance(lexer, false);
    if (form == '*' || lexer->lookahead == '*') {
      while (!eol(lexer->lookahead)) lexer->advance(lexer, false);
      continue;
    }
    if (form == ' ') {
      while (space(lexer->lookahead)) lexer->advance(lexer, false);
      if (eol(lexer->lookahead)) continue;
      break;
    }
    if (form == 'D') {
      if (lexer->lookahead == '/') return D;
      enum Token layout = declaration_layout(lexer, D, NULL, NULL, NULL);
      if (layout == D_NAME_LINE) {
        continued_name = true;
        while (!eol(lexer->lookahead)) lexer->advance(lexer, false);
        continue;
      }
      return continued_name && layout == D_KEYWORDS ? D_MEMBER : layout;
    }
    if (form == 'P') return lexer->lookahead == '/' ? P : declaration_layout(lexer, P, NULL, NULL, NULL);
    if (form != 'C') break;
    for (col = 6; col < 25 && !eol(lexer->lookahead); ++col) lexer->advance(lexer, false);
    return col == 25 ? read_opcode(lexer) : UNRECOGNIZED;
  }
  return UNRECOGNIZED;
}

static bool wants_list_gap(const bool *valid) {
  return valid[PARAMETER_GAP] || valid[KEY_LIST_GAP] || valid[D_MEMBER_GAP] ||
    valid[D_KEYWORD_GAP] || valid[P_KEYWORD_GAP];
}

static bool scan_list_gap(TSLexer *lexer, const bool *valid, bool at_line_start) {
  enum Token next = next_list_element(lexer, valid, at_line_start);
  if (next == PARM && valid[PARAMETER_GAP]) return emit(lexer, PARAMETER_GAP);
  if (next == KFLD && valid[KEY_LIST_GAP]) return emit(lexer, KEY_LIST_GAP);
  if (next == D_MEMBER && valid[D_MEMBER_GAP]) return emit(lexer, D_MEMBER_GAP);
  if (next == D_KEYWORDS && valid[D_KEYWORD_GAP]) return emit(lexer, D_KEYWORD_GAP);
  if (next == P_KEYWORDS && valid[P_KEYWORD_GAP]) return emit(lexer, P_KEYWORD_GAP);
  return false;
}

static bool comment_or_gap(TSLexer *lexer, const bool *valid) {
  while (!eol(lexer->lookahead)) lexer->advance(lexer, false);
  lexer->mark_end(lexer);
  if (wants_list_gap(valid) && scan_list_gap(lexer, valid, false)) return true;
  return valid[FIXED_COMMENT] && emit(lexer, FIXED_COMMENT);
}

// A record name or an AND/OR continuation occupies columns 7-18.
// Field specifications leave that region blank.
static enum Token layout_row(TSLexer *lexer, enum Token form) {
  bool named = false;
  unsigned col = 6;
  for (; col < 15 && !eol(lexer->lookahead); ++col) {
    named |= !space(lexer->lookahead);
    lexer->advance(lexer, false);
  }
  if (named) return form == I ? I_RECORD : O_RECORD;
  if (col < 15 || eol(lexer->lookahead)) return form;
  if (space(lexer->lookahead)) {
    lexer->advance(lexer, false);
    return form == O && output_type(lexer->lookahead) ? O_RECORD : form;
  }
  int32_t first = upper(lexer->lookahead);
  lexer->advance(lexer, false);
  int32_t second = upper(lexer->lookahead);
  if (eol(second)) return form == I ? I_RECORD : O_RECORD;
  lexer->advance(lexer, false);
  int32_t third = upper(lexer->lookahead);
  if ((first == 'A' && second == 'N' && third == 'D') ||
      (first == 'O' && second == 'R' && (space(third) || eol(third))))
    return form == I ? I_LINK : O_LINK;
  return form == I ? I_RECORD : O_RECORD;
}

static bool wants_data_marker(const bool *valid) {
  return valid[DATA_MARKER] || valid[ARRAY_DATA_MARKER] || valid[COLLATION_MARKER] ||
    valid[FILE_TRANSLATION_MARKER] || valid[FULLY_FREE];
}

static bool compile_data_line(Scanner *scanner, TSLexer *lexer, const bool *valid) {
  if (eol(lexer->lookahead)) return false;
  if (lexer->lookahead == '*') {
    lexer->advance(lexer, false);
    if (lexer->lookahead == '*') {
      lexer->advance(lexer, false);
      char word[9];
      unsigned n = 0;
      while (n < sizeof(word) - 1 && letter(lexer->lookahead)) {
        word[n++] = (char)upper(lexer->lookahead);
        lexer->advance(lexer, false);
      }
      word[n] = '\0';
      enum Token marker = UNRECOGNIZED;
      if (!n) marker = DATA_MARKER;
      else if (strcmp(word, "FREE") == 0) marker = FULLY_FREE;
      else if (strcmp(word, "CTDATA") == 0) marker = ARRAY_DATA_MARKER;
      else if (strcmp(word, "ALTSEQ") == 0) marker = COLLATION_MARKER;
      else if (strcmp(word, "FTRANS") == 0) marker = FILE_TRANSLATION_MARKER;
      if (marker != UNRECOGNIZED && valid[marker] && (space(lexer->lookahead) || eol(lexer->lookahead))) {
        if (marker == FULLY_FREE) {
          scanner->fully_free = true;
          scanner->extended = false;
        }
        return emit(lexer, marker);
      }
    }
  }
  if (!valid[DATA_RECORD]) return false;
  while (!eol(lexer->lookahead)) lexer->advance(lexer, false);
  return emit(lexer, DATA_RECORD);
}

static bool scan_directive_slash(Scanner *scanner, TSLexer *lexer) {
  lexer->advance(lexer, false);
  if (lexer->lookahead == '/') return false;
  lexer->mark_end(lexer);
  scanner->line_bound = true;
  return emit(lexer, DIRECTIVE_SLASH);
}

static bool sql_keyword(TSLexer *lexer, const char *keyword) {
  for (; *keyword; ++keyword) {
    if (upper(lexer->lookahead) != *keyword) return false;
    lexer->advance(lexer, false);
  }
  return true;
}

static bool scan_sql_begin(Scanner *scanner, TSLexer *lexer, enum SqlMode mode) {
  if (mode == SQL_FIXED) lexer->advance(lexer, false);
  if (!sql_keyword(lexer, "EXEC") || !space(lexer->lookahead)) return false;
  do { lexer->advance(lexer, false); } while (mode == SQL_FREE && space(lexer->lookahead));
  if (!sql_keyword(lexer, "SQL") || (!space(lexer->lookahead) && !eol(lexer->lookahead))) return false;
  lexer->mark_end(lexer);
  scanner->sql_mode = mode;
  scanner->line_bound = mode == SQL_FIXED;
  scanner->extended = false;
  return emit(lexer, mode == SQL_FIXED ? FIXED_SQL_BEGIN : FREE_SQL_BEGIN);
}

static bool starts_line(Scanner *scanner, TSLexer *lexer, const bool *valid, unsigned col) {
  if (col == 0 && (valid[DATA_RECORD] || (wants_data_marker(valid) && lexer->lookahead == '*')))
    return compile_data_line(scanner, lexer, valid);
  if (scanner->fully_free) {
    while (space(lexer->lookahead)) lexer->advance(lexer, true);
    if (valid[FREE_SQL_BEGIN] && upper(lexer->lookahead) == 'E')
      return scan_sql_begin(scanner, lexer, SQL_FREE);
    if (valid[FREE_MONITOR_PREFIX] && upper(lexer->lookahead) == 'O')
      return scan_free_monitor_prefix(lexer);
    return valid[DIRECTIVE_SLASH] && lexer->lookahead == '/' && scan_directive_slash(scanner, lexer);
  }
  bool annotated = false;
  for (; col < 5 && !eol(lexer->lookahead); ++col) {
    bool nonblank = !space(lexer->lookahead);
    annotated |= nonblank;
    lexer->advance(lexer, !annotated);
    if (nonblank) lexer->mark_end(lexer);
  }
  if (col != 5) return false;
  enum Token form;
  switch (upper(lexer->lookahead)) {
    case 'H': form = H; break; case 'F': form = F; break; case 'D': form = D; break;
    case 'I': form = I; break; case 'C': form = C; break; case 'O': form = O; break;
    case 'P': form = P; break;
    case '*':
      return comment_or_gap(lexer, valid);
    case '/':
      if (annotated && valid[SEQUENCE_AREA]) {
        lexer->mark_end(lexer);
        return emit(lexer, SEQUENCE_AREA);
      }
      return false;
    case ' ': form = FIXED_COMMENT; break;
    default: return false;
  }
  bool structure_sequence = annotated && valid[STRUCTURE_DIRECTIVE_SEQUENCE];
  lexer->advance(lexer, form == FIXED_COMMENT && !structure_sequence);
  if (lexer->lookahead == '*' && (valid[FIXED_COMMENT] || wants_list_gap(valid)))
    return comment_or_gap(lexer, valid);
  if (annotated && form != C) {
    if (form == D && lexer->lookahead != '/' &&
        (valid[D_STRUCTURE_SEQUENCE] || valid[D_MEMBER_SEQUENCE] || valid[D_KEYWORDS_SEQUENCE] || valid[D_NAME_SEQUENCE] ||
         valid[D_PROTOTYPE_SEQUENCE] || valid[D_INTERFACE_SEQUENCE] || valid[D_OVERLOADED_PROTOTYPE_SEQUENCE])) {
      bool has_name = false;
      OverloadProbe probe = {0};
      enum Token layout = declaration_layout(lexer, D, NULL, &has_name, &probe);
      if (layout == D_NAME_LINE && valid[D_NAME_SEQUENCE]) return emit(lexer, D_NAME_SEQUENCE);
      if (layout == D_STRUCTURE && valid[D_STRUCTURE_SEQUENCE]) return emit(lexer, D_STRUCTURE_SEQUENCE);
      if (layout == D_MEMBER && valid[D_MEMBER_SEQUENCE]) return emit(lexer, D_MEMBER_SEQUENCE);
      if (layout == D_KEYWORDS && scanner->definition_name_pending && valid[D_MEMBER_SEQUENCE])
        return emit(lexer, D_MEMBER_SEQUENCE);
      if (layout == D_KEYWORDS && !scanner->definition_name_pending && valid[D_KEYWORDS_SEQUENCE])
        return emit(lexer, D_KEYWORDS_SEQUENCE);
      if (layout == D_PROTOTYPE) {
        if (!has_name && !scanner->definition_name_pending) return false;
        enum Token sequence = prototype_has_overload(lexer, &probe)
          ? D_OVERLOADED_PROTOTYPE_SEQUENCE : D_PROTOTYPE_SEQUENCE;
        return valid[sequence] && emit(lexer, sequence);
      }
      if (layout == D_INTERFACE && valid[D_INTERFACE_SEQUENCE]) return emit(lexer, D_INTERFACE_SEQUENCE);
    }
    if (form == P && lexer->lookahead != '/' &&
        (valid[P_BEGIN_SEQUENCE] || valid[P_END_SEQUENCE] || valid[P_NAME_SEQUENCE] || valid[P_KEYWORDS_SEQUENCE])) {
      enum Token layout = declaration_layout(lexer, P, NULL, NULL, NULL);
      if (layout == P_BEGIN && valid[P_BEGIN_SEQUENCE]) return emit(lexer, P_BEGIN_SEQUENCE);
      if (layout == P_END && valid[P_END_SEQUENCE]) return emit(lexer, P_END_SEQUENCE);
      if (layout == P_NAME_LINE && valid[P_NAME_SEQUENCE]) return emit(lexer, P_NAME_SEQUENCE);
      if (layout == P_KEYWORDS && valid[P_KEYWORDS_SEQUENCE]) return emit(lexer, P_KEYWORDS_SEQUENCE);
      if (layout != P) return false;
    }
    if (form == FIXED_COMMENT) {
      bool blank_indicator = space(lexer->lookahead);
      if (structure_sequence) {
        while (space(lexer->lookahead)) lexer->advance(lexer, false);
        if (lexer->lookahead == '/') {
          lexer->advance(lexer, false);
          if (lexer->lookahead != '/') return emit(lexer, STRUCTURE_DIRECTIVE_SEQUENCE);
        }
      }
      return blank_indicator && valid[FREE_ROW_SEQUENCE] && emit(lexer, FREE_ROW_SEQUENCE);
    }
    if (form == FIXED_COMMENT || !valid[SEQUENCE_AREA]) return false;
    return emit(lexer, SEQUENCE_AREA);
  }
  lexer->mark_end(lexer);
  if (form == C && lexer->lookahead == '/' && valid[FIXED_SQL_BEGIN]) {
    if (scan_sql_begin(scanner, lexer, SQL_FIXED)) return true;
    return valid[DIRECTIVE_PREFIX] && emit(lexer, DIRECTIVE_PREFIX);
  }
  if (lexer->lookahead == '/' && valid[DIRECTIVE_PREFIX]) return emit(lexer, DIRECTIVE_PREFIX);
  if (form == FIXED_COMMENT) {
    for (col = 6; col < 80 && space(lexer->lookahead); ++col) lexer->advance(lexer, true);
    if (col >= 7 && valid[FREE_SQL_BEGIN] && upper(lexer->lookahead) == 'E')
      return scan_sql_begin(scanner, lexer, SQL_FREE);
    if (col >= 7 && col < 80 && valid[FREE_MONITOR_PREFIX] && upper(lexer->lookahead) == 'O')
      return scan_free_monitor_prefix(lexer);
    if (valid[DIRECTIVE_SLASH] && lexer->lookahead == '/') return scan_directive_slash(scanner, lexer);
    if (!valid[ANNOTATION_LINE] || col < 80 || eol(lexer->lookahead)) return false;
    while (!eol(lexer->lookahead)) lexer->advance(lexer, false);
    lexer->mark_end(lexer);
    return emit(lexer, ANNOTATION_LINE);
  }
  if (form == C) {
    bool blank = true;
    for (col = 6; col < 25 && !eol(lexer->lookahead); ++col) {
      blank &= space(lexer->lookahead);
      lexer->advance(lexer, false);
    }
    if (col == 25) {
      if (blank && space(lexer->lookahead) && valid[C_CONTINUATION]) {
        for (; col < 35 && space(lexer->lookahead); ++col) lexer->advance(lexer, false);
        if (col == 35 && !eol(lexer->lookahead)) {
          lexer->mark_end(lexer);
          scanner->extended = false;
          scanner->line_bound = true;
          return emit(lexer, C_CONTINUATION);
        }
      } else {
        form = c_row_marker(read_opcode(lexer));
      }
    }
  }
  if (form == I || form == O) form = layout_row(lexer, form);
  if (form == P) form = declaration_layout(lexer, P, NULL, NULL, NULL);
  if (form == D && (valid[D_STRUCTURE] || valid[D_MEMBER] || valid[D_KEYWORDS] || valid[D_NAME_LINE] ||
                    valid[D_PROTOTYPE] || valid[D_INTERFACE] || valid[D_OVERLOADED_PROTOTYPE])) {
    bool has_start = false;
    bool has_name = false;
    OverloadProbe probe = {0};
    enum Token layout = declaration_layout(lexer, D, &has_start, &has_name, &probe);
    if (layout == D_PROTOTYPE) {
      if (!has_name && !scanner->definition_name_pending) return false;
      form = prototype_has_overload(lexer, &probe) ? D_OVERLOADED_PROTOTYPE : D_PROTOTYPE;
    }
    if (layout == D_KEYWORDS && scanner->definition_name_pending) layout = D_MEMBER;
    if (layout != D_PROTOTYPE && valid[layout]) {
      form = layout;
      scanner->member_has_start = has_start;
    }
  }
  if (!valid[form]) return false;
  scanner->extended = false;
  scanner->line_bound = true;
  scanner->file_status = STATUS_NONE;
  // Keep the owner's mode across blank records, comments, and subsequent PARM rows.
  if (form != C_PARM) scanner->parameters = PARAMETERS_NONE;
  scanner->parameter_has_copy = false;
  scanner->definition_member = form == D_MEMBER;
  scanner->definition_name_pending = form == D_NAME_LINE;
  return emit(lexer, form);
}

static bool consume_newline(TSLexer *lexer) {
  if (lexer->lookahead == '\r') lexer->advance(lexer, false);
  if (lexer->lookahead != '\n') return false;
  lexer->advance(lexer, false);
  return true;
}

static bool fixed_continuation_after_newline(TSLexer *lexer) {
  for (;;) {
    unsigned col = 0;
    while (col < 5 && !eol(lexer->lookahead)) {
      lexer->advance(lexer, false);
      ++col;
    }
    if (col == 0 && eol(lexer->lookahead)) {
      if (!consume_newline(lexer)) return false;
      continue;
    }
    int32_t form = upper(lexer->lookahead);
    if (form != 'C' && form != ' ') return false;
    lexer->advance(lexer, false);
    if (lexer->lookahead == '*') {
      while (!eol(lexer->lookahead)) lexer->advance(lexer, false);
      if (!consume_newline(lexer)) return false;
      continue;
    }
    if (form != 'C') return false;
    for (col = 6; col < 35 && space(lexer->lookahead); ++col)
      lexer->advance(lexer, false);
    if (eol(lexer->lookahead)) {
      if (!consume_newline(lexer)) return false;
      continue;
    }
    if (col < 35) return false;
    lexer->mark_end(lexer);
    return emit(lexer, EXTENDED_LINE_BREAK);
  }
}

static bool free_line_prefix(TSLexer *lexer, bool allow_fixed_comment, bool preserve_directive_prefix) {
  // Columns 1-5 are annotations; the form and comment columns must be blank.
  bool annotated = false;
  for (unsigned col = 0; col < 7 && !eol(lexer->lookahead); ++col) {
    int32_t c = lexer->lookahead;
    if (col < 5 && !space(c)) annotated = true;
    if (col >= 5 && !space(c)) {
      if (annotated && preserve_directive_prefix && c == '/') return true;
      if (!allow_fixed_comment) return false;
      if (c == '*') return true;
      if (col == 5 && c && strchr("HFDICOP", upper(c))) {
        lexer->advance(lexer, false);
        return lexer->lookahead == '*';
      }
      return false;
    }
    lexer->advance(lexer, false);
  }
  if (annotated && preserve_directive_prefix) {
    while (space(lexer->lookahead)) lexer->advance(lexer, false);
    if (lexer->lookahead == '/') return true;
  }
  lexer->mark_end(lexer);
  return true;
}

static bool scan_line_break(Scanner *scanner, TSLexer *lexer, const bool *valid) {
  if (!consume_newline(lexer)) return false;
  lexer->mark_end(lexer);
  if (valid[FREE_NAME_BREAK] && !scanner->line_bound)
    return (scanner->fully_free || free_line_prefix(lexer, true, false)) && emit(lexer, FREE_NAME_BREAK);
  if (scanner->extended && valid[EXTENDED_LINE_BREAK]) {
    if (fixed_continuation_after_newline(lexer)) return true;
  } else if (wants_list_gap(valid)) {
    if (scan_list_gap(lexer, valid, true)) return true;
  } else if (!valid[NEWLINE] && valid[FREE_LINE_BREAK] && !scanner->line_bound) {
    return (scanner->fully_free || free_line_prefix(lexer, false, valid[STRUCTURE_DIRECTIVE_SEQUENCE]))
      && emit(lexer, FREE_LINE_BREAK);
  }
  if (!valid[NEWLINE]) return false;
  scanner->extended = false;
  scanner->line_bound = false;
  scanner->file_status = STATUS_NONE;
  return emit(lexer, NEWLINE);
}

static bool scan_fixed_sql_break(Scanner *scanner, TSLexer *lexer, const bool *valid) {
  do {
    if (!consume_newline(lexer)) return false;
    bool blank = true;
    for (unsigned col = 0; col < 5 && !eol(lexer->lookahead); ++col) {
      blank &= space(lexer->lookahead);
      lexer->advance(lexer, false);
    }
    if (eol(lexer->lookahead)) {
      if (!blank || lexer->eof(lexer)) return false;
      continue;
    }
    if (blank && space(lexer->lookahead)) {
      while (space(lexer->lookahead)) lexer->advance(lexer, false);
      if (eol(lexer->lookahead) && !lexer->eof(lexer)) continue;
      return false;
    }
    if (upper(lexer->lookahead) == 'C') lexer->advance(lexer, false);
    else if (lexer->lookahead != '*') return false;
    if (lexer->lookahead == '*' && valid[FIXED_SQL_COMMENT]) {
      while (!eol(lexer->lookahead)) lexer->advance(lexer, false);
      lexer->mark_end(lexer);
      return emit(lexer, FIXED_SQL_COMMENT);
    }
    if (lexer->lookahead == '+' && valid[FIXED_SQL_CONTINUATION]) {
      lexer->advance(lexer, false);
      if (!space(lexer->lookahead)) return false;
      lexer->advance(lexer, false);
      lexer->mark_end(lexer);
      return emit(lexer, FIXED_SQL_CONTINUATION);
    }
    if (lexer->lookahead != '/' || !valid[SQL_END]) return false;
    lexer->advance(lexer, false);
    if (!sql_keyword(lexer, "END-EXEC") || (!space(lexer->lookahead) && !eol(lexer->lookahead))) return false;
    lexer->mark_end(lexer);
    while (space(lexer->lookahead) && lexer->get_column(lexer) < 80) lexer->advance(lexer, false);
    if (!eol(lexer->lookahead) && lexer->get_column(lexer) < 80) return false;
    scanner->sql_mode = SQL_NONE;
    return emit(lexer, SQL_END);
  } while (true);
}

static bool scan_free_sql_end(Scanner *scanner, TSLexer *lexer) {
  if (lexer->lookahead != ';') return false;
  lexer->advance(lexer, false);
  lexer->mark_end(lexer);
  scanner->sql_mode = SQL_NONE;
  return emit(lexer, SQL_END);
}

static bool scan_sql(Scanner *scanner, TSLexer *lexer, const bool *valid) {
  while (space(lexer->lookahead)) lexer->advance(lexer, true);
  if (eol(lexer->lookahead)) {
    if (lexer->eof(lexer)) return false;
    return scanner->sql_mode == SQL_FIXED ? scan_fixed_sql_break(scanner, lexer, valid) :
      scan_line_break(scanner, lexer, valid);
  }
  if (scanner->sql_mode == SQL_FIXED && valid[FIXED_SQL_SUFFIX] && lexer->get_column(lexer) >= 80) {
    while (!eol(lexer->lookahead)) lexer->advance(lexer, false);
    lexer->mark_end(lexer);
    return emit(lexer, FIXED_SQL_SUFFIX);
  }
  if (scanner->sql_mode == SQL_FREE && lexer->lookahead == ';' && valid[SQL_END]) {
    return scan_free_sql_end(scanner, lexer);
  }
  if (lexer->lookahead == '-' && valid[SQL_LINE_COMMENT]) {
    lexer->advance(lexer, false);
    if (lexer->lookahead != '-') return false;
    while (!eol(lexer->lookahead)) lexer->advance(lexer, false);
    lexer->mark_end(lexer);
    return emit(lexer, SQL_LINE_COMMENT);
  }
  if (lexer->lookahead != '/' || !valid[SQL_BLOCK_COMMENT]) return false;
  lexer->advance(lexer, false);
  if (lexer->lookahead != '*') return false;
  lexer->advance(lexer, false);
  unsigned depth = 1;
  while (!lexer->eof(lexer)) {
    if (scanner->sql_mode == SQL_FIXED && eol(lexer->lookahead)) return false;
    int32_t ch = lexer->lookahead;
    lexer->advance(lexer, false);
    if (ch == '/' && lexer->lookahead == '*') {
      ++depth;
      lexer->advance(lexer, false);
    } else if (ch == '*' && lexer->lookahead == '/') {
      lexer->advance(lexer, false);
      if (--depth == 0) {
        lexer->mark_end(lexer);
        return emit(lexer, SQL_BLOCK_COMMENT);
      }
    }
  }
  return false;
}

void *tree_sitter_rpg_external_scanner_create(void) { return calloc(1, sizeof(Scanner)); }
void tree_sitter_rpg_external_scanner_destroy(void *payload) { free(payload); }
unsigned tree_sitter_rpg_external_scanner_serialize(void *payload, char *buffer) {
  Scanner *scanner = payload;
  buffer[0] = (char)(scanner->fully_free | (scanner->extended << 1) | (scanner->line_bound << 2) |
                    (scanner->member_has_start << 3) | (scanner->definition_member << 4) |
                    (scanner->definition_name_pending << 5) | (scanner->sql_mode << 6));
  buffer[1] = (char)(scanner->file_status | (scanner->parameters << 3) | (scanner->parameter_has_copy << 5));
  unsigned pending = scanner->operand_count - scanner->operand_next;
  unsigned bytes = pending * sizeof(OperandPart);
  memcpy(buffer + 2, scanner->operand + scanner->operand_next, bytes);
  return 2 + bytes;
}
void tree_sitter_rpg_external_scanner_deserialize(void *payload, const char *buffer, unsigned length) {
  Scanner *scanner = payload;
  scanner->fully_free = length && (buffer[0] & 1);
  scanner->extended = length && (buffer[0] & 2);
  scanner->line_bound = length && (buffer[0] & 4);
  scanner->member_has_start = length && (buffer[0] & 8);
  scanner->definition_member = length && (buffer[0] & 16);
  scanner->definition_name_pending = length && (buffer[0] & 32);
  scanner->sql_mode = length ? (uint8_t)buffer[0] >> 6 : SQL_NONE;
  scanner->file_status = length > 1 ? (enum FileStatus)(buffer[1] & 7) : STATUS_NONE;
  scanner->parameters = length > 1 ? (enum ParameterMode)((buffer[1] >> 3) & 3) : PARAMETERS_NONE;
  scanner->parameter_has_copy = length > 1 && (buffer[1] & 32);
  scanner->operand_next = scanner->operand_count = 0;
  if (length > 2 && (length - 2) % sizeof(OperandPart) == 0 &&
      length - 2 <= sizeof(scanner->operand)) {
    scanner->operand_count = (length - 2) / sizeof(OperandPart);
    memcpy(scanner->operand, buffer + 2, length - 2);
  }
}

bool tree_sitter_rpg_external_scanner_scan(void *payload, TSLexer *lexer, const bool *valid) {
  Scanner *scanner = payload;
  // In recovery, recognize only actual SQL terminators; do not carry free SQL into the next RPG statement.
  if (valid[DATA_RECORD] && valid[TRADITIONAL]) {
    if (scanner->sql_mode != SQL_FREE || !valid[SQL_END]) return false;
    while (space(lexer->lookahead)) lexer->advance(lexer, true);
    return scan_free_sql_end(scanner, lexer);
  }
  if (scanner->operand_count) return scan_operand_part(scanner, lexer, valid);
  if (scanner->sql_mode != SQL_NONE) return scan_sql(scanner, lexer, valid);
  if (lexer->eof(lexer)) return valid[END_OF_INPUT] && emit(lexer, END_OF_INPUT);
  if (eol(lexer->lookahead)) return scan_line_break(scanner, lexer, valid);
  if (valid[DIRECTIVE_SLASH] && lexer->lookahead == '/') return scan_directive_slash(scanner, lexer);
  unsigned col = lexer->get_column(lexer);
  bool wants_c_row = false;
  for (unsigned token = C_IF; token <= C_GENERIC_END; ++token) wants_c_row |= valid[token];
  for (unsigned token = C_CALL; token <= C_KFLD; ++token) wants_c_row |= valid[token];
  wants_c_row |= valid[C_INITIALIZE] || valid[C_OCCURRENCE] || valid[C_DEFINE];
  wants_c_row |= valid[C_SIMPLE_ROLE] || valid[C_NAMED_FACTORS] || valid[C_SPLIT_FIRST] || valid[C_DATA_AREA] ||
    valid[C_ON_EXIT] || valid[C_FOR_EACH] || valid[C_MESSAGE_OPERATION];
  if (col <= 5 && (valid[H] || valid[F] || valid[D] || valid[D_STRUCTURE] || valid[D_MEMBER] ||
                   valid[D_KEYWORDS] || valid[D_PROTOTYPE] || valid[D_OVERLOADED_PROTOTYPE] ||
                   valid[D_INTERFACE] || valid[D_NAME_LINE] ||
                   valid[I] || valid[I_RECORD] || valid[I_LINK] ||
                   valid[C] || wants_c_row || valid[O] || valid[O_RECORD] || valid[O_LINK] ||
                   valid[P] || valid[P_BEGIN] || valid[P_END] || valid[P_KEYWORDS] || valid[P_NAME_LINE] || valid[FIXED_COMMENT] ||
                   valid[DIRECTIVE_PREFIX] || wants_data_marker(valid) || valid[DATA_RECORD] ||
                   valid[SEQUENCE_AREA] || valid[STRUCTURE_DIRECTIVE_SEQUENCE] || valid[FREE_ROW_SEQUENCE] ||
                   wants_list_gap(valid)))
    return starts_line(scanner, lexer, valid, col);
  for (; space(lexer->lookahead); ++col) lexer->advance(lexer, true);
  if (lexer->eof(lexer)) return valid[END_OF_INPUT] && emit(lexer, END_OF_INPUT);
  if (eol(lexer->lookahead)) return scan_line_break(scanner, lexer, valid);
  if (valid[DIRECTIVE_SLASH] && lexer->lookahead == '/') return scan_directive_slash(scanner, lexer);
  if ((scanner->fully_free || col >= 7) && valid[FREE_SQL_BEGIN] && upper(lexer->lookahead) == 'E')
    return scan_sql_begin(scanner, lexer, SQL_FREE);
  if (valid[FREE_MONITOR_PREFIX] && !scanner->line_bound &&
      (scanner->fully_free || col >= 7) && upper(lexer->lookahead) == 'O')
    return scan_free_monitor_prefix(lexer);
  if (col == 25 && scanner->definition_member && valid[D_PREDEFINED] && lexer->lookahead == '*')
    return predefined_subfield(lexer, col);
  if (valid[D_ENUM_CONSTANT_KIND] && col >= 23 && col < 25) {
    if (upper(lexer->lookahead) != 'C') return false;
    lexer->advance(lexer, false);
    lexer->mark_end(lexer);
    for (++col; col < 43 && space(lexer->lookahead); ++col) lexer->advance(lexer, false);
    return (col == 43 || eol(lexer->lookahead)) && emit(lexer, D_ENUM_CONSTANT_KIND);
  }
  if (col == 25) {
    bool wants_opcode = valid[PARM] || valid[PLIST] || valid[KLIST] || valid[KFLD] ||
      valid[WHEN_IS] || valid[WHEN_IN] || valid[FOR_EACH] || valid[ASSERTION_OP] || valid[SEND_MESSAGE_OP] || valid[ON_EXCP_OP] ||
      valid[ON_EXIT] || valid[RETURN_OP] || valid[BOUND_CALL] ||
      valid[CLEAR] || valid[RESET] || valid[OCCUR] || valid[DEFINE] || valid[ROUND_ASSIGNMENT];
    for (unsigned token = CLOCK; token <= WRITE_AREA; ++token) wants_opcode |= valid[token];
    for (unsigned token = CORRELATION; token <= ALLOCATION; ++token) wants_opcode |= valid[token];
    for (unsigned token = COMMIT_OP; token <= ZONE_MOVE_OP; ++token) wants_opcode |= valid[token];
    for (unsigned token = KEYED; token <= TRADITIONAL; ++token) wants_opcode |= valid[token];
    for (unsigned token = ASSIGNMENT; token <= ENDMON; ++token) {
      if (token != ANNOTATION_LINE && token != TRADITIONAL_COMMENT) wants_opcode |= valid[token];
    }
    if (wants_opcode) return c_opcode(scanner, lexer, valid);
  }
  if (col >= 11 && col < 25 && valid[ENTRY_LIST_START])
    return fixed_operand(scanner, lexer, valid, FACTOR1, col, 25, false);
  if (col >= 49 && col < 63 && valid[OMIT_PARAMETER_START])
    return fixed_operand(scanner, lexer, valid, RESULT, col, 63, false);
  if (lexer->lookahead == '*') {
    if (col >= 11 && col < 25 && (valid[NO_KEY] || valid[DEFINE_LIKE] || valid[DEFINE_DATA_AREA] ||
                                  valid[LOCK_DATA_AREA]))
      return calculation_modifier(lexer, valid, col, 25);
    if (col >= 35 && col < 49 && (valid[ALL_OCCURRENCES] || valid[F2_UNIT]))
      return calculation_modifier(lexer, valid, col, 49);
    if (col >= 49 && col < 63 && valid[RESULT_UNIT])
      return calculation_modifier(lexer, valid, col, 63);
  }
  if (col >= 11 && col < 25) {
    if (valid[F1_SEPARATOR] && lexer->lookahead == ':') return split_separator(lexer, F1_SEPARATOR);
    if (valid[F1_LEFT]) return fixed_operand(scanner, lexer, valid, F1_LEFT, col, 25, true);
    if (valid[F1_RIGHT]) return fixed_operand(scanner, lexer, valid, F1_RIGHT, col, 25, true);
  }
  if (col >= 35 && col < 49) {
    if (valid[F2_SEPARATOR] && lexer->lookahead == ':') return split_separator(lexer, F2_SEPARATOR);
    if (valid[F2_LEFT]) return fixed_operand(scanner, lexer, valid, F2_LEFT, col, 49, true);
    if (valid[F2_RIGHT]) return fixed_operand(scanner, lexer, valid, F2_RIGHT, col, 49, true);
  }
  if (col >= 49 && col < 63) {
    if (valid[RESULT_SEPARATOR] && lexer->lookahead == ':') return split_separator(lexer, RESULT_SEPARATOR);
    if (valid[RESULT_LEFT]) return fixed_operand(scanner, lexer, valid, RESULT_LEFT, col, 63, true);
  }
  for (size_t i = 0; i < sizeof(slots) / sizeof(slots[0]); ++i) {
    Slot slot = slots[i];
    slot.token = file_indicator(scanner->file_status, slot.token);
    if (slot.token == UNRECOGNIZED || !valid[slot.token] || col < slot.start || col >= slot.end) continue;
    if (slot.token == FACTOR1 || slot.token == FACTOR2 || slot.token == RESULT)
      return fixed_operand(scanner, lexer, valid, slot.token, col, slot.end, false);
    if (slot.token == D_MEMBER_LENGTH && (!scanner->definition_member || scanner->member_has_start)) continue;
    if (slot.token == OFORMAT_LEN && upper(lexer->lookahead) != 'K') continue;
    if (slot.token == OEND && !digit(lexer->lookahead) && lexer->lookahead != '+' && lexer->lookahead != '-') continue;
    if (slot.token == OTYPE && !output_type(lexer->lookahead)) continue;
    while (col < slot.end && !eol(lexer->lookahead)) {
      bool blank = space(lexer->lookahead);
      lexer->advance(lexer, false);
      if (!blank) lexer->mark_end(lexer);
      ++col;
    }
    return emit(lexer, slot.token);
  }
  return false;
}
