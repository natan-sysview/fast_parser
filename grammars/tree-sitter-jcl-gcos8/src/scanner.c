#include <tree_sitter/parser.h>
#include <stdlib.h>
#include <string.h>

enum TokenType {
    PLAIN_RECORD, DATA_RECORD, COPY_RECORD, END_OF_INPUT, FIRMWARE_PREFIX, BMC_FILES_PREFIX,
    ALTER_IDENTIFICATION, UTILITY_READ_PREFIX, UTILITY_WRITE_PREFIX, MEDIA_EOF_CARD, ACTIVITY_SELECT_PREFIX,
    DATED_OBJECT_PREFIX, IDENTIFIED_DKEND_PREFIX, BRANCH_LABEL_PREFIX, DECK_MARKER_PREFIX,
    SPAWN_MARKER_PREFIX, LKED_GENERATE_PREFIX, LKED_INCLUDE_PREFIX, LKED_LIBRARY_PREFIX,
    LKED_REFERENCE_PREFIX, LKED_HEAPS_PREFIX, LKED_STACK_PREFIX, LKED_REPORT_PREFIX,
    UTL2_FDEF_PREFIX, UTL2_FOPT_PREFIX, UTL2_PROC_PREFIX, LKED_ASCII_RECORD,
    UTL2_COMMENT_PREFIX, FILE_EXTENDED_UNIT, FILE_RESERVED_DEVICE, TIMED_OBJECT_PREFIX, TIMED_OBJECT_655_PREFIX,
    OPERATOR_CHANNEL, UTILITY_FILE_PREFIX, LKED_DATA_PREFIX, LKED_GENERATE_SHORT_PREFIX, LKED_RENAME_PREFIX,
    LKED_VISIBLE_PREFIX, FILSYS_CPOS_PREFIX, FILSYS_RENAME_PREFIX, FILSYS_USERID_PREFIX, FILSYS_RESTORE_PREFIX,
    FILSYS_CREATE_PREFIX, FILSYS_LIST_PREFIX, FILSYS_CLIST_PREFIX, FILSYS_SAVEMAST_PREFIX, FILSYS_RESTOREMAST_PREFIX,
    FILSYS_FPURGE_PREFIX,
    FILSYS_MASTER_PREFIX, FILSYS_CATALOG_PREFIX, FILSYS_MODIFY_PREFIX, FILSYS_IGNORE_PREFIX, FILSYS_FC_PREFIX,
    FILSYS_CC_PREFIX, FILSYS_CF_PREFIX,
    SRCLIB_CLEAR, SRCLIB_TABLE, SRCLIB_LIST, SRCLIB_DELETE, SRCLIB_APPEND, SRCLIB_EXTRACT,
    SRCLIB_MODIFY, SRCLIB_ALTER, SRCLIB_END, SRCLIB_SOURCE_RECORD, SRCLIB_LINE_END, SRCLIB_EXTRACT_MEMBER,
    PSM_SORT, PSM_INPUT, PSM_OUTPUT, PSM_FIELD, PSM_SEQ, EXTEDIT_ADDRESS,
    UTILITY_DUMP_PREFIX, UTILITY_ILOAD_PREFIX, UTILITY_REWIND_PREFIX,
    UTILITY_PROC_PREFIX, UTILITY_PROC_SET, UTILITY_PROC_MOVE, UTILITY_PROC_PRINT,
    UTILITY_PROC_IF, UTILITY_PROC_READ, UTILITY_PROC_WRITE, UTILITY_PROC_LABEL, SETUP_COMMENT_PREFIX,
    IDS_CREATE_PREFIX, IDS_UTILITY_DATA_PREFIX, QUTU_INIT_PREFIX, QUTU_PRINT_PREFIX, QUTU_WRITE_PREFIX,
    USE_RID_PREFIX, QUTD_DUMP_PREFIX, QUTD_PRINT_PREFIX, QUTD_COMBINED_PREFIX, QUTD_EOR_PREFIX,
    QUTI_INITIAL_PREFIX, QUTI_HEADER_PREFIX, QUTI_DIRECT_INITIAL_PREFIX, QUTI_DIRECT_HEADER_PREFIX,
    QUTL_OPTION_PREFIX, QUTP_SELECT_PREFIX, QUTP_DIRECT_SELECT_PREFIX, QUTP_RANGE_PREFIX,
    QUTC_OPTION_PREFIX, QUTJ_SYSTEM_PREFIX, PERIPHERAL_RESERVED_DEVICE, PASCAL_ESCAPE_COMMA,
    B_TOOLCHAIN_CATALOG, PASCAL_TOOLCHAIN_CATALOG,
    C_TOOLCHAIN_COMPILE_AMPERSAND, C_TOOLCHAIN_LOAD_AMPERSAND, C_TOOLCHAIN_PROFILE_AMPERSAND,
    C_BATCH_COMMAND_LINE, FILE_LINK_COUNT, IDS2_DBACS_PREFIX, Q2UTIL_INITIAL_PREFIX, DOT_U_DATA_CODE,
    DATA_SELECT_PREFIX, STARTUP_SAVE_DUMP_COMMA, STARTUP_USER_DUMP_COMMA,
    STARTUP_NUMERIC_OPERAND_COMMA, STARTUP_EOF_PREFIX, STARTUP_MCT_PREFIX,
    STARTUP_MPC_PREFIX, STARTUP_MPC_CONTROLLER_COMMA, STARTUP_MPC_CHANNEL_COMMA, STARTUP_MPC_PORT_COMMA,
    STARTUP_URP_PREFIX, STARTUP_DEFECT_MONTH, STARTUP_DTFILE_RECORD, STARTUP_SYSOUT_PREFIX,
    STARTUP_PATCH_ADDRESS, STARTUP_PATCH_WORD, STARTUP_PATCH_PADDING, STARTUP_PATCH_COMMENT,
    STARTUP_PATCHABLE_OBJECT_RECORD, STARTUP_MPCB_OBJECT_PREFIX, STARTUP_CONSOLE_PREFIX, STARTUP_MCA_PREFIX,
    STARTUP_DISK_PREFIX, STARTUP_UNIT_OPTION_COMMA, STARTUP_TAPE_PREFIX, STARTUP_TAPE_LEADING_DENSITY,
    STARTUP_PRINTER_PREFIX, STARTUP_CARD_IO_PREFIX, STARTUP_NETWORK_PREFIX, STARTUP_LINK_ADAPTER_PREFIX,
    STARTUP_MPC_CONTINUATION_COMMENT, STARTUP_FILCREA_DEVICE, SDLD_RUN_PREFIX, SDLD_BP_DATA_PREFIX,
    SDLD_PATCH_ADDRESS, SDLD_FIXED_PADDING, SDLD_FIXED_COMMENT, SDLD_FIXED_DOMAIN, SDLD_DOMAIN_REMARK_PREFIX,
    STARTUP_DUMP_PREFIX, STARTUP_DUMP_RANGE_UNIT,
    STARTUP_MASK_ADDRESS, STARTUP_CONSOLE_MASK_ADDRESS, STARTUP_MASK_COMMENT, STARTUP_MASK_PADDING,
    USERID_PREAMBLE_PREFIX, BSORT_DECK_PATH, BSORT_COMMAND_START, BATCH_FC_PREFIX, BSORT_SELECT_PREFIX,
    NSC_RUN_PREFIX, COMMAND_CZ_DATA_PREFIX, NSC_VERB, NSC_CONTINUATION,
    LEDIT_VERB, BATCH_LIST_FC_PREFIX, B_COMPILE_SELECT_PREFIX, PASCAL_COMPILE_SELECT_PREFIX,
    TOOLCHAIN_EXECUTE_PREFIX, C_LOAD_SELECT_PREFIX, C_COMPILE_SELECT_PREFIX, SSC_DIRECT_VERB, SSC_VERB,
    FRED_VERB, FRED_REPORT_PREFIX, FRED_DATA_VERB, FRED_DATA_REPORT_PREFIX,
    MAIL_VERB, MAIL_INLINE_TO_VERB, MAIL_REDIRECTED_TO_VERB, MAIL_I_PRINT_VERB, MAIL_QUOTED_SUBJECT,
    TF_SELECT_PREFIX, TF_VERB, TF_DIVERSION_KEY,
    TP8_SELECT_PREFIX, TP8_IN_PREFIX,
    TP_LIB_IN_PREFIX, TP_LIB_INITIALIZE_VERB, TP_LIB_INSERT_VERB, TP_LIB_LIST_VERB,
    FILSYS_SEQUENTIAL_MODE, FILSYS_RANDOM_MODE,
    LODLIB_GET_VERB, LODLIB_UPDATE_VERB, LODLIB_TABLE_VERB,
    LODLIB_PATCH_VERB, LODLIB_PEND_VERB, LODLIB_FILNAM_VERB, LODLIB_HEAD_VERB,
    DOT_U_INPUT_PREFIX, DOT_U_FILE_VERB,
    SL_UPD_TABLE_VERB, LODL_VERB,
    SCED_A_COPY_PREFIX, SCED_D_COPY_PREFIX, SCED_EDIT_PREFIX, SCED_DEFINITION_PREFIX,
    TSYST_INDENT, TSYST_PATH_ROOT, TSYST_FIRST_COMPONENT, DCPY_OBJECT_MEMBER, DCPY_SELECT_PREFIX,
    GMAP_RESOURCE_PREFIX, FILEDIT_COPY_PREFIX, FILEDIT_LIST_PREFIX, FILEDIT_END_PREFIX,
    PRMFL_SEQ, PRMFL_RANDOM,
    ARUED_GATE_VERB, ARUED_PRIMARY_VERB, ARUED_SECONDARY_VERB, ARUED_TABLE_VERB,
    ARUED_PROGRAM_NAME, SL_UPD_PROGRAM_NAME, TSYST_PROGRAM_NAME,
    LODLIB_PREFIX, SLFLIB_BINDING_PREFIX, SLFLIB_UNBIND_CODE, LODLIB_DATA_PREFIX,
    SLFLIB_GATE_VERB, SLFLIB_GROUP_VERB, SLFLIB_PRIMARY_VERB, SLFLIB_SECONDARY_VERB,
    SLFLIB_CLEAR_VERB, SLFLIB_APPEND_VERB, SLFLIB_DELETE_VERB, SLFLIB_REPLACE_VERB,
    SLFLIB_GET_VERB, SLFLIB_GETFS_VERB, SLFLIB_SEARCH_VERB, SLFLIB_UPDATE_VERB,
    SLFLIB_TABLE_VERB, SLFLIB_STAMP_VERB,
    VENDOR_SPACE, VENDOR_IGNORED_SUFFIX, VENDOR_MARGIN_PADDING,
    VENDOR_PATH_NAME, VENDOR_CREDENTIAL, VENDOR_IDENTIFIER,
    VENDOR_DIVIDER, VENDOR_DOLLAR, VENDOR_AMP, VENDOR_GLOBAL_OPEN, VENDOR_GLOBAL_CLOSE, VENDOR_DOT,
    VENDOR_COMMA, VENDOR_FILE_CODE, SLFLIB_GROUP_ID, SLFLIB_MEMBER_NAME, SLFLIB_MEMBER_MASK,
    SLFLIB_TPLIB_FORMAT, SLFLIB_TP8LIB_FORMAT,
    SLFLIB_NAME_ORDER, SLFLIB_DATE_ORDER, SLFLIB_LOCATION_ORDER, SLFLIB_IGNORED_MEMBER_TAIL,
    VENDOR_SIX_DIGITS, ARUED_NEWEST, ARUED_DATE_ORDER,
    TP_LIB_PROGRAM_NAME, LODL_PROGRAM_NAME, LODL_DATA_PREFIX,
    RUED_SELECT_ROOT,
    TP8_INIT_TARGET, TP8_ENABLE_TARGET
};

// Resource cards can separate the SELECT token from its scoped DATA header.
enum Tp8Mode { TP8_NONE, TP8_INIT, TP8_ENABLE };
enum ImplicitTool { IMPLICIT_TOOL_NONE, IMPLICIT_TOOL_ARUED, IMPLICIT_TOOL_SL_UPD,
                    IMPLICIT_TOOL_SLFLIB, IMPLICIT_TOOL_LODLIB, IMPLICIT_TOOL_TSYST,
                    IMPLICIT_TOOL_TP_LIB, IMPLICIT_TOOL_LODL };
typedef struct { enum Tp8Mode tp8; enum ImplicitTool implicit_tool; } Scanner;

void *tree_sitter_jcl_gcos8_external_scanner_create(void) { return calloc(1, sizeof(Scanner)); }
void tree_sitter_jcl_gcos8_external_scanner_destroy(void *p) { free(p); }
unsigned tree_sitter_jcl_gcos8_external_scanner_serialize(void *p, char *b) {
    const Scanner *scanner = p;
    if (!scanner || (scanner->tp8 == TP8_NONE && scanner->implicit_tool == IMPLICIT_TOOL_NONE)) return 0;
    b[0] = (char)(scanner->tp8 | (scanner->implicit_tool << 2));
    return 1;
}
void tree_sitter_jcl_gcos8_external_scanner_deserialize(void *p, const char *b, unsigned n) {
    Scanner *scanner = p;
    if (scanner) {
        const unsigned state = n == 1 ? (unsigned char)b[0] : 0;
        scanner->tp8 = (enum Tp8Mode)(state & 3);
        scanner->implicit_tool = (enum ImplicitTool)(state >> 2);
    }
}

static bool horizontal(int32_t c) { return c == ' ' || c == '\t'; }
static int32_t upper_ascii(int32_t c) { return c >= 'a' && c <= 'z' ? c - 32 : c; }
static bool digit(int32_t c) { return c >= '0' && c <= '9'; }
static bool octal_digit(int32_t c) { return c >= '0' && c <= '7'; }
static bool alphanumeric(int32_t c) { return digit(c) || (upper_ascii(c) >= 'A' && upper_ascii(c) <= 'Z'); }
static bool letter(int32_t c) { return upper_ascii(c) >= 'A' && upper_ascii(c) <= 'Z'; }

static bool consume_literal(TSLexer *lexer, const char *literal) {
    for (; *literal; ++literal) {
        if (upper_ascii(lexer->lookahead) != *literal) return false;
        lexer->advance(lexer, false);
    }
    return true;
}

static bool consume_columns(TSLexer *lexer, unsigned count, bool (*accept)(int32_t)) {
    while (count--) {
        if (!accept(lexer->lookahead)) return false;
        lexer->advance(lexer, false);
    }
    return true;
}

static bool at_record_end(TSLexer *lexer) {
    return lexer->lookahead == '\r' || lexer->lookahead == '\n' || lexer->eof(lexer);
}

static bool startup_mask_address(TSLexer *lexer, const bool *valid) {
    bool console = true;
    for (unsigned i = 0; i < 6; ++i) {
        if (!octal_digit(lexer->lookahead)) return false;
        console = console && lexer->lookahead == (i == 5 ? '3' : '0');
        lexer->advance(lexer, false);
    }
    lexer->mark_end(lexer);
    if (!consume_literal(lexer, " MASK ")) return false;
    if (console && valid[STARTUP_CONSOLE_MASK_ADDRESS] && consume_literal(lexer, "31") &&
        consume_columns(lexer, 4, octal_digit) && (lexer->lookahead == '0' || lexer->lookahead == '4')) {
        lexer->advance(lexer, false);
        if (consume_literal(lexer, "000") && consume_columns(lexer, 2, octal_digit) &&
            (lexer->lookahead == ' ' || at_record_end(lexer))) {
            lexer->result_symbol = STARTUP_CONSOLE_MASK_ADDRESS;
            return true;
        }
    }
    if (!valid[STARTUP_MASK_ADDRESS]) return false;
    lexer->result_symbol = STARTUP_MASK_ADDRESS;
    return true;
}

static bool startup_patch_prefix(TSLexer *lexer, bool *recognized_opcode, bool sdld) {
    bool address_is_octal = true;
    do {
        address_is_octal = address_is_octal && octal_digit(lexer->lookahead);
        lexer->advance(lexer, false);
    } while (digit(lexer->lookahead) && lexer->get_column(lexer) < 6);
    if (lexer->lookahead != ' ') return false;
    // Return only the address; the lookahead verifies the fixed-position opcode.
    lexer->mark_end(lexer);
    while (lexer->get_column(lexer) < 7 && lexer->lookahead == ' ') lexer->advance(lexer, false);
    if (lexer->get_column(lexer) != 7 ||
        !consume_literal(lexer, sdld && upper_ascii(lexer->lookahead) == 'P' ? "PATCH" : "OCTAL") ||
        (!at_record_end(lexer) && lexer->lookahead != ' ')) return false;
    *recognized_opcode = true;
    while (lexer->get_column(lexer) < 15 && lexer->lookahead == ' ') lexer->advance(lexer, false);
    return address_is_octal && lexer->get_column(lexer) == 15 && octal_digit(lexer->lookahead);
}

static bool sdld_fixed_domain(TSLexer *lexer) {
    if (lexer->get_column(lexer) != 72 || lexer->lookahead != '.') return false;
    lexer->advance(lexer, false);
    if (!letter(lexer->lookahead)) return false;
    lexer->advance(lexer, false);
    return consume_columns(lexer, 4, alphanumeric) &&
        (horizontal(lexer->lookahead) || at_record_end(lexer));
}

static void skip_horizontal(TSLexer *lexer) {
    while (horizontal(lexer->lookahead)) lexer->advance(lexer, false);
}

static bool startup_next_operand(TSLexer *lexer) {
    skip_horizontal(lexer);
    if (lexer->lookahead == '\r') lexer->advance(lexer, false);
    if (lexer->lookahead == '\n') {
        lexer->advance(lexer, false);
        if (lexer->lookahead != '$') return false;
        lexer->advance(lexer, false);
        if (!horizontal(lexer->lookahead)) return false;
        skip_horizontal(lexer);
        if (!consume_literal(lexer, "ETC") || !horizontal(lexer->lookahead)) return false;
        skip_horizontal(lexer);
    }
    return true;
}

static bool startup_comma_next_operand(TSLexer *lexer) {
    lexer->advance(lexer, false);
    lexer->mark_end(lexer);  /* Consume only the comma; leave ETC and selector to the grammar. */
    return startup_next_operand(lexer);
}

static bool startup_tape_exception(const char *word) {
    static const char *const codes[] = {"ABC7", "BC7", "ABCD9", "BCD9", "CD9", "DE9", "D9", "E9"};
    for (unsigned i = 0; i < sizeof(codes) / sizeof(*codes); ++i)
        if (!strcmp(word, codes[i])) return true;
    return false;
}

static bool startup_tape_leading_density(TSLexer *lexer) {
    char code[6];
    unsigned length = 0;
    while (letter(lexer->lookahead) && length < 4) {
        code[length++] = (char)upper_ascii(lexer->lookahead);
        lexer->advance(lexer, false);
    }
    if (lexer->lookahead != '7' && lexer->lookahead != '9') return false;
    lexer->mark_end(lexer);
    const bool name_shaped = length <= 2;
    code[length++] = (char)lexer->lookahead;
    code[length] = '\0';
    if (!startup_tape_exception(code)) return false;
    lexer->advance(lexer, false);
    if (lexer->lookahead != ',') return false;
    lexer->advance(lexer, false);
    if (!startup_next_operand(lexer)) return false;

    char name[4];
    length = 0;
    while (alphanumeric(lexer->lookahead) && length < 3) {
        name[length++] = (char)upper_ascii(lexer->lookahead);
        lexer->advance(lexer, false);
    }
    name[length] = '\0';
    if (lexer->lookahead != ',' && !horizontal(lexer->lookahead) && !at_record_end(lexer)) return false;
    if (length == 2 ? !letter(name[0]) : length != 3 || name[0] == '0' || !letter(name[1])) return false;
    // Prefer the leading logical name when both operands can be read as exception codes.
    return !name_shaped || !startup_tape_exception(name);
}

static bool startup_dump_comma(TSLexer *lexer, const bool *valid) {
    static const char *const shared[] = {
        "ALL7", "ANY", "NODUMP", "PSDUMP", "W4DUMP", "SSDUMP", "W5DUMP",
        "WSDUMP", "W6DUMP", "C4DUMP", "C5DUMP", "C6DUMP"
    };
    static const char *const user_only[] = {
        "INHIBD", "MINI", "NOSHR", "OSEXT", "SHRRW", "STACKS", "WSR01"
    };
    const bool user = valid[STARTUP_USER_DUMP_COMMA];
    if (!startup_comma_next_operand(lexer)) return false;
    char selector[7];
    unsigned length = 0;
    while (alphanumeric(lexer->lookahead) && length < sizeof(selector) - 1) {
        selector[length++] = (char)upper_ascii(lexer->lookahead);
        lexer->advance(lexer, false);
    }
    if (lexer->lookahead != ',' && !horizontal(lexer->lookahead) && !at_record_end(lexer)) return false;
    selector[length] = '\0';
    for (unsigned i = 0; i < sizeof(shared) / sizeof(*shared); ++i) {
        if (!strcmp(selector, shared[i])) {
            lexer->result_symbol = user ? STARTUP_USER_DUMP_COMMA : STARTUP_SAVE_DUMP_COMMA;
            return true;
        }
    }
    if (user) {
        for (unsigned i = 0; i < sizeof(user_only) / sizeof(*user_only); ++i) {
            if (!strcmp(selector, user_only[i])) {
                lexer->result_symbol = STARTUP_USER_DUMP_COMMA;
                return true;
            }
        }
    }
    return false;
}

static bool startup_mpc_comma(TSLexer *lexer, const bool *valid) {
    if (!startup_comma_next_operand(lexer)) return false;
    char keyword[5];
    unsigned length = 0;
    while (alphanumeric(lexer->lookahead) && length < sizeof(keyword) - 1) {
        keyword[length++] = (char)upper_ascii(lexer->lookahead);
        lexer->advance(lexer, false);
    }
    if (lexer->lookahead != '-') return false;
    keyword[length] = '\0';
    if (valid[STARTUP_MPC_CONTROLLER_COMMA] &&
        (!strcmp(keyword, "IMU") || !strcmp(keyword, "IMX") || !strcmp(keyword, "IOM") ||
         !strcmp(keyword, "IOP") || !strcmp(keyword, "IOX"))) {
        lexer->result_symbol = STARTUP_MPC_CONTROLLER_COMMA;
        return true;
    }
    if (valid[STARTUP_MPC_CHANNEL_COMMA] && (!strcmp(keyword, "CH") || !strcmp(keyword, "PUB"))) {
        lexer->result_symbol = STARTUP_MPC_CHANNEL_COMMA;
        return true;
    }
    if (valid[STARTUP_MPC_PORT_COMMA] && !strcmp(keyword, "PORT")) {
        lexer->result_symbol = STARTUP_MPC_PORT_COMMA;
        return true;
    }
    return false;
}

static bool startup_mpc_continuation_comment(TSLexer *lexer) {
    do lexer->advance(lexer, true); while (horizontal(lexer->lookahead));
    if (at_record_end(lexer)) return false;
    lexer->mark_end(lexer);
    if (upper_ascii(lexer->lookahead) == 'P') {
        if (consume_literal(lexer, "PSI-")) {
            const bool has_index = digit(lexer->lookahead);
            while (digit(lexer->lookahead)) lexer->advance(lexer, false);
            if (has_index && lexer->lookahead == ',') return false;
        }
        lexer->mark_end(lexer);
    }
    while (!at_record_end(lexer)) {
        const bool content = !horizontal(lexer->lookahead);
        lexer->advance(lexer, false);
        if (content) lexer->mark_end(lexer);
    }
    if (lexer->eof(lexer) || !startup_next_operand(lexer) || !consume_literal(lexer, "PSI-")) return false;
    return digit(lexer->lookahead);
}

static bool extedit_address(TSLexer *lexer) {
    if (!octal_digit(lexer->lookahead)) return false;
    do {
        lexer->advance(lexer, false);
    } while (octal_digit(lexer->lookahead));
    lexer->mark_end(lexer);
    if (!horizontal(lexer->lookahead)) return false;
    skip_horizontal(lexer);
    return consume_literal(lexer, "OCTAL") &&
        (horizontal(lexer->lookahead) || at_record_end(lexer));
}

static bool srclib_tail(TSLexer *lexer) {
    unsigned column = lexer->get_column(lexer);
    while (column < 72 && horizontal(lexer->lookahead)) {
        lexer->advance(lexer, false);
        ++column;
    }
    if (column == 72) {
        while (column < 80 && !at_record_end(lexer)) {
            if (lexer->lookahead < ' ' || lexer->lookahead > '~') return false;
            lexer->advance(lexer, false);
            ++column;
        }
        skip_horizontal(lexer);
    }
    return at_record_end(lexer);
}

static bool srclib_prefix(TSLexer *lexer, const bool *valid) {
    skip_horizontal(lexer);
    const char *word;
    enum TokenType type;
    switch (lexer->lookahead) {
        case 'A': word = "APPEND"; type = SRCLIB_APPEND; break;
        case 'C': word = "CLEAR"; type = SRCLIB_CLEAR; break;
        case 'D': word = "DELETE"; type = SRCLIB_DELETE; break;
        case 'E': word = "EXTRACT"; type = SRCLIB_EXTRACT; break;
        case 'L': word = "LIST"; type = SRCLIB_LIST; break;
        case 'M': word = "MODIFY"; type = SRCLIB_MODIFY; break;
        case 'T': word = "TABLE"; type = SRCLIB_TABLE; break;
        case '-': word = "-ALTER"; type = SRCLIB_ALTER; break;
        case '*': word = "*END*"; type = SRCLIB_END; break;
        default: return false;
    }
    if (!valid[type]) return false;
    for (; *word; ++word) {
        if (lexer->lookahead != *word) return false;
        lexer->advance(lexer, false);
    }
    if (!horizontal(lexer->lookahead) && !at_record_end(lexer)) return false;
    lexer->mark_end(lexer);
    if (type == SRCLIB_END && !srclib_tail(lexer)) return false;
    lexer->result_symbol = type;
    return true;
}

static bool media_eof_card(TSLexer *lexer) {
    if (!consume_literal(lexer, "***EOF")) return false;
    lexer->mark_end(lexer);
    skip_horizontal(lexer);
    return at_record_end(lexer);
}

static bool utility_file_character(int32_t c) { return alphanumeric(c) || c == '*'; }

static bool srclib_extract_member(TSLexer *lexer) {
    bool has_name = false;
    while (!horizontal(lexer->lookahead) && !at_record_end(lexer) && lexer->lookahead != ',') {
        lexer->advance(lexer, false);
        has_name = true;
    }
    if (!has_name || !horizontal(lexer->lookahead)) return false;
    lexer->mark_end(lexer);
    skip_horizontal(lexer);
    return lexer->get_column(lexer) < 72 && consume_columns(lexer, 2, utility_file_character) &&
        (horizontal(lexer->lookahead) || at_record_end(lexer));
}

static bool utility_period_end(TSLexer *lexer) {
    if (!consume_literal(lexer, ".")) return false;
    skip_horizontal(lexer);
    return at_record_end(lexer);
}

static bool utility_dump_body(TSLexer *lexer) {
    if (!horizontal(lexer->lookahead)) return false;
    skip_horizontal(lexer);
    return consume_literal(lexer, "ALF") && utility_period_end(lexer);
}

static bool utility_single_file_body(TSLexer *lexer) {
    if (!horizontal(lexer->lookahead)) return false;
    skip_horizontal(lexer);
    return consume_columns(lexer, 2, utility_file_character) && utility_period_end(lexer);
}

static bool utility_write_body(TSLexer *lexer) {
    if (!horizontal(lexer->lookahead)) return false;
    do {
        skip_horizontal(lexer);
        if (!consume_columns(lexer, 2, utility_file_character)) return false;
    } while (horizontal(lexer->lookahead));
    return utility_period_end(lexer);
}

static bool utility_read_body(TSLexer *lexer) {
    if (!horizontal(lexer->lookahead)) return false;
    skip_horizontal(lexer);
    bool allow_inline_action = false;
    for (;;) {
        if (!utility_file_character(lexer->lookahead)) return false;
        const bool starts_w = upper_ascii(lexer->lookahead) == 'W';
        const bool starts_d = upper_ascii(lexer->lookahead) == 'D';
        lexer->advance(lexer, false);
        if (!utility_file_character(lexer->lookahead)) return false;
        const bool starts_wr = starts_w && upper_ascii(lexer->lookahead) == 'R';
        const bool starts_du = starts_d && upper_ascii(lexer->lookahead) == 'U';
        lexer->advance(lexer, false);
        if (starts_wr && upper_ascii(lexer->lookahead) == 'I')
            return allow_inline_action && consume_literal(lexer, "ITE") && utility_write_body(lexer);
        if (starts_du && upper_ascii(lexer->lookahead) == 'M')
            return allow_inline_action && consume_literal(lexer, "MP") && utility_dump_body(lexer);
        if (lexer->lookahead == '.') return utility_period_end(lexer);
        if (at_record_end(lexer)) return true;
        if (horizontal(lexer->lookahead)) {
            skip_horizontal(lexer);
            if (at_record_end(lexer)) return true;
            allow_inline_action = true;
            continue;
        }
        if (lexer->lookahead != ',') return false;
        lexer->advance(lexer, false);
        skip_horizontal(lexer);
        allow_inline_action = false;
        if (at_record_end(lexer)) return false;
    }
}

static bool utility_numeric_file_option(TSLexer *lexer) {
    switch (upper_ascii(lexer->lookahead)) {
        case 'C': if (!consume_literal(lexer, "CISZ/")) return false; break;
        case 'F': if (!consume_literal(lexer, "FLR/")) return false; break;
        case 'V': if (!consume_literal(lexer, "VLR/")) return false; break;
        default: return false;
    }
    if (!digit(lexer->lookahead)) return false;
    do lexer->advance(lexer, false); while (digit(lexer->lookahead));
    return true;
}

static bool utility_file_body(TSLexer *lexer) {
    if (!horizontal(lexer->lookahead)) return false;
    skip_horizontal(lexer);
    if (!consume_columns(lexer, 2, utility_file_character) || !consume_literal(lexer, ",")) return false;
    skip_horizontal(lexer);
    switch (upper_ascii(lexer->lookahead)) {
        case 'U':
            lexer->advance(lexer, false);
            // Delegate indexed continuation and errors to the parser; lookahead stays on this record.
            if (upper_ascii(lexer->lookahead) == 'I') return consume_literal(lexer, "IND/");
            if (!consume_literal(lexer, "FF")) return false;
            break;
        case 'T': if (!consume_literal(lexer, "TSS")) return false; break;
        case 'G': if (!consume_literal(lexer, "GFRC")) return false; break;
        default: if (!utility_numeric_file_option(lexer)) return false;
    }
    while (lexer->lookahead == ',') {
        lexer->advance(lexer, false);
        skip_horizontal(lexer);
        if (!utility_numeric_file_option(lexer)) return false;
    }
    return utility_period_end(lexer);
}

static bool utility_prefix(TSLexer *lexer, const bool *valid) {
    skip_horizontal(lexer);
    if (valid[UTILITY_PROC_PREFIX] && upper_ascii(lexer->lookahead) == 'P') {
        if (!consume_literal(lexer, "PROC") || lexer->lookahead != '.') return false;
        lexer->mark_end(lexer);
        lexer->advance(lexer, false);
        skip_horizontal(lexer);
        if (!at_record_end(lexer)) return false;
        lexer->result_symbol = UTILITY_PROC_PREFIX;
        return true;
    }
    if (upper_ascii(lexer->lookahead) == 'R') {
        lexer->advance(lexer, false);
        if (upper_ascii(lexer->lookahead) == 'E') {
            lexer->advance(lexer, false);
            if (upper_ascii(lexer->lookahead) == 'A') {
                if (!valid[UTILITY_READ_PREFIX] || !consume_literal(lexer, "AD")) return false;
                lexer->mark_end(lexer);
                lexer->result_symbol = UTILITY_READ_PREFIX;
                return utility_read_body(lexer);
            }
            if (!valid[UTILITY_REWIND_PREFIX] || !consume_literal(lexer, "WIND")) return false;
        } else {
            if (!valid[UTILITY_REWIND_PREFIX] || !consume_literal(lexer, "W")) return false;
            if (upper_ascii(lexer->lookahead) == 'D') lexer->advance(lexer, false);
        }
        lexer->mark_end(lexer);
        lexer->result_symbol = UTILITY_REWIND_PREFIX;
        return utility_single_file_body(lexer);
    }
    if (valid[UTILITY_DUMP_PREFIX] && upper_ascii(lexer->lookahead) == 'D') {
        if (!consume_literal(lexer, "DUMP")) return false;
        lexer->mark_end(lexer);
        lexer->result_symbol = UTILITY_DUMP_PREFIX;
        return utility_dump_body(lexer);
    }
    if (valid[UTILITY_ILOAD_PREFIX] && upper_ascii(lexer->lookahead) == 'I') {
        if (!consume_literal(lexer, "ILOAD")) return false;
        lexer->mark_end(lexer);
        lexer->result_symbol = UTILITY_ILOAD_PREFIX;
        return utility_single_file_body(lexer);
    }
    if (valid[UTILITY_WRITE_PREFIX] && upper_ascii(lexer->lookahead) == 'W') {
        if (!consume_literal(lexer, "WRITE")) return false;
        lexer->mark_end(lexer);
        lexer->result_symbol = UTILITY_WRITE_PREFIX;
        return utility_write_body(lexer);
    }
    if (valid[UTILITY_FILE_PREFIX] && upper_ascii(lexer->lookahead) == 'U') {
        if (!consume_literal(lexer, "U8FD")) return false;
        lexer->mark_end(lexer);
        lexer->result_symbol = UTILITY_FILE_PREFIX;
        return utility_file_body(lexer);
    }
    return false;
}

static bool utility_procedure_prefix(TSLexer *lexer, const bool *valid) {
    static const struct { const char *name; enum TokenType token; } verbs[] = {
        {"SET", UTILITY_PROC_SET}, {"MOVE", UTILITY_PROC_MOVE}, {"PRINT", UTILITY_PROC_PRINT},
        {"IF", UTILITY_PROC_IF}, {"READ", UTILITY_PROC_READ}, {"WRITE", UTILITY_PROC_WRITE},
    };
    skip_horizontal(lexer);
    if (upper_ascii(lexer->lookahead) < 'A' || upper_ascii(lexer->lookahead) > 'Z') return false;
    // On labels, leave the name to the grammar so indentation is not part of its range.
    lexer->mark_end(lexer);
    char word[16];
    unsigned len = 0;
    do {
        if (len < sizeof(word) - 1) word[len] = (char)upper_ascii(lexer->lookahead);
        ++len;
        lexer->advance(lexer, false);
    } while (alphanumeric(lexer->lookahead) || lexer->lookahead == '-' || lexer->lookahead == '_');
    if (len < sizeof(word)) {
        word[len] = '\0';
        for (unsigned i = 0; i < sizeof(verbs) / sizeof(*verbs); ++i) {
            if (strcmp(verbs[i].name, word)) continue;
            if (!valid[verbs[i].token] || !horizontal(lexer->lookahead)) return false;
            lexer->mark_end(lexer);
            lexer->result_symbol = verbs[i].token;
            return true;
        }
        if (!strcmp(word, "EXIT") || !strcmp(word, "STOP") || !strcmp(word, "ABORT") ||
            !strcmp(word, "LOOP") || !strcmp(word, "PROC") || !strcmp(word, "CANCEL") ||
            !strcmp(word, "EXECUTE")) return false;
    }
    if (!valid[UTILITY_PROC_LABEL] || !utility_period_end(lexer)) return false;
    lexer->result_symbol = UTILITY_PROC_LABEL;
    return true;
}

static bool filsys_file_name(TSLexer *lexer) {
    if (!alphanumeric(lexer->lookahead)) return false;
    do {
        lexer->advance(lexer, false);
    } while (alphanumeric(lexer->lookahead) || lexer->lookahead == '_' ||
             lexer->lookahead == '.' || lexer->lookahead == '-');
    return true;
}

static bool psm_prefix(TSLexer *lexer, const bool *valid) {
    skip_horizontal(lexer);
    const char *word;
    enum TokenType type;
    switch (upper_ascii(lexer->lookahead)) {
        case 'F': word = "FIELD"; type = PSM_FIELD; break;
        case 'I': word = "INPUT"; type = PSM_INPUT; break;
        case 'O': word = "OUTPUT"; type = PSM_OUTPUT; break;
        case 'S':
            lexer->advance(lexer, false);
            if (upper_ascii(lexer->lookahead) == 'E') {
                word = "EQ"; type = PSM_SEQ;
            } else {
                word = "ORT"; type = PSM_SORT;
            }
            break;
        default: return false;
    }
    if (!valid[type] || !consume_literal(lexer, word) ||
        (!horizontal(lexer->lookahead) && !at_record_end(lexer))) return false;
    lexer->mark_end(lexer);
    lexer->result_symbol = type;
    return true;
}

static bool filsys_prefix(TSLexer *lexer, const bool *valid) {
    skip_horizontal(lexer);
    lexer->mark_end(lexer);
    const char *word;
    enum TokenType type;
    switch (upper_ascii(lexer->lookahead)) {
        case 'C':
            lexer->advance(lexer, false);
            switch (upper_ascii(lexer->lookahead)) {
                case 'C':
                    lexer->advance(lexer, false);
                    if (horizontal(lexer->lookahead)) {
                        word = ""; type = FILSYS_CC_PREFIX;
                    } else {
                        word = "REAT"; type = FILSYS_CATALOG_PREFIX;
                    }
                    break;
                case 'F': word = "F"; type = FILSYS_CF_PREFIX; break;
                case 'R': word = "RMAST"; type = FILSYS_MASTER_PREFIX; break;
                case 'P': word = "POS"; type = FILSYS_CPOS_PREFIX; break;
                case 'L': word = "LIST"; type = FILSYS_CLIST_PREFIX; break;
                default: return false;
            }
            break;
        case 'M': word = "MF"; type = FILSYS_RENAME_PREFIX; break;
        case 'I': word = "IGNORE"; type = FILSYS_IGNORE_PREFIX; break;
        case 'U': word = "USERID"; type = FILSYS_USERID_PREFIX; break;
        case 'R':
            if (!consume_literal(lexer, "RESTORE")) return false;
            if (upper_ascii(lexer->lookahead) == 'M') {
                word = "MAST"; type = FILSYS_RESTOREMAST_PREFIX;
            } else {
                word = ""; type = FILSYS_RESTORE_PREFIX;
            }
            break;
        case 'S': word = "SAVEMAST"; type = FILSYS_SAVEMAST_PREFIX; break;
        case 'F':
            lexer->advance(lexer, false);
            switch (upper_ascii(lexer->lookahead)) {
                case 'C':
                    lexer->advance(lexer, false);
                    if (horizontal(lexer->lookahead)) {
                        word = "";
                        type = FILSYS_FC_PREFIX;
                    } else {
                        word = "REAT";
                        type = FILSYS_CREATE_PREFIX;
                    }
                    break;
                case 'P':
                    lexer->advance(lexer, false);
                    word = horizontal(lexer->lookahead) ? "" : "URGE";
                    type = FILSYS_FPURGE_PREFIX;
                    break;
                default: return false;
            }
            break;
        case 'L': word = "LIST"; type = FILSYS_LIST_PREFIX; break;
        default: return false;
    }
    if (!(valid[type] || (type == FILSYS_RENAME_PREFIX && valid[FILSYS_MODIFY_PREFIX])) ||
        !consume_literal(lexer, word)) return false;
    // Compact records keep indentation outside the named operation token.
    if (type == FILSYS_CC_PREFIX || type == FILSYS_CF_PREFIX) {
        if (!horizontal(lexer->lookahead)) return false;
        lexer->result_symbol = type;
        return true;
    }
    lexer->mark_end(lexer);
    if (!horizontal(lexer->lookahead)) {
        if ((type == FILSYS_SAVEMAST_PREFIX || type == FILSYS_RESTOREMAST_PREFIX) && at_record_end(lexer)) {
            lexer->result_symbol = type;
            return true;
        }
        if (type != FILSYS_CREATE_PREFIX || !consume_literal(lexer, "/IDS/") ||
            !horizontal(lexer->lookahead)) return false;
    }
    if (type == FILSYS_RENAME_PREFIX) {
        skip_horizontal(lexer);
        const bool local_file = filsys_file_name(lexer) && lexer->lookahead == ',';
        if (!local_file) {
            if (!valid[FILSYS_MODIFY_PREFIX] || lexer->lookahead < '!' || lexer->lookahead > '~' ||
                lexer->lookahead == ',') return false;
            do {
                lexer->advance(lexer, false);
            } while (lexer->lookahead >= '!' && lexer->lookahead <= '~' && lexer->lookahead != ',');
        }
        if (!consume_literal(lexer, ",")) return false;
        skip_horizontal(lexer);
        const int32_t first = upper_ascii(lexer->lookahead);
        if (valid[FILSYS_MODIFY_PREFIX] && first == 'A') {
            lexer->advance(lexer, false);
            if (!consume_literal(lexer, upper_ascii(lexer->lookahead) == 'C' ? "CCESS/" : "BORT/")) return false;
            type = FILSYS_MODIFY_PREFIX;
        } else if (valid[FILSYS_MODIFY_PREFIX] && first == 'P') {
            if (!consume_literal(lexer, "PAGESIZE/")) return false;
            type = FILSYS_MODIFY_PREFIX;
        } else {
            if (!local_file || !valid[type] ||
                !consume_literal(lexer, "NEWNAM/") || !filsys_file_name(lexer) ||
                !consume_literal(lexer, "/")) return false;
            skip_horizontal(lexer);
            if (!at_record_end(lexer)) return false;
        }
    } else if (type == FILSYS_IGNORE_PREFIX) {
        skip_horizontal(lexer);
        if (!consume_literal(lexer, "ERRS")) return false;
        skip_horizontal(lexer);
        if (!at_record_end(lexer)) return false;
    }
    lexer->result_symbol = type;
    return true;
}

static bool alter_identification(TSLexer *lexer) {
    unsigned column = lexer->get_column(lexer);
    if (column > 72) return false;
    while (column < 72) {
        if (lexer->lookahead != ' ') return false;
        lexer->advance(lexer, true);
        ++column;
    }
    bool has_text = false;
    for (; column < 80 && !at_record_end(lexer); ++column) {
        if (lexer->lookahead < ' ' || lexer->lookahead > '~') return false;
        has_text |= lexer->lookahead != ' ';
        lexer->advance(lexer, false);
    }
    if (!has_text) return false;
    lexer->mark_end(lexer);
    while (horizontal(lexer->lookahead)) lexer->advance(lexer, false);
    return at_record_end(lexer);
}

static bool bmc_files_prefix(TSLexer *lexer) {
    if (!consume_literal(lexer, "FILES ")) return false;
    lexer->mark_end(lexer);
    if (!consume_columns(lexer, 6, digit)) return false;
    if (digit(lexer->lookahead) && !consume_columns(lexer, 6, digit)) return false;
    while (horizontal(lexer->lookahead)) lexer->advance(lexer, false);
    return at_record_end(lexer);
}

static unsigned fixed_body_length(TSLexer *lexer, char *body, unsigned size) {
    lexer->mark_end(lexer);
    unsigned length = 0;
    while (length < size && lexer->lookahead >= ' ' && lexer->lookahead <= '~') {
        body[length++] = (char)upper_ascii(lexer->lookahead);
        lexer->advance(lexer, false);
    }
    skip_horizontal(lexer);
    return at_record_end(lexer) ? length : 0;
}

static bool all_columns(const char *body, unsigned count, bool (*accept)(int32_t)) {
    for (unsigned i = 0; i < count; ++i)
        if (!accept(body[i])) return false;
    return true;
}

static bool blank(int32_t c) { return c == ' '; }

static bool object_prefix(TSLexer *lexer, const bool *valid, bool model655) {
    char body[65]; // Columns 16 through 80.
    if (!consume_literal(lexer, model655 ? " " : "  ")) return false;
    unsigned length = fixed_body_length(lexer, body, sizeof(body));
    // Appendix A's MPCB stamp ends in column 79, not 80.
    if (!model655 && valid[STARTUP_MPCB_OBJECT_PREFIX] &&
        (length == 64 || (length == 65 && body[64] == ' ')) &&
        !memcmp(body + 19, "CON", 3) && all_columns(body + 22, 22, blank) &&
        body[44] == 'G' && all_columns(body + 45, 5, blank) &&
        all_columns(body + 50, 6, digit) && !memcmp(body + 56, "MPCB0000", 8)) {
        lexer->result_symbol = STARTUP_MPCB_OBJECT_PREFIX;
        return true;
    }
    if (length != sizeof(body)) return false;
    if (!model655 && valid[FIRMWARE_PREFIX] && all_columns(body, 6, alphanumeric) && all_columns(body + 6, 13, blank) &&
        !memcmp(body + 19, "DAT", 3) && all_columns(body + 22, 29, blank) &&
        !memcmp(body + 51, "REV.", 4) && all_columns(body + 55, 2, alphanumeric) &&
        all_columns(body + 57, 4, digit) && !memcmp(body + 61, "0000", 4)) {
        lexer->result_symbol = FIRMWARE_PREFIX;
        return true;
    }
    const enum TokenType timed = model655 ? TIMED_OBJECT_655_PREFIX : TIMED_OBJECT_PREFIX;
    if (valid[timed] && body[44] == ' ' && all_columns(body + 45, 12, digit) &&
        all_columns(body + 57, 8, alphanumeric)) {
        lexer->result_symbol = timed;
        return true;
    }
    if (!model655 && valid[DATED_OBJECT_PREFIX] && all_columns(body + 57, 8, alphanumeric) &&
        (all_columns(body + 44, 7, blank) || (all_columns(body + 44, 6, digit) && body[50] == ',')) &&
        (all_columns(body + 51, 6, blank) || all_columns(body + 51, 6, digit))) {
        lexer->result_symbol = DATED_OBJECT_PREFIX;
        return true;
    }
    return false;
}

static bool identified_dkend_prefix(TSLexer *lexer) {
    char body[68]; // Columns 13 through 80.
    if (fixed_body_length(lexer, body, sizeof(body)) != sizeof(body) ||
        !all_columns(body + 60, 8, alphanumeric)) return false;
    const char *title = body + 54; // Columns 67 through 72.
    if (!all_columns(title, 6, blank) && !all_columns(title, 6, digit) &&
        memcmp(title, "NO TTL", 6)) return false;
    if (all_columns(body, 54, blank)) return true;
    return !memcmp(body, "   ", 3) &&
        ((!memcmp(body + 3, "CONTINUE", 8) && all_columns(body + 11, 43, blank)) ||
         (!memcmp(body + 3, ".ALODR", 6) && all_columns(body + 9, 45, blank)));
}

static bool advance_to_card_operation(TSLexer *lexer, char operation[8]) {
    while (!lexer->eof(lexer) && lexer->lookahead != '\n') lexer->advance(lexer, false);
    if (lexer->eof(lexer)) return false;
    lexer->advance(lexer, false);
    if (lexer->lookahead != '$') return false;
    lexer->advance(lexer, false);
    if (!horizontal(lexer->lookahead)) return false;
    skip_horizontal(lexer);
    unsigned length = 0;
    while (!horizontal(lexer->lookahead) && !at_record_end(lexer)) {
        if (length == 7 || (!alphanumeric(lexer->lookahead) && lexer->lookahead != '?')) return false;
        operation[length++] = (char)upper_ascii(lexer->lookahead);
        lexer->advance(lexer, false);
    }
    operation[length] = '\0';
    return true;
}

static bool dcpy_object_member(TSLexer *lexer) {
    if (!consume_literal(lexer, "DCPY.OBJ") ||
        (!horizontal(lexer->lookahead) && !at_record_end(lexer))) return false;
    lexer->mark_end(lexer);
    char operation[8];
    return advance_to_card_operation(lexer, operation) && !strcmp(operation, "EXECUTE");
}

static bool gmap_lowload_resumes(TSLexer *lexer) {
    char operation[8];
    if (!advance_to_card_operation(lexer, operation) || !horizontal(lexer->lookahead)) return false;
    const bool permanent = !strcmp(operation, "PRMFL");
    if (!permanent && strcmp(operation, "FILE")) return false;
    skip_horizontal(lexer);
    const char *code = permanent && upper_ascii(lexer->lookahead) == 'G' ? "G*" : "C*";
    if (!consume_literal(lexer, code)) return false;
    return (permanent && lexer->lookahead == '/') || lexer->lookahead == ',';
}

static bool gmap_resource_setup(TSLexer *lexer) {
    char operation[8];
    do {
        if (!advance_to_card_operation(lexer, operation)) return false;
    } while (!strcmp(operation, "ETC"));
    if (!strcmp(operation, "LOW")) {
        if (!horizontal(lexer->lookahead)) return false;
        skip_horizontal(lexer);
        if (!consume_literal(lexer, "LOAD") ||
            (!horizontal(lexer->lookahead) && !at_record_end(lexer))) return false;
    } else if (strcmp(operation, "LOWLOAD")) return false;
    return gmap_lowload_resumes(lexer);
}

static bool bsort_deck_target(TSLexer *lexer) {
    return consume_literal(lexer, "UW_TOOLS/BSORT") &&
        (horizontal(lexer->lookahead) || at_record_end(lexer));
}

static enum TokenType selection_target(TSLexer *lexer) {
    static const struct {
        const char *name;
        enum TokenType type;
    } known[] = {
        {"$SYSTEM.$SSET.WS.ENABL", TP8_ENABLE_TARGET}, {"$TQ008.JCL/TQ8.RUN", TP8_INIT_TARGET},
        {"CC/TF", TF_SELECT_PREFIX}, {"&CL00RP/JCL/COMPILE", C_COMPILE_SELECT_PREFIX},
        {"&CL00RP/JCL/BATCHLOAD", C_LOAD_SELECT_PREFIX}, {"&CL00RP/JCL/TSSLOAD", C_LOAD_SELECT_PREFIX},
        {"B/EXECUTE", TOOLCHAIN_EXECUTE_PREFIX}, {"PASCAL/EXECUTE", TOOLCHAIN_EXECUTE_PREFIX},
        {"B/COMPILE", B_COMPILE_SELECT_PREFIX}, {"PASCAL/COMPILE", PASCAL_COMPILE_SELECT_PREFIX},
    };
    static const char member[] = "DCPY.OBJ";
    char target[32];
    unsigned length = 0, matched = 0;
    while (!horizontal(lexer->lookahead) && !at_record_end(lexer) && lexer->lookahead != ',') {
        const int32_t ch = upper_ascii(lexer->lookahead);
        if (length < sizeof(target) - 1) target[length++] = ch < 128 ? (char)ch : '?';
        else length = sizeof(target);
        if (ch == '/') matched = 0;
        else if (matched < sizeof(member) - 1 && ch == member[matched]) ++matched;
        else matched = sizeof(member);
        lexer->advance(lexer, false);
    }
    if (lexer->lookahead != ',') {
        if (matched == sizeof(member) - 1) return DCPY_SELECT_PREFIX;
        if (length == sizeof("UW_TOOLS/BSORT") - 1 &&
            !memcmp(target, "UW_TOOLS/BSORT", length)) return BSORT_SELECT_PREFIX;
    }
    if (length == sizeof(target)) return 0;
    target[length] = '\0';
    for (unsigned i = 0; i < sizeof(known) / sizeof(*known); ++i)
        if (!strcmp(target, known[i].name)) return known[i].type;
    return 0;
}

static bool selection_prefix(Scanner *scanner, TSLexer *lexer, const bool *valid) {
    static const char *const resource_cards[] = {
        "LIMITS", "PRMFL", "FILE", "FFILE", "TAPE", "TAPE7", "TAPE9", "NTAPE", "SYSOUT",
        "DISC", "DRUM", "MASS", "PERM",
    };
    if (!horizontal(lexer->lookahead)) return false;
    lexer->mark_end(lexer);
    bool can_resume = valid[ACTIVITY_SELECT_PREFIX];
    bool bsort = false;
    bool tf = false;
    bool dcpy = false;
    enum Tp8Mode tp8 = TP8_NONE;
    if (can_resume || valid[BSORT_SELECT_PREFIX] || valid[B_COMPILE_SELECT_PREFIX] ||
        valid[PASCAL_COMPILE_SELECT_PREFIX] || valid[TOOLCHAIN_EXECUTE_PREFIX] ||
        valid[C_LOAD_SELECT_PREFIX] || valid[C_COMPILE_SELECT_PREFIX] || valid[TF_SELECT_PREFIX] ||
        valid[TP8_SELECT_PREFIX] || valid[DCPY_SELECT_PREFIX]) {
        skip_horizontal(lexer);
        const enum TokenType kind = selection_target(lexer);
        tf = kind == TF_SELECT_PREFIX && valid[TF_SELECT_PREFIX];
        dcpy = kind == DCPY_SELECT_PREFIX && valid[DCPY_SELECT_PREFIX];
        bsort = kind == BSORT_SELECT_PREFIX;
        const bool tp8_target = kind == TP8_INIT_TARGET || kind == TP8_ENABLE_TARGET;
        if (tp8_target && valid[TP8_SELECT_PREFIX])
            tp8 = kind == TP8_ENABLE_TARGET ? TP8_ENABLE : TP8_INIT;
        if (kind && !tp8_target && !bsort && kind != DCPY_SELECT_PREFIX && valid[kind] && !tf) {
            lexer->result_symbol = kind;
            return true;
        }
        if (bsort || kind == TOOLCHAIN_EXECUTE_PREFIX || kind == C_LOAD_SELECT_PREFIX ||
            kind == C_COMPILE_SELECT_PREFIX || kind == TF_SELECT_PREFIX || tp8_target) can_resume = false;
    }
    char operation[8];
    while ((can_resume || dcpy || valid[DATA_SELECT_PREFIX]) && advance_to_card_operation(lexer, operation)) {
        if (dcpy && !strcmp(operation, "EXECUTE")) {
            lexer->result_symbol = DCPY_SELECT_PREFIX;
            return true;
        }
        dcpy = false;
        if (!strcmp(operation, "SELECT")) {
            if (can_resume) {
                skip_horizontal(lexer);
                const enum TokenType kind = selection_target(lexer);
                const bool boundary = kind == TOOLCHAIN_EXECUTE_PREFIX || kind == C_LOAD_SELECT_PREFIX ||
                    kind == C_COMPILE_SELECT_PREFIX || kind == TF_SELECT_PREFIX ||
                    kind == TP8_INIT_TARGET || kind == TP8_ENABLE_TARGET || kind == BSORT_SELECT_PREFIX;
                if (boundary) can_resume = false;
            }
            continue;
        }
        if (!strcmp(operation, "ETC")) continue;
        if (valid[DATA_SELECT_PREFIX] && !strcmp(operation, "ENDJOB")) {
            lexer->result_symbol = DATA_SELECT_PREFIX;
            return true;
        }
        if (can_resume) {
            for (unsigned i = 0; i < sizeof(resource_cards) / sizeof(*resource_cards); ++i) {
                if (!strcmp(operation, resource_cards[i])) {
                    lexer->result_symbol = ACTIVITY_SELECT_PREFIX;
                    return true;
                }
            }
        }
        break;
    }
    if (bsort && valid[BSORT_SELECT_PREFIX]) {
        lexer->result_symbol = BSORT_SELECT_PREFIX;
        return true;
    }
    if (tf) {
        lexer->result_symbol = TF_SELECT_PREFIX;
        return true;
    }
    if (tp8 != TP8_NONE && scanner) {
        scanner->tp8 = tp8;
        lexer->result_symbol = TP8_SELECT_PREFIX;
        return true;
    }
    return false;
}

static bool comment_precedes_selection(TSLexer *lexer) {
    if (!horizontal(lexer->lookahead) && !at_record_end(lexer)) return false;
    lexer->mark_end(lexer);
    char operation[8];
    while (advance_to_card_operation(lexer, operation)) {
        if (!strcmp(operation, "SELECT")) return true;
        if (strcmp(operation, "COMMENT")) return false;
    }
    return false;
}

static bool sced_copy_control(TSLexer *lexer, const bool *valid, enum TokenType *record) {
    char name[8];
    unsigned length = 0;
    lexer->mark_end(lexer);
    do {
        if (length < sizeof(name) - 1) name[length++] = (char)upper_ascii(lexer->lookahead);
        else length = sizeof(name);
        lexer->advance(lexer, false);
    } while (alphanumeric(lexer->lookahead) || lexer->lookahead == '-');
    if (length < sizeof(name)) {
        name[length] = '\0';
        if ((horizontal(lexer->lookahead) || at_record_end(lexer)) &&
            (!strcmp(name, "SELECTD") || !strcmp(name, "ENDCOPY"))) return true;
    }
    const bool separated = horizontal(lexer->lookahead);
    skip_horizontal(lexer);
    if (valid[SCED_DEFINITION_PREFIX] && at_record_end(lexer)) {
        *record = SCED_DEFINITION_PREFIX;
    } else if (valid[SCED_EDIT_PREFIX] && separated && digit(lexer->lookahead)) {
        do lexer->advance(lexer, false); while (digit(lexer->lookahead));
        if (lexer->lookahead == ',') {
            lexer->advance(lexer, false);
            skip_horizontal(lexer);
            if (!digit(lexer->lookahead)) return false;
            do lexer->advance(lexer, false); while (digit(lexer->lookahead));
        }
        skip_horizontal(lexer);
        if (at_record_end(lexer)) *record = SCED_EDIT_PREFIX;
    }
    return false;
}

static bool filedit_copy_control(TSLexer *lexer, const bool *valid, enum TokenType *record, int32_t initial) {
    if (initial == 'L') {
        if (!consume_literal(lexer, "LIST") || !horizontal(lexer->lookahead)) return false;
        lexer->mark_end(lexer);
        skip_horizontal(lexer);
        if (!alphanumeric(lexer->lookahead)) return false;
        do { lexer->advance(lexer, false); } while (alphanumeric(lexer->lookahead) ||
            lexer->lookahead == '.' || lexer->lookahead == '_' || lexer->lookahead == '-');
        if (lexer->lookahead != ',') return false;
        lexer->advance(lexer, false);
        skip_horizontal(lexer);
        if (consume_literal(lexer, "COMDK") && (horizontal(lexer->lookahead) || at_record_end(lexer)))
            *record = FILEDIT_LIST_PREFIX;
        return false;
    }
    if (!consume_literal(lexer, "END")) return false;
    if (upper_ascii(lexer->lookahead) == 'C')
        return consume_literal(lexer, "COPY") && (horizontal(lexer->lookahead) || at_record_end(lexer));
    if (!valid[FILEDIT_END_PREFIX] || !consume_literal(lexer, "EDIT")) return false;
    lexer->mark_end(lexer);
    skip_horizontal(lexer);
    if (at_record_end(lexer)) *record = FILEDIT_END_PREFIX;
    return false;
}

static bool copy_control(TSLexer *lexer, const bool *valid, enum TokenType *record) {
    if (lexer->lookahead != '$') return false;
    lexer->advance(lexer, false);
    if (!horizontal(lexer->lookahead)) return false;
    skip_horizontal(lexer);
    const int32_t initial = upper_ascii(lexer->lookahead);
    if (valid[SPAWN_MARKER_PREFIX] && initial == 'D') {
        if (!consume_literal(lexer, "DUMMY") || !horizontal(lexer->lookahead)) return false;
        lexer->mark_end(lexer);
        skip_horizontal(lexer);
        if (consume_literal(lexer, "GENEW") && (horizontal(lexer->lookahead) || at_record_end(lexer)))
            *record = SPAWN_MARKER_PREFIX;
        return false;
    }
    if ((initial == 'L' && valid[FILEDIT_LIST_PREFIX]) || (initial == 'E' && valid[FILEDIT_END_PREFIX]))
        return filedit_copy_control(lexer, valid, record, initial);
    if ((valid[SCED_EDIT_PREFIX] || valid[SCED_DEFINITION_PREFIX]) && letter(initial))
        return sced_copy_control(lexer, valid, record);
    // SELECTD expands an external data file even inside COPY. SELECT stays raw.
    const char *keyword = initial == 'S' ? "SELECTD" : "ENDCOPY";
    return consume_literal(lexer, keyword) && (horizontal(lexer->lookahead) || at_record_end(lexer));
}

static bool startup_network_model(const char *model) {
    if (!strcmp(model, "UNCP") || !strcmp(model, "SSF")) return true;
    const char *separator = strchr(model, '-');
    if (!separator || !separator[1]) return false;
    for (const char *p = separator + 1; *p; ++p)
        if (!digit(*p)) return false;
    static const char *const numbered[] = {"6616", "6624", "6632", "6670", "FNP", "DDIA", "PPS*FEP"};
    for (unsigned i = 0; i < sizeof(numbered) / sizeof(*numbered); ++i) {
        size_t length = (size_t)(separator - model);
        if (strlen(numbered[i]) == length && !memcmp(model, numbered[i], length)) return true;
    }
    return false;
}

static bool startup_controller_profile_prefix(TSLexer *lexer, const bool *valid) {
    static const char *const models[] = {"CS66", "RMC66", "CS6001", "CS6002", "CS6602", "CS6604", "CS6605"};
    static const char *const disks[] = {"MS0400", "MS0402", "MS0450", "MS0500", "MS0501",
                                      "MSC1A", "MSC1B", "MSD1A", "MSD1B", "MSM1A", "MSM1B", "MSM1E"};
    static const char *const printers[] = {"PR1100", "PR0901", "PR1200", "PR1201", "PR1600"};
    static const char *const card_devices[] = {"READER*MPC31", "CR0501", "CR1050", "CC0401",
        "PUNCH*200", "PUNCH*300", "PUNCH*MPC30", "PC0120", "PC0121", "PC0300"};
    if (lexer->lookahead != '-') return false;
    lexer->advance(lexer, false);
    if (!digit(lexer->lookahead)) return false;
    do lexer->advance(lexer, false); while (digit(lexer->lookahead));
    if (!horizontal(lexer->lookahead)) return false;
    skip_horizontal(lexer);
    if (!consume_literal(lexer, upper_ascii(lexer->lookahead) == 'C' ? "CH-" : "PUB-") ||
        !digit(lexer->lookahead)) return false;
    do lexer->advance(lexer, false); while (digit(lexer->lookahead));
    if (lexer->lookahead != ',') return false;
    lexer->advance(lexer, false);
    if (!startup_next_operand(lexer)) return false;
    char model[13];
    unsigned length = 0;
    while (alphanumeric(lexer->lookahead) || lexer->lookahead == '*' || lexer->lookahead == '-') {
        if (length == sizeof(model) - 1) return false;
        model[length++] = (char)upper_ascii(lexer->lookahead);
        lexer->advance(lexer, false);
    }
    model[length] = '\0';
    if (lexer->lookahead != ',' && !horizontal(lexer->lookahead) && !at_record_end(lexer)) return false;
    if (valid[STARTUP_MCA_PREFIX] && !strcmp(model, "MCA")) {
        lexer->result_symbol = STARTUP_MCA_PREFIX;
        return true;
    }
    if (valid[STARTUP_CONSOLE_PREFIX]) {
        for (unsigned i = 0; i < sizeof(models) / sizeof(*models); ++i) {
            if (!strcmp(model, models[i])) {
                lexer->result_symbol = STARTUP_CONSOLE_PREFIX;
                return true;
            }
        }
    }
    if (valid[STARTUP_DISK_PREFIX]) {
        for (unsigned i = 0; i < sizeof(disks) / sizeof(*disks); ++i) {
            if (!strcmp(model, disks[i])) {
                lexer->result_symbol = STARTUP_DISK_PREFIX;
                return true;
            }
        }
    }
    if (valid[STARTUP_TAPE_PREFIX] &&
        (!strcmp(model, "TAPE*FIPS*9") ||
         (length == 10 && (!memcmp(model, "TAPE*500*", 9) || !memcmp(model, "TAPE*600*", 9) ||
                           !memcmp(model, "TAPE*610*", 9)) && (model[9] == '7' || model[9] == '9')))) {
        lexer->result_symbol = STARTUP_TAPE_PREFIX;
        return true;
    }
    if (valid[STARTUP_PRINTER_PREFIX]) {
        for (unsigned i = 0; i < sizeof(printers) / sizeof(*printers); ++i)
            if (!strcmp(model, printers[i])) {
                lexer->result_symbol = STARTUP_PRINTER_PREFIX;
                return true;
            }
    }
    if (valid[STARTUP_CARD_IO_PREFIX]) {
        for (unsigned i = 0; i < sizeof(card_devices) / sizeof(*card_devices); ++i)
            if (!strcmp(model, card_devices[i])) {
                lexer->result_symbol = STARTUP_CARD_IO_PREFIX;
                return true;
            }
    }
    if (valid[STARTUP_NETWORK_PREFIX] && startup_network_model(model)) {
        lexer->result_symbol = STARTUP_NETWORK_PREFIX;
        return true;
    }
    if (valid[STARTUP_LINK_ADAPTER_PREFIX] && (!strcmp(model, "HYPER") || !strcmp(model, "DBC"))) {
        lexer->result_symbol = STARTUP_LINK_ADAPTER_PREFIX;
        return true;
    }
    return false;
}

static bool slflib_binding_target(TSLexer *lexer) {
    if (lexer->lookahead != ',') return false;
    lexer->advance(lexer, false);
    skip_horizontal(lexer);
    if (!consume_literal(lexer, "R")) return false;
    if (upper_ascii(lexer->lookahead) == 'E' && !consume_literal(lexer, "EAD")) return false;
    if (lexer->lookahead != ',') return false;
    lexer->advance(lexer, false);
    skip_horizontal(lexer);
    if (!consume_literal(lexer, "R")) return false;
    if (upper_ascii(lexer->lookahead) == 'A' && !consume_literal(lexer, "ANDOM")) return false;
    if (lexer->lookahead != ',') return false;
    lexer->advance(lexer, false);
    skip_horizontal(lexer);
    return consume_literal(lexer, "CMDLIB/SLFLIB/HSTAR/LODLIB") &&
        (horizontal(lexer->lookahead) || lexer->lookahead == ',' || at_record_end(lexer));
}

static bool lodlib_scope(const Scanner *scanner) {
    return scanner && (scanner->implicit_tool == IMPLICIT_TOOL_LODLIB ||
                       scanner->implicit_tool == IMPLICIT_TOOL_SLFLIB);
}

static bool scan_card_prefix(Scanner *scanner, TSLexer *lexer, const bool *valid) {
    lexer->advance(lexer, false);
    unsigned spaces = 0;
    while (lexer->lookahead == ' ') {
        spaces++;
        lexer->advance(lexer, false);
    }
    const bool fixed_spacing = spaces == 6 && !horizontal(lexer->lookahead);
    if (!spaces && !horizontal(lexer->lookahead)) return false;
    skip_horizontal(lexer);
    lexer->mark_end(lexer);

    char word[8];
    unsigned length = 0;
    while (alphanumeric(lexer->lookahead)) {
        if (length == sizeof(word) - 1) return false;
        word[length++] = (char)upper_ascii(lexer->lookahead);
        lexer->advance(lexer, false);
    }
    word[length] = '\0';
    if (valid[LODLIB_PREFIX] && !strcmp(word, "LODLIB") &&
        (horizontal(lexer->lookahead) || at_record_end(lexer))) {
        lexer->mark_end(lexer);
        if (scanner) scanner->implicit_tool = IMPLICIT_TOOL_LODLIB;
        lexer->result_symbol = LODLIB_PREFIX;
        return true;
    }
    if (lodlib_scope(scanner) && valid[SLFLIB_BINDING_PREFIX] &&
        !strcmp(word, "PRMFL") && horizontal(lexer->lookahead)) {
        lexer->mark_end(lexer);
        skip_horizontal(lexer);
        if (!consume_literal(lexer, "**") || !slflib_binding_target(lexer)) return false;
        scanner->implicit_tool = IMPLICIT_TOOL_SLFLIB;
        lexer->result_symbol = SLFLIB_BINDING_PREFIX;
        return true;
    }
    if (valid[USERID_PREAMBLE_PREFIX] && !strcmp(word, "USERID") && horizontal(lexer->lookahead)) {
        lexer->mark_end(lexer);
        while (!at_record_end(lexer)) lexer->advance(lexer, false);
        if (lexer->lookahead == '\r') lexer->advance(lexer, false);
        if (lexer->lookahead != '\n') return false;
        lexer->advance(lexer, false);
        if (lexer->lookahead != '$') return false;
        lexer->advance(lexer, false);
        if (!horizontal(lexer->lookahead)) return false;
        skip_horizontal(lexer);
        if (!consume_literal(lexer, "IDENT") || !horizontal(lexer->lookahead)) return false;
        lexer->result_symbol = USERID_PREAMBLE_PREFIX;
        return true;
    }
    if (valid[STARTUP_DUMP_PREFIX] && !strcmp(word, "DUMP") &&
        (horizontal(lexer->lookahead) || at_record_end(lexer))) {
        lexer->mark_end(lexer);
        lexer->result_symbol = STARTUP_DUMP_PREFIX;
        return true;
    }
    if ((valid[SDLD_RUN_PREFIX] || valid[NSC_RUN_PREFIX]) &&
        !strcmp(word, "RUN") && horizontal(lexer->lookahead)) {
        lexer->mark_end(lexer);
        skip_horizontal(lexer);
        if (!consume_literal(lexer, "RUFILE=")) return false;
        if (valid[NSC_RUN_PREFIX] && lexer->lookahead == '&') {
            if (!consume_literal(lexer, "&CV00RP/NSC_RU") ||
                (!horizontal(lexer->lookahead) && !at_record_end(lexer))) return false;
            lexer->result_symbol = NSC_RUN_PREFIX;
            return true;
        }
        if (!valid[SDLD_RUN_PREFIX] || !consume_literal(lexer, "SYSTEM") || lexer->lookahead != ',') return false;
        lexer->advance(lexer, false);
        if (!startup_next_operand(lexer) || !consume_literal(lexer, "RUNAME=.VSDLD") ||
            (!horizontal(lexer->lookahead) && lexer->lookahead != ',' && !at_record_end(lexer))) return false;
        lexer->result_symbol = SDLD_RUN_PREFIX;
        return true;
    }
    if ((valid[STARTUP_CONSOLE_PREFIX] || valid[STARTUP_MCA_PREFIX] || valid[STARTUP_DISK_PREFIX] ||
         valid[STARTUP_TAPE_PREFIX] || valid[STARTUP_PRINTER_PREFIX] || valid[STARTUP_CARD_IO_PREFIX] ||
         valid[STARTUP_NETWORK_PREFIX] || valid[STARTUP_LINK_ADAPTER_PREFIX]) &&
        (!strcmp(word, "IMU") || !strcmp(word, "IMX") || !strcmp(word, "IOM") ||
         !strcmp(word, "IOP") || !strcmp(word, "IOX"))) return startup_controller_profile_prefix(lexer, valid);
    if (valid[STARTUP_SYSOUT_PREFIX] && !strcmp(word, "SYSOUT") &&
        (horizontal(lexer->lookahead) || at_record_end(lexer))) {
        lexer->mark_end(lexer);
        lexer->result_symbol = STARTUP_SYSOUT_PREFIX;
        return true;
    }
    const bool mct = valid[STARTUP_MCT_PREFIX] && !strcmp(word, "MCT");
    const bool mpc = valid[STARTUP_MPC_PREFIX] && !strcmp(word, "MPC");
    const bool urp = valid[STARTUP_URP_PREFIX] && !strcmp(word, "URP");
    if ((mct || mpc || urp) && lexer->lookahead == '-') {
        lexer->advance(lexer, false);
        lexer->mark_end(lexer);
        if (!digit(lexer->lookahead)) return false;
        do { lexer->advance(lexer, false); } while (digit(lexer->lookahead));
        if (!horizontal(lexer->lookahead) && !at_record_end(lexer)) return false;
        lexer->result_symbol = mct ? STARTUP_MCT_PREFIX : (mpc ? STARTUP_MPC_PREFIX : STARTUP_URP_PREFIX);
        return true;
    }
    if (length && (lexer->lookahead == '.' || lexer->lookahead == ':')) {
        const bool period = lexer->lookahead == '.';
        if (period && length == 1 && word[0] == 'C') return false;
        const bool marker = period && length == 3 && word[0] == 'A' && digit(word[1]) && digit(word[2]);
        lexer->advance(lexer, false);
        if (!horizontal(lexer->lookahead) && !at_record_end(lexer)) return false;
        if (marker && valid[DECK_MARKER_PREFIX]) lexer->result_symbol = DECK_MARKER_PREFIX;
        else if (valid[BRANCH_LABEL_PREFIX]) lexer->result_symbol = BRANCH_LABEL_PREFIX;
        else return false;
        return true;
    }
    if (fixed_spacing && (valid[FIRMWARE_PREFIX] || valid[DATED_OBJECT_PREFIX] || valid[TIMED_OBJECT_PREFIX] ||
        valid[STARTUP_MPCB_OBJECT_PREFIX]) &&
        !strcmp(word, "OBJECT")) return object_prefix(lexer, valid, false);
    if (fixed_spacing && valid[TIMED_OBJECT_655_PREFIX] && !strcmp(word, "OBJECT5"))
        return object_prefix(lexer, valid, true);
    if (fixed_spacing && valid[IDENTIFIED_DKEND_PREFIX] && !strcmp(word, "DKEND") && identified_dkend_prefix(lexer)) {
        lexer->result_symbol = IDENTIFIED_DKEND_PREFIX;
        return true;
    }
    if ((valid[ACTIVITY_SELECT_PREFIX] || valid[DATA_SELECT_PREFIX] || valid[BSORT_SELECT_PREFIX] ||
         valid[B_COMPILE_SELECT_PREFIX] || valid[PASCAL_COMPILE_SELECT_PREFIX] ||
         valid[TOOLCHAIN_EXECUTE_PREFIX] || valid[C_LOAD_SELECT_PREFIX] || valid[C_COMPILE_SELECT_PREFIX] ||
         valid[TF_SELECT_PREFIX] || valid[TP8_SELECT_PREFIX] || valid[DCPY_SELECT_PREFIX]) &&
        !strcmp(word, "SELECT")) return selection_prefix(scanner, lexer, valid);
    if (valid[SETUP_COMMENT_PREFIX] && !strcmp(word, "COMMENT") && comment_precedes_selection(lexer)) {
        lexer->result_symbol = SETUP_COMMENT_PREFIX;
        return true;
    }
    if (valid[GMAP_RESOURCE_PREFIX] && !strcmp(word, "GMAP") &&
        (horizontal(lexer->lookahead) || at_record_end(lexer))) {
        lexer->mark_end(lexer);
        if (!gmap_resource_setup(lexer)) return false;
        lexer->result_symbol = GMAP_RESOURCE_PREFIX;
        return true;
    }
    if (valid[USE_RID_PREFIX] && !strcmp(word, "USE") && horizontal(lexer->lookahead)) {
        skip_horizontal(lexer);
        if (!consume_literal(lexer, "RID") || !horizontal(lexer->lookahead)) return false;
        lexer->mark_end(lexer);
        skip_horizontal(lexer);
        const int32_t initial = lexer->lookahead;
        if (initial <= 0 || initial > 127 || (!alphanumeric(initial) && !strchr("_.*#@&-$", initial)))
            return false;
        lexer->result_symbol = USE_RID_PREFIX;
        return true;
    }
    if ((valid[SDLD_BP_DATA_PREFIX] || valid[IDS_UTILITY_DATA_PREFIX] || valid[LODLIB_DATA_PREFIX] || valid[LKED_DATA_PREFIX] ||
         valid[COMMAND_CZ_DATA_PREFIX] || valid[LODL_DATA_PREFIX] || valid[TP8_IN_PREFIX] || valid[TP_LIB_IN_PREFIX] ||
         valid[DOT_U_INPUT_PREFIX] || valid[SCED_A_COPY_PREFIX] || valid[SCED_D_COPY_PREFIX] ||
         valid[FILEDIT_COPY_PREFIX]) &&
        !strcmp(word, "DATA") && horizontal(lexer->lookahead)) {
        lexer->mark_end(lexer);
        skip_horizontal(lexer);
        const int32_t designator = upper_ascii(lexer->lookahead);
        const bool lodlib_data = valid[LODLIB_DATA_PREFIX] && scanner &&
            scanner->implicit_tool == IMPLICIT_TOOL_LODLIB;
        const bool filedit = valid[FILEDIT_COPY_PREFIX] && (designator == '*' || designator == 'C' || designator == 'M');
        if (filedit || (valid[SCED_A_COPY_PREFIX] && designator == 'A') ||
            (valid[SCED_D_COPY_PREFIX] && designator == 'D')) {
            const char *code = filedit ? (designator == '*' ? "*C" : designator == 'C' ? "C*" : "M*") :
                (designator == 'A' ? "A*" : "D*");
            if (!consume_literal(lexer, code)) return false;
            if (lexer->lookahead != ',') return false;
            lexer->advance(lexer, false);
            skip_horizontal(lexer);
            if (lexer->lookahead == ',') lexer->advance(lexer, false);
            skip_horizontal(lexer);
            if (!consume_literal(lexer, "COPY") || (!horizontal(lexer->lookahead) && !at_record_end(lexer)))
                return false;
            lexer->result_symbol = filedit ? FILEDIT_COPY_PREFIX :
                (designator == 'A' ? SCED_A_COPY_PREFIX : SCED_D_COPY_PREFIX);
            return true;
        }
        if (valid[DOT_U_INPUT_PREFIX] && lexer->lookahead == '.') {
            if (!consume_literal(lexer, ".U") || (!horizontal(lexer->lookahead) && !at_record_end(lexer))) return false;
            lexer->result_symbol = DOT_U_INPUT_PREFIX;
            return true;
        }
        if (valid[TP_LIB_IN_PREFIX] && scanner && scanner->implicit_tool == IMPLICIT_TOOL_TP_LIB &&
            upper_ascii(lexer->lookahead) == 'I') {
            if (!consume_literal(lexer, "IN")) return false;
            skip_horizontal(lexer);
            if (!at_record_end(lexer)) return false;
            lexer->result_symbol = TP_LIB_IN_PREFIX;
            return true;
        }
        if (valid[TP8_IN_PREFIX] && scanner && scanner->tp8 != TP8_NONE &&
            !valid[IDS_UTILITY_DATA_PREFIX] && !lodlib_data &&
            upper_ascii(lexer->lookahead) == 'I') {
            if (!consume_literal(lexer, "IN")) return false;
            skip_horizontal(lexer);
            if (lexer->lookahead == '\r') lexer->advance(lexer, false);
            if (lexer->lookahead != '\n') return false;
            lexer->advance(lexer, false);
            skip_horizontal(lexer);
            if (!consume_literal(lexer, scanner->tp8 == TP8_ENABLE ? "ENABLE_WORKSTATION" : "INIT-TQ") ||
                (!horizontal(lexer->lookahead) && !at_record_end(lexer))) return false;
            scanner->tp8 = TP8_NONE;
            lexer->result_symbol = TP8_IN_PREFIX;
            return true;
        }
        const bool lodl_data = valid[LODL_DATA_PREFIX] && scanner && scanner->implicit_tool == IMPLICIT_TOOL_LODL;
        if ((valid[COMMAND_CZ_DATA_PREFIX] || lodl_data) && upper_ascii(lexer->lookahead) == 'C') {
            if (!consume_literal(lexer, "CZ")) return false;
            skip_horizontal(lexer);
            if (!at_record_end(lexer)) return false;
            lexer->result_symbol = lodl_data ? LODL_DATA_PREFIX : COMMAND_CZ_DATA_PREFIX;
            return true;
        }
        if (valid[SDLD_BP_DATA_PREFIX] && upper_ascii(lexer->lookahead) == 'B') {
            if (!consume_literal(lexer, "BP")) return false;
            for (unsigned i = 0; i < 2; ++i) {
                if (lexer->lookahead != ',') return false;
                lexer->advance(lexer, false);
                skip_horizontal(lexer);
            }
            if (!consume_literal(lexer, "COPY") ||
                (!horizontal(lexer->lookahead) && !at_record_end(lexer))) return false;
            lexer->result_symbol = SDLD_BP_DATA_PREFIX;
            return true;
        }
        if ((valid[IDS_UTILITY_DATA_PREFIX] || lodlib_data) && upper_ascii(lexer->lookahead) == 'I') {
            if (!consume_literal(lexer, "I*")) return false;
            skip_horizontal(lexer);
            if (!at_record_end(lexer)) return false;
            lexer->result_symbol = lodlib_data ? LODLIB_DATA_PREFIX : IDS_UTILITY_DATA_PREFIX;
            return true;
        }
        if (valid[LKED_DATA_PREFIX] && upper_ascii(lexer->lookahead) == 'N') {
            if (!consume_literal(lexer, "N*")) return false;
            skip_horizontal(lexer);
            if (!at_record_end(lexer)) return false;
            lexer->result_symbol = LKED_DATA_PREFIX;
            return true;
        }
    }
    return false;
}

static bool linkage_prefix(TSLexer *lexer, const bool *valid) {
    skip_horizontal(lexer);
    const char *word;
    enum TokenType type;
    switch (upper_ascii(lexer->lookahead)) {
        case 'C':
            if (!consume_literal(lexer, "CREATE_")) return false;
            if (upper_ascii(lexer->lookahead) == 'R') {
                word = "REFERENCE"; type = LKED_REFERENCE_PREFIX;
            } else {
                word = "HEAPS"; type = LKED_HEAPS_PREFIX;
            }
            break;
        case 'G':
            if (!consume_literal(lexer, "GENERATE_RU")) return false;
            if (upper_ascii(lexer->lookahead) == 'N') {
                word = "N_UNIT"; type = LKED_GENERATE_PREFIX;
            } else {
                word = ""; type = LKED_GENERATE_SHORT_PREFIX;
            }
            break;
        case 'I': word = "INCLUDE"; type = LKED_INCLUDE_PREFIX; break;
        case 'L': word = "LIBRARY"; type = LKED_LIBRARY_PREFIX; break;
        case 'R':
            if (!consume_literal(lexer, "RE")) return false;
            if (upper_ascii(lexer->lookahead) == 'N') {
                word = "NAME"; type = LKED_RENAME_PREFIX;
            } else {
                word = "PORT"; type = LKED_REPORT_PREFIX;
            }
            break;
        case 'S': word = "SOFTWARE_STACK_SEGMENT"; type = LKED_STACK_PREFIX; break;
        case 'V': word = "VISIBLE"; type = LKED_VISIBLE_PREFIX; break;
        default: return false;
    }
    if (!valid[type] || !consume_literal(lexer, word) ||
        (!horizontal(lexer->lookahead) && !at_record_end(lexer))) return false;
    lexer->mark_end(lexer);
    lexer->result_symbol = type;
    return true;
}

static bool tsyst_path_character(int32_t c) {
    return alphanumeric(c) || (c > 0 && c < 128 && strchr("_.#@*-", c));
}

static bool tsyst_entry_prefix(TSLexer *lexer, const bool *valid) {
    enum TokenType type = TSYST_FIRST_COMPONENT;
    if (horizontal(lexer->lookahead)) {
        if (!valid[TSYST_INDENT]) return false;
        skip_horizontal(lexer);
        lexer->mark_end(lexer);
        type = TSYST_INDENT;
    }
    if (lexer->lookahead == '/') {
        if (type != TSYST_INDENT) {
            if (!valid[TSYST_PATH_ROOT]) return false;
            type = TSYST_PATH_ROOT;
        }
        lexer->advance(lexer, false);
        if (type == TSYST_PATH_ROOT) lexer->mark_end(lexer);
    } else if (type == TSYST_FIRST_COMPONENT && !valid[type]) {
        return false;
    }
    if (!tsyst_path_character(lexer->lookahead)) return false;
    do lexer->advance(lexer, false); while (tsyst_path_character(lexer->lookahead));
    if (type == TSYST_FIRST_COMPONENT) lexer->mark_end(lexer);
    while (lexer->lookahead == '/') {
        lexer->advance(lexer, false);
        if (!tsyst_path_character(lexer->lookahead)) return false;
        do lexer->advance(lexer, false); while (tsyst_path_character(lexer->lookahead));
    }
    if (!horizontal(lexer->lookahead)) return false;
    skip_horizontal(lexer);
    if (!tsyst_path_character(lexer->lookahead) || lexer->lookahead == '*') return false;
    do lexer->advance(lexer, false);
    while (tsyst_path_character(lexer->lookahead) && lexer->lookahead != '*');
    skip_horizontal(lexer);
    if (!at_record_end(lexer)) return false;
    lexer->result_symbol = type;
    return true;
}

static bool vendor_column(TSLexer *lexer) { return lexer->get_column(lexer) < 72; }

static bool vendor_path_character(int32_t c, bool credential) {
    if (c <= 0 || horizontal(c) || c == '\r' || c == '\n') return false;
    if (c >= 128) return true;
    return !strchr(credential ? "/,:()" : "/,$:&()", c);
}

static bool vendor_member_character(int32_t c) {
    return alphanumeric(c) || (c > 0 && c < 128 && strchr("_#@.-", c));
}

static bool vendor_operand(TSLexer *lexer, const bool *valid) {
    if (!vendor_column(lexer)) {
        if (!valid[VENDOR_IGNORED_SUFFIX]) return false;
        while (!at_record_end(lexer)) lexer->advance(lexer, false);
        lexer->mark_end(lexer);
        lexer->result_symbol = VENDOR_IGNORED_SUFFIX;
        return true;
    }
    const int32_t first = lexer->lookahead;
    static const struct { int32_t glyph; enum TokenType kind; } delimiters[] = {
        {'/', VENDOR_DIVIDER}, {'$', VENDOR_DOLLAR}, {')', VENDOR_GLOBAL_CLOSE},
        {'.', VENDOR_DOT}, {',', VENDOR_COMMA}, {'*', SLFLIB_MEMBER_MASK},
    };
    for (unsigned i = 0; i < sizeof(delimiters) / sizeof(*delimiters); ++i) {
        if (first != delimiters[i].glyph || !valid[delimiters[i].kind]) continue;
        lexer->advance(lexer, false);
        lexer->mark_end(lexer);
        lexer->result_symbol = delimiters[i].kind;
        return true;
    }
    if (first == '&' && (valid[VENDOR_AMP] || valid[VENDOR_GLOBAL_OPEN])) {
        lexer->advance(lexer, false);
        if (valid[VENDOR_GLOBAL_OPEN] && lexer->lookahead == '(' && vendor_column(lexer)) {
            lexer->advance(lexer, false);
            lexer->result_symbol = VENDOR_GLOBAL_OPEN;
        } else if (valid[VENDOR_AMP]) lexer->result_symbol = VENDOR_AMP;
        else return false;
        lexer->mark_end(lexer);
        return true;
    }
    enum TokenType kind;
    if (valid[VENDOR_SPACE] && horizontal(first)) {
        do lexer->advance(lexer, false);
        while (horizontal(lexer->lookahead) && vendor_column(lexer));
        kind = VENDOR_SPACE;
    } else if (valid[VENDOR_PATH_NAME] && vendor_path_character(first, false)) {
        do lexer->advance(lexer, false);
        while (vendor_path_character(lexer->lookahead, false) && vendor_column(lexer));
        kind = VENDOR_PATH_NAME;
    } else if (valid[VENDOR_CREDENTIAL] && vendor_path_character(first, true)) {
        do lexer->advance(lexer, false);
        while (vendor_path_character(lexer->lookahead, true) && vendor_column(lexer));
        kind = VENDOR_CREDENTIAL;
    } else if (valid[VENDOR_IDENTIFIER] && letter(first)) {
        do lexer->advance(lexer, false);
        while ((alphanumeric(lexer->lookahead) || lexer->lookahead == '_') && vendor_column(lexer));
        kind = VENDOR_IDENTIFIER;
    } else if (valid[VENDOR_FILE_CODE] || valid[VENDOR_SIX_DIGITS]) {
        const bool file = valid[VENDOR_FILE_CODE];
        for (unsigned i = 0; i < (file ? 2u : 6u); ++i) {
            const int32_t c = lexer->lookahead;
            if (!(file ? alphanumeric(c) || c == '*' : digit(c)) || !vendor_column(lexer)) return false;
            lexer->advance(lexer, false);
        }
        kind = file ? VENDOR_FILE_CODE : VENDOR_SIX_DIGITS;
    } else if (valid[SLFLIB_IGNORED_MEMBER_TAIL] && (vendor_member_character(first) || first == '*')) {
        do lexer->advance(lexer, false);
        while ((vendor_member_character(lexer->lookahead) || lexer->lookahead == '*') && vendor_column(lexer));
        kind = SLFLIB_IGNORED_MEMBER_TAIL;
    } else if (valid[SLFLIB_GROUP_ID]) {
        unsigned len = 0;
        while (len < 8 && (alphanumeric(lexer->lookahead) ||
               (lexer->lookahead > 0 && lexer->lookahead < 128 && strchr("_.-", lexer->lookahead))) &&
               vendor_column(lexer)) {
            lexer->advance(lexer, false);
            len++;
        }
        if (!len) return false;
        kind = SLFLIB_GROUP_ID;
    } else {
        char word[16];
        unsigned len = 0;
        while (vendor_member_character(lexer->lookahead) && vendor_column(lexer)) {
            if (len < sizeof(word) - 1) word[len] = (char)upper_ascii(lexer->lookahead);
            len++;
            lexer->advance(lexer, false);
        }
        if (!len) return false;
        if (len < sizeof(word)) {
            word[len] = '\0';
            if (len >= 2 && valid[SLFLIB_NAME_ORDER] && !strncmp("-NAME", word, len)) kind = SLFLIB_NAME_ORDER;
            else if (len >= 2 && valid[SLFLIB_DATE_ORDER] && !strncmp("-DATE", word, len)) kind = SLFLIB_DATE_ORDER;
            else if (len >= 2 && valid[SLFLIB_LOCATION_ORDER] && !strncmp("-LOCATION", word, len))
                kind = SLFLIB_LOCATION_ORDER;
            else if (valid[SLFLIB_TPLIB_FORMAT] && !strcmp(word, "TPLIB")) kind = SLFLIB_TPLIB_FORMAT;
            else if (valid[SLFLIB_TP8LIB_FORMAT] && !strcmp(word, "TP8LIB")) kind = SLFLIB_TP8LIB_FORMAT;
            else if (valid[ARUED_NEWEST] && !strcmp(word, "NEWEST")) kind = ARUED_NEWEST;
            else if (valid[ARUED_DATE_ORDER] && !strcmp(word, "-DATE")) kind = ARUED_DATE_ORDER;
            else if (valid[SLFLIB_MEMBER_NAME]) kind = SLFLIB_MEMBER_NAME;
            else return false;
        } else if (valid[SLFLIB_MEMBER_NAME]) kind = SLFLIB_MEMBER_NAME;
        else return false;
    }
    lexer->mark_end(lexer);
    lexer->result_symbol = kind;
    return true;
}

static bool library_data_verb(TSLexer *lexer, const bool *valid, enum ImplicitTool tool) {
    const bool bounded = (tool == IMPLICIT_TOOL_ARUED && valid[ARUED_GATE_VERB]) ||
                         (tool == IMPLICIT_TOOL_SLFLIB && valid[SLFLIB_GATE_VERB]);
    while (horizontal(lexer->lookahead) && (!bounded || vendor_column(lexer))) lexer->advance(lexer, false);
    if (bounded && !vendor_column(lexer)) {
        if (!valid[VENDOR_MARGIN_PADDING] || at_record_end(lexer)) return false;
        lexer->mark_end(lexer);
        lexer->result_symbol = VENDOR_MARGIN_PADDING;
        return true;
    }
    char word[11];
    unsigned length = 0;
    while (alphanumeric(lexer->lookahead) && (!bounded || vendor_column(lexer))) {
        if (length == sizeof(word) - 1) return false;
        word[length++] = (char)upper_ascii(lexer->lookahead);
        lexer->advance(lexer, false);
    }
    const bool margin = bounded && !vendor_column(lexer);
    if (!margin && lexer->lookahead != '.' && !horizontal(lexer->lookahead) && !at_record_end(lexer)) return false;
    word[length] = '\0';
    static const struct { const char *name; enum TokenType token; } verbs[] = {
        {"INSERT", TP_LIB_INSERT_VERB}, {"INITIALIZE", TP_LIB_INITIALIZE_VERB}, {"LIST", TP_LIB_LIST_VERB},
        {"GET", LODLIB_GET_VERB}, {"UPDATE", LODLIB_UPDATE_VERB}, {"TABLE", LODLIB_TABLE_VERB},
        {"PATCH", LODLIB_PATCH_VERB}, {"PEND", LODLIB_PEND_VERB},
        {"FILNAM", LODLIB_FILNAM_VERB}, {"HEAD", LODLIB_HEAD_VERB},
        {"FILE", DOT_U_FILE_VERB},
        {"TABLE", SL_UPD_TABLE_VERB}, {"LODL", LODL_VERB},
        {"GATE", ARUED_GATE_VERB}, {"PRIMARY", ARUED_PRIMARY_VERB},
        {"SECONDARY", ARUED_SECONDARY_VERB}, {"TABLE", ARUED_TABLE_VERB},
        {"GATE", SLFLIB_GATE_VERB}, {"GROUP", SLFLIB_GROUP_VERB},
        {"PRIMARY", SLFLIB_PRIMARY_VERB}, {"SECONDARY", SLFLIB_SECONDARY_VERB},
        {"CLEAR", SLFLIB_CLEAR_VERB}, {"APPEND", SLFLIB_APPEND_VERB},
        {"DELETE", SLFLIB_DELETE_VERB}, {"REPLACE", SLFLIB_REPLACE_VERB},
        {"GET", SLFLIB_GET_VERB}, {"GETFS", SLFLIB_GETFS_VERB}, {"SEARCH", SLFLIB_SEARCH_VERB},
        {"UPDATE", SLFLIB_UPDATE_VERB}, {"TABLE", SLFLIB_TABLE_VERB}, {"STAMP", SLFLIB_STAMP_VERB},
    };
    for (unsigned i = 0; i < sizeof(verbs) / sizeof(*verbs); ++i) {
        if (!valid[verbs[i].token] || strcmp(word, verbs[i].name)) continue;
        if (verbs[i].token >= LODLIB_GET_VERB && verbs[i].token <= LODLIB_HEAD_VERB &&
            tool != IMPLICIT_TOOL_LODLIB) continue;
        if (verbs[i].token >= LODLIB_PATCH_VERB && verbs[i].token <= LODLIB_HEAD_VERB &&
            !horizontal(lexer->lookahead) && !at_record_end(lexer))
            continue;
        if (verbs[i].token == SL_UPD_TABLE_VERB && (valid[DATA_RECORD] || tool != IMPLICIT_TOOL_SL_UPD)) continue;
        if (verbs[i].token >= ARUED_GATE_VERB && verbs[i].token <= ARUED_TABLE_VERB &&
            (tool != IMPLICIT_TOOL_ARUED || (!margin && lexer->lookahead == '.'))) continue;
        if (verbs[i].token >= SLFLIB_GATE_VERB && verbs[i].token <= SLFLIB_STAMP_VERB &&
            (tool != IMPLICIT_TOOL_SLFLIB || (!margin && lexer->lookahead == '.'))) continue;
        lexer->mark_end(lexer);
        if (verbs[i].token == DOT_U_FILE_VERB) {
            if (!horizontal(lexer->lookahead)) return false;
            skip_horizontal(lexer);
            if (!consume_literal(lexer, "FC/")) return false;
        }
        lexer->result_symbol = verbs[i].token;
        return true;
    }
    return false;
}

static bool utl2_prefix(TSLexer *lexer, const bool *valid) {
    enum TokenType type;
    const char *word;
    if (upper_ascii(lexer->lookahead) == 'P') {
        type = UTL2_PROC_PREFIX;
        word = "PROC";
    } else {
        if (!consume_literal(lexer, "F")) return false;
        const bool definition = upper_ascii(lexer->lookahead) == 'D';
        type = definition ? UTL2_FDEF_PREFIX : UTL2_FOPT_PREFIX;
        word = definition ? "DEF" : "OPT";
    }
    if (!valid[type] || !consume_literal(lexer, word) ||
        !horizontal(lexer->lookahead)) return false;
    lexer->mark_end(lexer);
    lexer->result_symbol = type;
    return true;
}

static bool file_disposition(int32_t character) {
    character = upper_ascii(character);
    return character == 'R' || character == 'S' || character == 'P';
}

static bool file_assignment(TSLexer *lexer, const bool *valid) {
    const int32_t first = lexer->lookahead;
    if (!alphanumeric(first)) return false;
    lexer->advance(lexer, false);
    const int32_t second = lexer->lookahead;
    if (!alphanumeric(second)) return false;
    lexer->advance(lexer, false);
    enum TokenType type;
    if (digit(second)) {
        type = FILE_EXTENDED_UNIT;
        if (!valid[type]) return false;
        const bool extended_number = digit(lexer->lookahead);
        if (extended_number) {
            if (!digit(first) && (second - '0') * 10 + lexer->lookahead - '0' > 62) return false;
            lexer->advance(lexer, false);
        }
        lexer->mark_end(lexer);
        unsigned suffix = 0;
        while (suffix < 2 && file_disposition(lexer->lookahead)) {
            lexer->advance(lexer, false);
            ++suffix;
        }
        if (!extended_number && suffix != 2) return false;
    } else {
        type = valid[PERIPHERAL_RESERVED_DEVICE] ? PERIPHERAL_RESERVED_DEVICE : FILE_RESERVED_DEVICE;
        if (!valid[type] || first == '0' || !alphanumeric(lexer->lookahead)) return false;
        lexer->advance(lexer, false);
        lexer->mark_end(lexer);
        for (unsigned i = 0; i < 2; ++i) {
            const int32_t suffix = upper_ascii(lexer->lookahead);
            if (!file_disposition(suffix) &&
                !(type == PERIPHERAL_RESERVED_DEVICE && (suffix == 'D' || suffix == 'C'))) break;
            lexer->advance(lexer, false);
        }
    }
    if (lexer->lookahead != ',' && !horizontal(lexer->lookahead) && !at_record_end(lexer)) return false;
    lexer->result_symbol = type;
    return true;
}

static bool operand_boundary(TSLexer *lexer) {
    return horizontal(lexer->lookahead) || at_record_end(lexer) || lexer->lookahead == ',';
}

static bool toolchain_catalog(TSLexer *lexer, const bool *valid) {
    bool pascal = upper_ascii(lexer->lookahead) == 'P';
    enum TokenType kind = pascal ? PASCAL_TOOLCHAIN_CATALOG : B_TOOLCHAIN_CATALOG;
    if (!valid[kind] || !consume_literal(lexer, pascal ? "PASCAL" : "B")) return false;
    lexer->mark_end(lexer);
    if (!consume_literal(lexer, "/")) return false;
    const char *stage = upper_ascii(lexer->lookahead) == 'C' ? "COMPILE" : "EXECUTE";
    if (!consume_literal(lexer, stage) || !operand_boundary(lexer)) return false;
    lexer->result_symbol = kind;
    return true;
}

static bool c_toolchain_root(TSLexer *lexer, const bool *valid) {
    lexer->advance(lexer, false);
    lexer->mark_end(lexer);
    enum TokenType kind;
    if (upper_ascii(lexer->lookahead) == 'S') {
        kind = C_TOOLCHAIN_PROFILE_AMPERSAND;
        if (!valid[kind] || !consume_literal(lexer, "SYSTEM/PROFILE.PROD/")) return false;
        if (!consume_literal(lexer, upper_ascii(lexer->lookahead) == 'N' ? "NSC" : "SSC")) return false;
    } else {
        if (!consume_literal(lexer, "CL00RP/JCL/")) return false;
        switch (upper_ascii(lexer->lookahead)) {
            case 'C':
                kind = C_TOOLCHAIN_COMPILE_AMPERSAND;
                if (!valid[kind] || !consume_literal(lexer, "COMPILE")) return false;
                break;
            case 'B':
            case 'T': {
                kind = C_TOOLCHAIN_LOAD_AMPERSAND;
                const char *stage = upper_ascii(lexer->lookahead) == 'B' ? "BATCHLOAD" : "TSSLOAD";
                if (!valid[kind] || !consume_literal(lexer, stage)) return false;
                break;
            }
            default: return false;
        }
    }
    if (!operand_boundary(lexer)) return false;
    lexer->result_symbol = kind;
    return true;
}

static bool c_batch_command_line(TSLexer *lexer, const bool *valid) {
    if (lexer->lookahead == '\r') lexer->advance(lexer, true);
    if (lexer->lookahead != '\n') return false;
    lexer->advance(lexer, true);
    if (lexer->lookahead == '$' ||
        (lexer->lookahead == '*' && consume_literal(lexer, "***EOF") && operand_boundary(lexer)))
        return false;
    bool has_content = lexer->get_column(lexer) != 0;
    skip_horizontal(lexer);
    if (valid[SSC_DIRECT_VERB] && upper_ascii(lexer->lookahead) == 'C') {
        lexer->advance(lexer, false);
        has_content = true;
        if (horizontal(lexer->lookahead) || at_record_end(lexer)) {
            lexer->mark_end(lexer);
            lexer->result_symbol = SSC_DIRECT_VERB;
            return true;
        }
    }
    while (!at_record_end(lexer)) {
        has_content |= !horizontal(lexer->lookahead);
        lexer->advance(lexer, false);
    }
    if (!has_content || !valid[C_BATCH_COMMAND_LINE]) return false;
    lexer->mark_end(lexer);
    lexer->result_symbol = C_BATCH_COMMAND_LINE;
    return true;
}

static bool fred_report_prefix(TSLexer *lexer, enum TokenType kind) {
    // Only claim the simple documented write form; richer editor syntax stays raw.
    lexer->advance(lexer, false);
    lexer->mark_end(lexer);
    if (lexer->lookahead != '3' && lexer->lookahead != '7') return false;
    lexer->advance(lexer, false);
    if (lexer->lookahead == ' ') {
        lexer->advance(lexer, false);
        while (alphanumeric(lexer->lookahead) ||
               (lexer->lookahead > 0 && lexer->lookahead < 128 && strchr("_.$#*@/-", lexer->lookahead)))
            lexer->advance(lexer, false);
    }
    skip_horizontal(lexer);
    if (!at_record_end(lexer)) return false;
    lexer->result_symbol = kind;
    return true;
}

static bool mail_subject(TSLexer *lexer) {
    const int32_t delimiter = lexer->lookahead;
    lexer->advance(lexer, false);
    while (!lexer->eof(lexer)) {
        const int32_t c = lexer->lookahead;
        lexer->advance(lexer, false);
        if (c == '\n' && lexer->lookahead == '$') return false;
        if (c == delimiter) {
            if (lexer->lookahead == delimiter) {
                lexer->advance(lexer, false);
                continue;
            }
            lexer->mark_end(lexer);
            lexer->result_symbol = MAIL_QUOTED_SUBJECT;
            return true;
        }
    }
    return false;
}

static bool mail_record_prefix(TSLexer *lexer, const bool *valid) {
    skip_horizontal(lexer);
    const int32_t c = upper_ascii(lexer->lookahead);
    if (c == 'M' && valid[MAIL_VERB]) {
        if (!consume_literal(lexer, "MAIL") ||
            (!horizontal(lexer->lookahead) && !at_record_end(lexer))) return false;
        lexer->mark_end(lexer);
        lexer->result_symbol = MAIL_VERB;
        return true;
    }
    if (c == '*' && valid[MAIL_I_PRINT_VERB]) {
        lexer->advance(lexer, false);
        if (lexer->lookahead == '*' && valid[MEDIA_EOF_CARD] &&
            consume_literal(lexer, "**EOF") && operand_boundary(lexer)) {
            lexer->mark_end(lexer);
            lexer->result_symbol = MEDIA_EOF_CARD;
            return true;
        }
        if (!consume_literal(lexer, "P")) return false;
        for (const char *suffix = "RINT"; *suffix; ++suffix)
            if (upper_ascii(lexer->lookahead) == *suffix) lexer->advance(lexer, false);
        if (!horizontal(lexer->lookahead) && !at_record_end(lexer)) return false;
        lexer->mark_end(lexer);
        lexer->result_symbol = MAIL_I_PRINT_VERB;
        return true;
    }
    if (c != 'T' || (!valid[MAIL_INLINE_TO_VERB] && !valid[MAIL_REDIRECTED_TO_VERB]) ||
        !consume_literal(lexer, "TO") ||
        (!horizontal(lexer->lookahead) && !at_record_end(lexer))) return false;
    lexer->mark_end(lexer);
    enum TokenType kind = MAIL_INLINE_TO_VERB;
    int32_t quote = 0;
    bool operand_start = false;
    while (!lexer->eof(lexer)) {
        if (at_record_end(lexer)) {
            if (!quote || !valid[MAIL_INLINE_TO_VERB] || !valid[MAIL_REDIRECTED_TO_VERB]) break;
            if (lexer->lookahead == '\r') lexer->advance(lexer, false);
            if (lexer->lookahead != '\n') break;
            lexer->advance(lexer, false);
            if (lexer->lookahead == '$') break;
            continue;
        }
        const int32_t current = lexer->lookahead;
        lexer->advance(lexer, false);
        if (!quote && operand_start && current == '<' && consume_literal(lexer, "FC*")) {
            kind = MAIL_REDIRECTED_TO_VERB;
            break;
        }
        if (current == '\'' || current == '"') {
            if (!quote) quote = current;
            else if (quote == current) quote = 0;
        }
        operand_start = horizontal(current);
    }
    if (!valid[kind]) return false;
    lexer->result_symbol = kind;
    return true;
}

bool tree_sitter_jcl_gcos8_external_scanner_scan(void *p, TSLexer *lexer, const bool *valid) {
    if (valid[PLAIN_RECORD] && valid[DATA_RECORD] && valid[COPY_RECORD]) return false;
    Scanner *const scanner = p;
    if (scanner && (scanner->implicit_tool == IMPLICIT_TOOL_ARUED ||
                    scanner->implicit_tool == IMPLICIT_TOOL_SLFLIB) && !at_record_end(lexer)) {
        for (enum TokenType kind = VENDOR_SPACE; kind <= ARUED_DATE_ORDER; ++kind) {
            if (kind == VENDOR_MARGIN_PADDING || !valid[kind]) continue;
            return vendor_operand(lexer, valid);
        }
    }
    const int32_t lead = upper_ascii(lexer->lookahead);
    // A PRMFL may be the resource immediately following a SELECT in the same activity.
    if (valid[SLFLIB_UNBIND_CODE] && scanner && scanner->implicit_tool == IMPLICIT_TOOL_SLFLIB && lead == '*') {
        if (!consume_literal(lexer, "**") || (lexer->lookahead != ',' && lexer->lookahead != '/'))
            return false;
        lexer->mark_end(lexer);
        if (slflib_binding_target(lexer)) return false;
        scanner->implicit_tool = IMPLICIT_TOOL_LODLIB;
        lexer->result_symbol = SLFLIB_UNBIND_CODE;
        return true;
    }
    static const struct { const char *name; enum TokenType token; enum ImplicitTool tool; } implicit_tools[] = {
        {"ARUED", ARUED_PROGRAM_NAME, IMPLICIT_TOOL_ARUED},
        {"SL-UPD", SL_UPD_PROGRAM_NAME, IMPLICIT_TOOL_SL_UPD},
        {"TSYST", TSYST_PROGRAM_NAME, IMPLICIT_TOOL_TSYST},
        {"TP-LIB", TP_LIB_PROGRAM_NAME, IMPLICIT_TOOL_TP_LIB},
        {"LODL", LODL_PROGRAM_NAME, IMPLICIT_TOOL_LODL},
    };
    if ((lead == 'A' && valid[ARUED_PROGRAM_NAME]) || (lead == 'S' && valid[SL_UPD_PROGRAM_NAME]) ||
        (lead == 'T' && (valid[TSYST_PROGRAM_NAME] || valid[TP_LIB_PROGRAM_NAME])) ||
        (lead == 'L' && valid[LODL_PROGRAM_NAME])) {
        char word[8];
        unsigned len = 0;
        while (alphanumeric(lexer->lookahead) || lexer->lookahead == '-') {
            if (len == sizeof(word) - 1) return false;
            word[len++] = (char)upper_ascii(lexer->lookahead);
            lexer->advance(lexer, false);
        }
        if (!(horizontal(lexer->lookahead) || lexer->lookahead == ',' || at_record_end(lexer))) return false;
        word[len] = '\0';
        for (unsigned i = 0; i < sizeof(implicit_tools) / sizeof(*implicit_tools); ++i) {
            const enum TokenType token = implicit_tools[i].token;
            if (!valid[token] || strcmp(word, implicit_tools[i].name)) continue;
            if (scanner) scanner->implicit_tool = implicit_tools[i].tool;
            lexer->mark_end(lexer);
            lexer->result_symbol = token;
            return true;
        }
        return false;
    }
    if (valid[MAIL_QUOTED_SUBJECT] && (lexer->lookahead == '\'' || lexer->lookahead == '"'))
        return mail_subject(lexer);
    if (valid[NSC_CONTINUATION] && lexer->lookahead == '\\') {
        lexer->advance(lexer, false);
        skip_horizontal(lexer);
        if (lexer->lookahead == '\r') lexer->advance(lexer, false);
        if (lexer->lookahead != '\n') return false;
        lexer->advance(lexer, false);
        skip_horizontal(lexer);
        lexer->mark_end(lexer);
        if (lexer->lookahead == '$' || at_record_end(lexer)) return false;
        if (lexer->lookahead == '*' && consume_literal(lexer, "***EOF") && operand_boundary(lexer)) return false;
        lexer->result_symbol = NSC_CONTINUATION;
        return true;
    }
    if ((valid[STARTUP_MASK_COMMENT] || valid[STARTUP_MASK_PADDING]) &&
        lexer->get_column(lexer) == 24 && lexer->lookahead == ' ') {
        lexer->advance(lexer, true);
        bool content = false;
        while (lexer->get_column(lexer) < 72 && !at_record_end(lexer)) {
            content = content || !horizontal(lexer->lookahead);
            lexer->advance(lexer, false);
        }
        if (content && valid[STARTUP_MASK_COMMENT]) {
            lexer->result_symbol = STARTUP_MASK_COMMENT;
            return true;
        }
        if (!at_record_end(lexer) && valid[STARTUP_MASK_PADDING]) {
            lexer->result_symbol = STARTUP_MASK_PADDING;
            return true;
        }
        return false;
    }
    if (valid[STARTUP_DUMP_RANGE_UNIT] && upper_ascii(lexer->lookahead) == 'L') {
        lexer->advance(lexer, false);
        if (upper_ascii(lexer->lookahead) == 'L') lexer->advance(lexer, false);
        if (!consume_literal(lexer, "INK") || (lexer->lookahead != '-' && lexer->lookahead != '/')) return false;
        lexer->mark_end(lexer);
        lexer->advance(lexer, false);
        if (!digit(lexer->lookahead)) return false;
        lexer->result_symbol = STARTUP_DUMP_RANGE_UNIT;
        return true;
    }
    if (valid[SDLD_FIXED_PADDING] && lexer->lookahead == ' ' && lexer->get_column(lexer) < 72) {
        do lexer->advance(lexer, false);
        while (lexer->lookahead == ' ' && lexer->get_column(lexer) < 72);
        lexer->result_symbol = SDLD_FIXED_PADDING;
        return true;
    }
    if (valid[SDLD_FIXED_COMMENT] && lexer->get_column(lexer) < 72 && !at_record_end(lexer)) {
        do lexer->advance(lexer, false);
        while (lexer->get_column(lexer) < 72 && !at_record_end(lexer));
        if (lexer->get_column(lexer) != 72) return false;
        lexer->result_symbol = SDLD_FIXED_COMMENT;
        return true;
    }
    if (valid[SDLD_FIXED_DOMAIN] && lexer->lookahead == '.') {
        if (!sdld_fixed_domain(lexer)) return false;
        lexer->result_symbol = SDLD_FIXED_DOMAIN;
        return true;
    }
    if (valid[STARTUP_MPC_CONTINUATION_COMMENT] && horizontal(lexer->lookahead)) {
        if (!startup_mpc_continuation_comment(lexer)) return false;
        lexer->result_symbol = STARTUP_MPC_CONTINUATION_COMMENT;
        return true;
    }
    if (valid[STARTUP_FILCREA_DEVICE] && alphanumeric(lexer->lookahead) && lexer->lookahead != '0') {
        lexer->advance(lexer, false);
        if (!letter(lexer->lookahead)) return false;
        lexer->advance(lexer, false);
        if (!alphanumeric(lexer->lookahead)) return false;
        lexer->advance(lexer, false);
        if (lexer->lookahead != ',') return false;
        lexer->result_symbol = STARTUP_FILCREA_DEVICE;
        return true;
    }
    if (valid[STARTUP_UNIT_OPTION_COMMA] && lexer->lookahead == ',') {
        if (!startup_comma_next_operand(lexer) || consume_literal(lexer, "UNIT-")) return false;
        lexer->result_symbol = STARTUP_UNIT_OPTION_COMMA;
        return true;
    }
    if (valid[STARTUP_TAPE_LEADING_DENSITY] && letter(lexer->lookahead)) {
        if (!startup_tape_leading_density(lexer)) return false;
        lexer->result_symbol = STARTUP_TAPE_LEADING_DENSITY;
        return true;
    }
    if (valid[STARTUP_PATCH_WORD] && octal_digit(lexer->lookahead)) {
        unsigned start = lexer->get_column(lexer), length = 0;
        do {
            lexer->advance(lexer, false);
            ++length;
        } while (octal_digit(lexer->lookahead) && length < 12);
        if (start + length > 31 || digit(lexer->lookahead)) return false;
        lexer->result_symbol = STARTUP_PATCH_WORD;
        return true;
    }
    if (valid[STARTUP_PATCH_PADDING] && lexer->lookahead == ' ' &&
        lexer->get_column(lexer) < 31) {
        do lexer->advance(lexer, false);
        while (lexer->get_column(lexer) < 31 && lexer->lookahead == ' ');
        if (lexer->get_column(lexer) != 31 || at_record_end(lexer)) return false;
        lexer->result_symbol = STARTUP_PATCH_PADDING;
        return true;
    }
    if (valid[STARTUP_PATCH_COMMENT] && lexer->get_column(lexer) == 31 && !at_record_end(lexer)) {
        do lexer->advance(lexer, false);
        while (lexer->get_column(lexer) < 72 && !at_record_end(lexer));
        lexer->result_symbol = STARTUP_PATCH_COMMENT;
        return true;
    }
    if (valid[STARTUP_DEFECT_MONTH] && digit(lexer->lookahead)) {
        if (!consume_columns(lexer, 2, digit)) return false;
        lexer->mark_end(lexer);
        if (!consume_columns(lexer, 4, digit) ||
            (lexer->lookahead != ',' && !horizontal(lexer->lookahead) && !at_record_end(lexer))) return false;
        lexer->result_symbol = STARTUP_DEFECT_MONTH;
        return true;
    }
    if (lexer->lookahead == ',' && (valid[STARTUP_SAVE_DUMP_COMMA] || valid[STARTUP_USER_DUMP_COMMA]))
        return startup_dump_comma(lexer, valid);
    if (lexer->lookahead == ',' &&
        (valid[STARTUP_MPC_CONTROLLER_COMMA] || valid[STARTUP_MPC_CHANNEL_COMMA] || valid[STARTUP_MPC_PORT_COMMA]))
        return startup_mpc_comma(lexer, valid);
    if (valid[STARTUP_NUMERIC_OPERAND_COMMA] && lexer->lookahead == ',') {
        if (!startup_comma_next_operand(lexer) || !digit(lexer->lookahead)) return false;
        lexer->result_symbol = STARTUP_NUMERIC_OPERAND_COMMA;
        return true;
    }
    (void)p;
    if (valid[DOT_U_DATA_CODE] && lexer->lookahead == '.') {
        if (!consume_literal(lexer, ".U") || (!horizontal(lexer->lookahead) && !at_record_end(lexer)))
            return false;
        lexer->result_symbol = DOT_U_DATA_CODE;
        return true;
    }
    if (valid[FILE_LINK_COUNT] && lexer->lookahead >= '0' && lexer->lookahead <= '9') {
        do lexer->advance(lexer, false);
        while (lexer->lookahead >= '0' && lexer->lookahead <= '9');
        lexer->mark_end(lexer);
        int32_t suffix = upper_ascii(lexer->lookahead);
        if (suffix != 'L' && suffix != 'R') return false;
        lexer->advance(lexer, false);
        if (!operand_boundary(lexer)) return false;
        lexer->result_symbol = FILE_LINK_COUNT;
        return true;
    }
    if ((valid[B_TOOLCHAIN_CATALOG] || valid[PASCAL_TOOLCHAIN_CATALOG]) &&
        (upper_ascii(lexer->lookahead) == 'B' || upper_ascii(lexer->lookahead) == 'P'))
        return toolchain_catalog(lexer, valid);
    if (lexer->lookahead == '&' && (valid[C_TOOLCHAIN_COMPILE_AMPERSAND] ||
        valid[C_TOOLCHAIN_LOAD_AMPERSAND] || valid[C_TOOLCHAIN_PROFILE_AMPERSAND]))
        return c_toolchain_root(lexer, valid);
    if ((valid[C_BATCH_COMMAND_LINE] || valid[SSC_DIRECT_VERB]) &&
        (lexer->lookahead == '\r' || lexer->lookahead == '\n'))
        return c_batch_command_line(lexer, valid);
    if (valid[BSORT_DECK_PATH] && upper_ascii(lexer->lookahead) == 'U') {
        if (!bsort_deck_target(lexer)) return false;
        lexer->mark_end(lexer);
        lexer->result_symbol = BSORT_DECK_PATH;
        return true;
    }
    if ((valid[BSORT_COMMAND_START] || (valid[TF_VERB] && lexer->get_column(lexer) != 0)) &&
        (lexer->lookahead == '\r' || lexer->lookahead == '\n')) {
        if (lexer->lookahead == '\r') lexer->advance(lexer, true);
        if (lexer->lookahead != '\n') return false;
        lexer->advance(lexer, true);
        skip_horizontal(lexer);
        const enum TokenType kind = upper_ascii(lexer->lookahead) == 'T' ? TF_VERB : BSORT_COMMAND_START;
        if (!valid[kind] || !consume_literal(lexer, kind == TF_VERB ? "TF" : "BSORT") ||
            (!horizontal(lexer->lookahead) && !at_record_end(lexer))) return false;
        lexer->mark_end(lexer);
        lexer->result_symbol = kind;
        return true;
    }
    if (valid[TF_DIVERSION_KEY] && upper_ascii(lexer->lookahead) == 'D') {
        lexer->advance(lexer, false);
        for (const char *suffix = "IVERSION"; *suffix; ++suffix)
            if (upper_ascii(lexer->lookahead) == *suffix) lexer->advance(lexer, false);
        lexer->mark_end(lexer);
        if (lexer->lookahead >= '1' && lexer->lookahead <= '9') lexer->advance(lexer, false);
        if (lexer->lookahead != '=') return false;
        lexer->result_symbol = TF_DIVERSION_KEY;
        return true;
    }
    if ((valid[BATCH_FC_PREFIX] || valid[BATCH_LIST_FC_PREFIX]) && upper_ascii(lexer->lookahead) == 'F') {
        if (!consume_literal(lexer, "FC*")) return false;
        lexer->mark_end(lexer);
        for (unsigned i = 0; i < 2; i++) {
            if (!alphanumeric(lexer->lookahead) && lexer->lookahead != '*') return false;
            lexer->advance(lexer, false);
        }
        if (!horizontal(lexer->lookahead) && lexer->lookahead != '>' && !at_record_end(lexer) &&
            !(valid[BATCH_LIST_FC_PREFIX] && lexer->lookahead == ',')) return false;
        lexer->result_symbol = valid[BATCH_LIST_FC_PREFIX] ? BATCH_LIST_FC_PREFIX : BATCH_FC_PREFIX;
        return true;
    }
    // A comma after ESCAPE= is a value only if it cannot start the next option.
    if (valid[PASCAL_ESCAPE_COMMA] && lexer->lookahead == ',') {
        lexer->advance(lexer, false);
        lexer->mark_end(lexer);
        skip_horizontal(lexer);
        if (lexer->lookahead == '\r') lexer->advance(lexer, false);
        if (lexer->lookahead == '\n') {
            lexer->advance(lexer, false);
            if (lexer->lookahead == '$') {
                lexer->advance(lexer, false);
                if (horizontal(lexer->lookahead)) {
                    skip_horizontal(lexer);
                    if (consume_literal(lexer, "ETC") && horizontal(lexer->lookahead)) return false;
                }
            }
        } else if (!lexer->eof(lexer) && lexer->lookahead != ',') {
            return false;
        }
        lexer->result_symbol = PASCAL_ESCAPE_COMMA;
        return true;
    }
    if (lexer->eof(lexer)) {
        if (!valid[END_OF_INPUT]) return false;
        lexer->result_symbol = END_OF_INPUT;
        return true;
    }
    if (valid[ALTER_IDENTIFICATION]) {
        if (!alter_identification(lexer)) return false;
        lexer->result_symbol = ALTER_IDENTIFICATION;
        return true;
    }
    if (valid[FILE_EXTENDED_UNIT] || valid[FILE_RESERVED_DEVICE] || valid[PERIPHERAL_RESERVED_DEVICE])
        return file_assignment(lexer, valid);
    if (valid[OPERATOR_CHANNEL]) {
        if (lexer->lookahead < '1' || lexer->lookahead > '4') return false;
        lexer->advance(lexer, false);
        if (lexer->lookahead != ',') return false;
        lexer->result_symbol = OPERATOR_CHANNEL;
        return true;
    }
    if (valid[SRCLIB_EXTRACT_MEMBER]) {
        if (!srclib_extract_member(lexer)) return false;
        lexer->result_symbol = SRCLIB_EXTRACT_MEMBER;
        return true;
    }
    if (valid[SRCLIB_LINE_END]) {
        if (!srclib_tail(lexer)) return false;
        if (lexer->lookahead == '\r') lexer->advance(lexer, false);
        if (lexer->lookahead == '\n') lexer->advance(lexer, false);
        lexer->mark_end(lexer);
        lexer->result_symbol = SRCLIB_LINE_END;
        return true;
    }
    const int32_t initial = upper_ascii(lexer->lookahead);
    if ((valid[PRMFL_SEQ] && initial == 'S') || (valid[PRMFL_RANDOM] && initial == 'R')) {
        const bool sequential = initial == 'S';
        if (!consume_literal(lexer, sequential ? "SEQ" : "RANDOM") || lexer->lookahead != ',')
            return false;
        lexer->mark_end(lexer);
        lexer->result_symbol = sequential ? PRMFL_SEQ : PRMFL_RANDOM;
        return true;
    }
    if ((valid[FILSYS_SEQUENTIAL_MODE] && initial == 'S') ||
        (valid[FILSYS_RANDOM_MODE] && initial == 'R')) {
        const bool sequential = initial == 'S';
        if (!consume_literal(lexer, sequential ? "SEQ" : "RAND") || lexer->lookahead != '/') return false;
        lexer->mark_end(lexer);
        lexer->result_symbol = sequential ? FILSYS_SEQUENTIAL_MODE : FILSYS_RANDOM_MODE;
        return true;
    }
    if (valid[DCPY_OBJECT_MEMBER] && upper_ascii(lexer->lookahead) == 'D') {
        if (!dcpy_object_member(lexer)) return false;
        lexer->result_symbol = DCPY_OBJECT_MEMBER;
        return true;
    }
    if (valid[RUED_SELECT_ROOT] && initial == 'C') {
        if (!consume_literal(lexer, "CMDLIB")) return false;
        lexer->mark_end(lexer);
        if (!consume_literal(lexer, "/SLFLIB/JCL/RUED.JCL") ||
            !(horizontal(lexer->lookahead) || lexer->lookahead == ',' || at_record_end(lexer))) return false;
        lexer->result_symbol = RUED_SELECT_ROOT;
        return true;
    }
    if (lexer->get_column(lexer) != 0) {
        if (scanner && scanner->implicit_tool == IMPLICIT_TOOL_TSYST &&
            !valid[PLAIN_RECORD] && !valid[DATA_RECORD] && !valid[COPY_RECORD] &&
            (valid[TSYST_PATH_ROOT] || valid[TSYST_FIRST_COMPONENT]))
            return tsyst_entry_prefix(lexer, valid);
        return false;
    }
    const int32_t first = lexer->lookahead;
    if ((valid[STARTUP_MASK_ADDRESS] || valid[STARTUP_CONSOLE_MASK_ADDRESS]) &&
        digit(first) && !valid[COPY_RECORD] && !valid[DATA_RECORD] && !valid[PLAIN_RECORD] &&
        !valid[EXTEDIT_ADDRESS] && !valid[STARTUP_PATCHABLE_OBJECT_RECORD])
        return startup_mask_address(lexer, valid);
    if (valid[SDLD_PATCH_ADDRESS] && digit(first)) {
        bool recognized_opcode = false;
        if (!startup_patch_prefix(lexer, &recognized_opcode, true)) return false;
        lexer->result_symbol = SDLD_PATCH_ADDRESS;
        return true;
    }
    if (valid[SDLD_DOMAIN_REMARK_PREFIX] && first == '-') {
        if (!consume_literal(lexer, "-- ")) return false;
        lexer->mark_end(lexer);
        while (lexer->get_column(lexer) < 72 && !at_record_end(lexer))
            lexer->advance(lexer, false);
        if (!sdld_fixed_domain(lexer)) return false;
        lexer->result_symbol = SDLD_DOMAIN_REMARK_PREFIX;
        return true;
    }
    if (valid[STARTUP_PATCHABLE_OBJECT_RECORD] ||
        (valid[STARTUP_PATCH_ADDRESS] && !valid[COPY_RECORD] && !valid[DATA_RECORD] && digit(first))) {
        bool recognized_opcode = false;
        if (digit(first) && startup_patch_prefix(lexer, &recognized_opcode, false) && valid[STARTUP_PATCH_ADDRESS]) {
            lexer->result_symbol = STARTUP_PATCH_ADDRESS;
            return true;
        }
        if (!valid[STARTUP_PATCHABLE_OBJECT_RECORD] || recognized_opcode || first == '$') return false;
        if (first == '*' && consume_literal(lexer, "***EOF") &&
            (horizontal(lexer->lookahead) || at_record_end(lexer))) return false;
        while (!lexer->eof(lexer) && lexer->lookahead != '\n') lexer->advance(lexer, false);
        if (lexer->lookahead == '\n') lexer->advance(lexer, false);
        lexer->mark_end(lexer);
        lexer->result_symbol = STARTUP_PATCHABLE_OBJECT_RECORD;
        return true;
    }
    if (valid[STARTUP_DTFILE_RECORD]) {
        if (first == '$') {
            lexer->advance(lexer, false);
            if (horizontal(lexer->lookahead)) {
                skip_horizontal(lexer);
                if (consume_literal(lexer, "ENDTF") &&
                    (horizontal(lexer->lookahead) || at_record_end(lexer))) return false;
            }
        }
        while (!lexer->eof(lexer) && lexer->lookahead != '\n') lexer->advance(lexer, false);
        if (lexer->lookahead == '\n') lexer->advance(lexer, false);
        lexer->mark_end(lexer);
        lexer->result_symbol = STARTUP_DTFILE_RECORD;
        return true;
    }
    if (valid[EXTEDIT_ADDRESS] && !valid[COPY_RECORD] && !valid[DATA_RECORD] &&
        octal_digit(first) && extedit_address(lexer)) {
        lexer->result_symbol = EXTEDIT_ADDRESS;
        return true;
    }
    if (!valid[COPY_RECORD] && first == '$' && (valid[FIRMWARE_PREFIX] || valid[ACTIVITY_SELECT_PREFIX] ||
        valid[STARTUP_MCT_PREFIX] || valid[STARTUP_MPC_PREFIX] || valid[STARTUP_URP_PREFIX] || valid[STARTUP_SYSOUT_PREFIX] ||
        valid[STARTUP_CONSOLE_PREFIX] || valid[STARTUP_MCA_PREFIX] || valid[STARTUP_DISK_PREFIX] || valid[STARTUP_TAPE_PREFIX] ||
        valid[STARTUP_PRINTER_PREFIX] || valid[STARTUP_CARD_IO_PREFIX] || valid[STARTUP_NETWORK_PREFIX] ||
        valid[STARTUP_LINK_ADAPTER_PREFIX] || valid[SDLD_RUN_PREFIX] || valid[SDLD_BP_DATA_PREFIX] ||
        valid[STARTUP_DUMP_PREFIX] || valid[USERID_PREAMBLE_PREFIX] || valid[NSC_RUN_PREFIX] || valid[COMMAND_CZ_DATA_PREFIX] ||
        valid[DATA_SELECT_PREFIX] || valid[BSORT_SELECT_PREFIX] ||
        valid[B_COMPILE_SELECT_PREFIX] || valid[PASCAL_COMPILE_SELECT_PREFIX] ||
        valid[TOOLCHAIN_EXECUTE_PREFIX] || valid[C_LOAD_SELECT_PREFIX] || valid[C_COMPILE_SELECT_PREFIX] ||
        valid[TF_SELECT_PREFIX] || valid[TP8_SELECT_PREFIX] || valid[DCPY_SELECT_PREFIX] ||
        valid[GMAP_RESOURCE_PREFIX] ||
        valid[TP8_IN_PREFIX] || valid[TP_LIB_IN_PREFIX] ||
        valid[DOT_U_INPUT_PREFIX] || valid[SCED_A_COPY_PREFIX] || valid[SCED_D_COPY_PREFIX] ||
        valid[FILEDIT_COPY_PREFIX] || valid[LODLIB_PREFIX] || valid[SLFLIB_BINDING_PREFIX] || valid[LODLIB_DATA_PREFIX] ||
        valid[LODL_DATA_PREFIX] ||
        valid[DATED_OBJECT_PREFIX] || valid[IDENTIFIED_DKEND_PREFIX] || valid[BRANCH_LABEL_PREFIX] ||
        valid[DECK_MARKER_PREFIX] || valid[TIMED_OBJECT_PREFIX] || valid[STARTUP_MPCB_OBJECT_PREFIX] ||
        valid[TIMED_OBJECT_655_PREFIX] || valid[LKED_DATA_PREFIX] ||
        valid[SETUP_COMMENT_PREFIX] || valid[IDS_UTILITY_DATA_PREFIX] ||
        valid[USE_RID_PREFIX])) return scan_card_prefix(p, lexer, valid);
    if (first != '$' && !valid[COPY_RECORD] && !valid[DATA_RECORD] &&
        (valid[SRCLIB_CLEAR] || valid[SRCLIB_TABLE] || valid[SRCLIB_LIST] || valid[SRCLIB_DELETE] ||
         valid[SRCLIB_APPEND] || valid[SRCLIB_EXTRACT] || valid[SRCLIB_MODIFY] || valid[SRCLIB_ALTER] ||
         valid[SRCLIB_END] || valid[SRCLIB_SOURCE_RECORD])) {
        if (srclib_prefix(lexer, valid)) return true;
        if (valid[SRCLIB_SOURCE_RECORD]) {
            while (!lexer->eof(lexer) && lexer->lookahead != '\n') lexer->advance(lexer, false);
            if (lexer->lookahead == '\n') lexer->advance(lexer, false);
            lexer->mark_end(lexer);
            lexer->result_symbol = SRCLIB_SOURCE_RECORD;
            return true;
        }
    }
    if (valid[STARTUP_EOF_PREFIX] && !valid[COPY_RECORD] && first == '*') {
        if (consume_literal(lexer, "***EOF") &&
            (horizontal(lexer->lookahead) || at_record_end(lexer))) {
            lexer->mark_end(lexer);
            lexer->result_symbol = STARTUP_EOF_PREFIX;
            return true;
        }
    }
    if (!valid[STARTUP_EOF_PREFIX] && !valid[COPY_RECORD] && !valid[DATA_RECORD] &&
        first == '*' && valid[UTL2_COMMENT_PREFIX]) {
        lexer->advance(lexer, false);
        lexer->mark_end(lexer);
        if (valid[MEDIA_EOF_CARD] && consume_literal(lexer, "**EOF")) {
            skip_horizontal(lexer);
            if (at_record_end(lexer)) {
                lexer->mark_end(lexer);
                lexer->result_symbol = MEDIA_EOF_CARD;
                return true;
            }
        }
        lexer->result_symbol = UTL2_COMMENT_PREFIX;
        return true;
    }
    if (valid[DATA_RECORD] && !valid[COPY_RECORD] && first != '$' &&
        (valid[MAIL_VERB] || valid[MAIL_INLINE_TO_VERB] || valid[MAIL_REDIRECTED_TO_VERB] || valid[MAIL_I_PRINT_VERB]) &&
        mail_record_prefix(lexer, valid)) return true;
    if (!valid[STARTUP_EOF_PREFIX] && valid[MEDIA_EOF_CARD] && !valid[COPY_RECORD] &&
        first == '*' && media_eof_card(lexer)) {
        lexer->result_symbol = MEDIA_EOF_CARD;
        return true;
    }
    if (valid[BMC_FILES_PREFIX] && !valid[COPY_RECORD] && !valid[DATA_RECORD] &&
        upper_ascii(first) == 'F' && bmc_files_prefix(lexer)) {
        lexer->result_symbol = BMC_FILES_PREFIX;
        return true;
    }
    if (!valid[COPY_RECORD] && !valid[DATA_RECORD] && first != '$') {
        if (valid[UTILITY_PROC_LABEL] || valid[UTILITY_PROC_SET] || valid[UTILITY_PROC_MOVE] ||
            valid[UTILITY_PROC_PRINT] || valid[UTILITY_PROC_IF] || valid[UTILITY_PROC_READ] ||
            valid[UTILITY_PROC_WRITE]) {
            if (utility_procedure_prefix(lexer, valid)) return true;
        } else if ((valid[UTILITY_READ_PREFIX] || valid[UTILITY_WRITE_PREFIX] || valid[UTILITY_FILE_PREFIX] ||
                    valid[UTILITY_DUMP_PREFIX] || valid[UTILITY_ILOAD_PREFIX] || valid[UTILITY_REWIND_PREFIX] ||
                    valid[UTILITY_PROC_PREFIX]) && utility_prefix(lexer, valid)) return true;
    }
    if (scanner && scanner->implicit_tool == IMPLICIT_TOOL_TSYST &&
        !valid[COPY_RECORD] && !valid[DATA_RECORD] && !valid[LKED_ASCII_RECORD] &&
        first != '$' && first != '\n' && first != '\r' &&
        (valid[TSYST_INDENT] || valid[TSYST_PATH_ROOT] || valid[TSYST_FIRST_COMPONENT])) {
        if (tsyst_entry_prefix(lexer, valid)) return true;
        if (!valid[PLAIN_RECORD]) return false;
        lexer->result_symbol = PLAIN_RECORD;
        goto record_end;
    }
    if (!valid[PLAIN_RECORD] && !valid[DATA_RECORD] && !valid[COPY_RECORD] && !valid[LKED_ASCII_RECORD]) return false;
    if (valid[COPY_RECORD]) {
        enum TokenType record = COPY_RECORD;
        if (copy_control(lexer, valid, &record)) return false;
        if (record != COPY_RECORD) {
            lexer->result_symbol = record;
            return true;
        }
        lexer->result_symbol = COPY_RECORD;
    } else {
        if (first == '$') return false;
        const enum ImplicitTool tool = scanner ? scanner->implicit_tool : IMPLICIT_TOOL_NONE;
        if (tool == IMPLICIT_TOOL_SLFLIB && valid[PLAIN_RECORD] && !valid[DATA_RECORD] &&
            valid[SLFLIB_GATE_VERB] &&
            (horizontal(first) || (initial > 0 && initial < 128 && strchr("ACDGPRSTU", initial)))) {
            if (library_data_verb(lexer, valid, tool)) return true;
            lexer->result_symbol = PLAIN_RECORD;
            goto record_end;
        }
        if (tool == IMPLICIT_TOOL_ARUED && valid[PLAIN_RECORD] && !valid[DATA_RECORD] &&
            (valid[ARUED_GATE_VERB] || valid[ARUED_PRIMARY_VERB] ||
             valid[ARUED_SECONDARY_VERB] || valid[ARUED_TABLE_VERB]) &&
            (horizontal(first) || (initial > 0 && initial < 128 && strchr("GPST", initial)))) {
            if (library_data_verb(lexer, valid, tool)) return true;
            lexer->result_symbol = PLAIN_RECORD;
            goto record_end;
        }
        const bool lodlib_candidates = valid[LODLIB_PATCH_VERB] || valid[LODLIB_PEND_VERB] ||
                                       valid[LODLIB_FILNAM_VERB] || valid[LODLIB_HEAD_VERB];
        if (((valid[DATA_RECORD] &&
              (valid[TP_LIB_INITIALIZE_VERB] || valid[TP_LIB_INSERT_VERB] || valid[TP_LIB_LIST_VERB] ||
               valid[LODLIB_GET_VERB] || valid[LODLIB_UPDATE_VERB] || valid[LODLIB_TABLE_VERB] ||
               lodlib_candidates ||
               valid[DOT_U_FILE_VERB] || valid[LODL_VERB])) ||
             (valid[PLAIN_RECORD] && !valid[DATA_RECORD] && valid[SL_UPD_TABLE_VERB])) &&
            (horizontal(first) || (lodlib_candidates && (initial == 'H' || initial == 'P')) ||
             (initial >= 'A' && initial <= 'Z' && strchr("FGILTU", initial))) &&
            library_data_verb(lexer, valid, tool)) return true;
        const enum TokenType fred_verb = valid[DATA_RECORD] ? FRED_DATA_VERB : FRED_VERB;
        const enum TokenType fred_report = valid[DATA_RECORD] ? FRED_DATA_REPORT_PREFIX : FRED_REPORT_PREFIX;
        if ((valid[fred_verb] || valid[fred_report]) &&
            (horizontal(first) || upper_ascii(first) == 'F' || upper_ascii(first) == 'W')) {
            skip_horizontal(lexer);
            if (valid[fred_report] && upper_ascii(lexer->lookahead) == 'W') {
                if (fred_report_prefix(lexer, fred_report)) return true;
            } else if (valid[fred_verb] && consume_literal(lexer, "FRED") &&
                       (horizontal(lexer->lookahead) || at_record_end(lexer))) {
                lexer->mark_end(lexer);
                lexer->result_symbol = fred_verb;
                return true;
            }
        }
        if ((valid[NSC_VERB] || valid[LEDIT_VERB] || valid[SSC_VERB] || valid[TF_VERB]) &&
            (horizontal(first) || upper_ascii(first) == 'N' || upper_ascii(first) == 'L' ||
             upper_ascii(first) == 'C' || upper_ascii(first) == 'T')) {
            skip_horizontal(lexer);
            const int32_t verb_initial = upper_ascii(lexer->lookahead);
            enum TokenType kind = verb_initial == 'L' ? LEDIT_VERB : verb_initial == 'C' ? SSC_VERB :
                verb_initial == 'T' ? TF_VERB : NSC_VERB;
            const char *verb = kind == LEDIT_VERB ? "LEDIT" : kind == SSC_VERB ? "C" : kind == TF_VERB ? "TF" : "NSC";
            if (valid[kind] && consume_literal(lexer, verb) &&
                (horizontal(lexer->lookahead) || at_record_end(lexer))) {
                lexer->mark_end(lexer);
                lexer->result_symbol = kind;
                return true;
            }
        }
        if (valid[IDS2_DBACS_PREFIX] && !valid[DATA_RECORD] &&
            (horizontal(first) || upper_ascii(first) == 'D')) {
            skip_horizontal(lexer);
            if (consume_literal(lexer, "DBACS") && horizontal(lexer->lookahead)) {
                lexer->mark_end(lexer);
                skip_horizontal(lexer);
                const char *verb = upper_ascii(lexer->lookahead) == 'T' ? "TRANS" : "VALID";
                if (consume_literal(lexer, verb) &&
                    (horizontal(lexer->lookahead) || at_record_end(lexer))) {
                    lexer->result_symbol = IDS2_DBACS_PREFIX;
                    return true;
                }
            }
        }
        if (valid[Q2UTIL_INITIAL_PREFIX] && valid[DATA_RECORD] &&
            (horizontal(first) || upper_ascii(first) == 'I')) {
            skip_horizontal(lexer);
            if (consume_literal(lexer, "IDS2") && horizontal(lexer->lookahead)) {
                lexer->mark_end(lexer);
                skip_horizontal(lexer);
                if (consume_literal(lexer, "INITIAL") &&
                    (horizontal(lexer->lookahead) || at_record_end(lexer))) {
                    lexer->result_symbol = Q2UTIL_INITIAL_PREFIX;
                    return true;
                }
            }
        }
        if (valid[QUTJ_SYSTEM_PREFIX] && !valid[DATA_RECORD] && first == ' ') {
            if (consume_columns(lexer, 7, blank) && consume_literal(lexer, "SYSTEM")) {
                lexer->mark_end(lexer);
                skip_horizontal(lexer);
                if (at_record_end(lexer)) {
                    lexer->result_symbol = QUTJ_SYSTEM_PREFIX;
                    return true;
                }
            }
        }
        if (valid[QUTP_RANGE_PREFIX] && first == ' ') {
            unsigned spaces = 0;
            while (lexer->lookahead == ' ') { ++spaces; lexer->advance(lexer, false); }
            if (spaces == 7 && consume_literal(lexer, "ETC")) {
                unsigned padding = 0;
                while (lexer->lookahead == ' ') { ++padding; lexer->advance(lexer, false); }
                if (padding == 5 && (upper_ascii(lexer->lookahead) == 'A' || upper_ascii(lexer->lookahead) == 'B')) {
                    lexer->mark_end(lexer);
                    lexer->result_symbol = QUTP_RANGE_PREFIX;
                    return true;
                }
            }
        }
        const bool direct_initial = valid[QUTI_DIRECT_INITIAL_PREFIX] && !valid[DATA_RECORD];
        const bool direct_header = valid[QUTI_DIRECT_HEADER_PREFIX] && !valid[DATA_RECORD];
        const bool direct_qutp = valid[QUTP_DIRECT_SELECT_PREFIX] && !valid[DATA_RECORD];
        if ((valid[IDS_CREATE_PREFIX] || valid[QUTU_INIT_PREFIX] || valid[QUTU_PRINT_PREFIX] ||
             valid[QUTU_WRITE_PREFIX] || valid[QUTD_DUMP_PREFIX] || valid[QUTD_PRINT_PREFIX] ||
             valid[QUTD_COMBINED_PREFIX] || valid[QUTD_EOR_PREFIX] || valid[QUTI_INITIAL_PREFIX] ||
             valid[QUTI_HEADER_PREFIX] || direct_initial || direct_header || valid[QUTL_OPTION_PREFIX] ||
             valid[QUTP_SELECT_PREFIX] || direct_qutp || valid[QUTC_OPTION_PREFIX]) &&
            upper_ascii(first) == 'I' && consume_literal(lexer, "IDS") &&
            horizontal(lexer->lookahead)) {
            skip_horizontal(lexer);
            lexer->mark_end(lexer);
            enum TokenType type;
            const char *operation = NULL;
            switch (upper_ascii(lexer->lookahead)) {
                case 'C': if (valid[IDS_CREATE_PREFIX]) { type = IDS_CREATE_PREFIX; operation = "CREATE"; } break;
                case 'I':
                    if (valid[QUTU_INIT_PREFIX]) { type = QUTU_INIT_PREFIX; operation = "INIT"; }
                    else if (valid[QUTI_INITIAL_PREFIX]) { type = QUTI_INITIAL_PREFIX; operation = "INITIAL"; }
                    else if (direct_initial) { type = QUTI_DIRECT_INITIAL_PREFIX; operation = "INITIAL"; }
                    break;
                case 'H':
                    if (valid[QUTI_HEADER_PREFIX]) { type = QUTI_HEADER_PREFIX; operation = "HEADER"; }
                    else if (direct_header) { type = QUTI_DIRECT_HEADER_PREFIX; operation = "HEADER"; }
                    break;
                case 'D':
                    if (valid[QUTD_DUMP_PREFIX] || valid[QUTD_COMBINED_PREFIX]) {
                        lexer->advance(lexer, false);
                        if (valid[QUTD_DUMP_PREFIX] && upper_ascii(lexer->lookahead) == 'U') { type = QUTD_DUMP_PREFIX; operation = "UMP"; }
                        if (valid[QUTD_COMBINED_PREFIX] && upper_ascii(lexer->lookahead) == 'P') { type = QUTD_COMBINED_PREFIX; operation = "PRINT"; }
                    }
                    break;
                case 'P':
                    if (valid[QUTU_PRINT_PREFIX]) { type = QUTU_PRINT_PREFIX; operation = "PRINT"; }
                    else if (valid[QUTD_PRINT_PREFIX] || valid[QUTD_COMBINED_PREFIX]) {
                        lexer->advance(lexer, false);
                        if (valid[QUTD_PRINT_PREFIX] && upper_ascii(lexer->lookahead) == 'R') { type = QUTD_PRINT_PREFIX; operation = "RINT"; }
                        if (valid[QUTD_COMBINED_PREFIX] && upper_ascii(lexer->lookahead) == 'D') { type = QUTD_COMBINED_PREFIX; operation = "DUMP"; }
                    }
                    break;
                case 'E': if (valid[QUTD_EOR_PREFIX]) { type = QUTD_EOR_PREFIX; operation = "EOR"; } break;
                case 'O':
                    if (valid[QUTL_OPTION_PREFIX]) { type = QUTL_OPTION_PREFIX; operation = "OPTION"; }
                    else if (valid[QUTC_OPTION_PREFIX]) { type = QUTC_OPTION_PREFIX; operation = "OPTION"; }
                    break;
                case 'S':
                    if (valid[QUTP_SELECT_PREFIX]) { type = QUTP_SELECT_PREFIX; operation = "SELECT"; }
                    else if (direct_qutp) { type = QUTP_DIRECT_SELECT_PREFIX; operation = "SELECT"; }
                    break;
                case 'W': if (valid[QUTU_WRITE_PREFIX]) { type = QUTU_WRITE_PREFIX; operation = "WRITE"; } break;
            }
            if (operation && consume_literal(lexer, operation) &&
                (horizontal(lexer->lookahead) || at_record_end(lexer))) {
                if (type != QUTD_COMBINED_PREFIX) lexer->mark_end(lexer);
                lexer->result_symbol = type;
                return true;
            }
        }
        if (!valid[DATA_RECORD] && !valid[LKED_ASCII_RECORD] && (first == '\n' || first == '\r')) return false;
        if (!valid[DATA_RECORD] && (valid[PSM_SORT] || valid[PSM_INPUT] || valid[PSM_OUTPUT] ||
            valid[PSM_FIELD] || valid[PSM_SEQ]) && psm_prefix(lexer, valid)) return true;
        if (!valid[DATA_RECORD] && (valid[FILSYS_CPOS_PREFIX] || valid[FILSYS_RENAME_PREFIX] ||
            valid[FILSYS_USERID_PREFIX] || valid[FILSYS_RESTORE_PREFIX] ||
            valid[FILSYS_CREATE_PREFIX] || valid[FILSYS_LIST_PREFIX] || valid[FILSYS_CLIST_PREFIX] ||
            valid[FILSYS_SAVEMAST_PREFIX] || valid[FILSYS_RESTOREMAST_PREFIX] || valid[FILSYS_FPURGE_PREFIX] ||
            valid[FILSYS_MASTER_PREFIX] || valid[FILSYS_CATALOG_PREFIX] || valid[FILSYS_MODIFY_PREFIX] ||
            valid[FILSYS_IGNORE_PREFIX] || valid[FILSYS_FC_PREFIX] ||
            valid[FILSYS_CC_PREFIX] || valid[FILSYS_CF_PREFIX]) &&
            filsys_prefix(lexer, valid)) return true;
        if (!valid[DATA_RECORD] && (valid[LKED_GENERATE_PREFIX] || valid[LKED_INCLUDE_PREFIX] || valid[LKED_LIBRARY_PREFIX] ||
             valid[LKED_REFERENCE_PREFIX] || valid[LKED_HEAPS_PREFIX] || valid[LKED_STACK_PREFIX] ||
             valid[LKED_REPORT_PREFIX] || valid[LKED_GENERATE_SHORT_PREFIX] || valid[LKED_RENAME_PREFIX] ||
             valid[LKED_VISIBLE_PREFIX]) &&
            linkage_prefix(lexer, valid)) return true;
        if (!valid[DATA_RECORD] && (upper_ascii(first) == 'F' || upper_ascii(first) == 'P') &&
            (valid[UTL2_FDEF_PREFIX] || valid[UTL2_FOPT_PREFIX] || valid[UTL2_PROC_PREFIX]) &&
            utl2_prefix(lexer, valid)) return true;
        lexer->result_symbol = valid[DATA_RECORD] ? DATA_RECORD :
            (valid[LKED_ASCII_RECORD] ? LKED_ASCII_RECORD : PLAIN_RECORD);
    }
record_end:
    while (!lexer->eof(lexer) && lexer->lookahead != '\n') lexer->advance(lexer, false);
    if (lexer->lookahead == '\n') lexer->advance(lexer, false);
    lexer->mark_end(lexer);
    return true;
}
