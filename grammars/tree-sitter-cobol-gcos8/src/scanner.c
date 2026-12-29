#include <tree_sitter/parser.h>
#include <string.h>
#include <wctype.h>

enum TokenType {
    WHITE_SPACES,
    LINE_PREFIX_COMMENT,
    LINE_SUFFIX_COMMENT,
    LINE_COMMENT,
    COMMENT_ENTRY,
    multiline_string,
    FIXED_FORMAT_INTEGER_VALUE,
    FIXED_FORMAT_PERIOD,
    FIXED_FORMAT_PICTURE_X,
    FIXED_FORMAT_PICTURE_9,
    FIXED_FORMAT_PICTURE_EDIT,
    DATE_FORMAT_CLAUSE,
    GCOS_NUMERIC_CHARACTER_LITERAL,
    GCOS_EXPORT_TILDE_RECORDS,
    GCOS_EXPORT_STAR_NUMBER,
    GCOS_MIXED_CHARACTER_LITERAL,
    GCOS_REPORT_MARGIN_PERIOD,
    GCOS_NUMERIC_CONDITION_REFERENCE,
    GCOS_DIVIDER_RECORD,
    GCOS_CONTINUED_CHARACTER_LITERAL,
    GCOS_REPORT_IMPLICIT_BOUNDARY,
    GCOS_SELECTED_SOURCE,
    GCOS_ARCHIVE_AT_INDICATOR,
    GCOS_CONDITION_LEFT_MARGIN_VALUE,
    GCOS_CONDITION_LIST_INNER_PERIOD,
    GCOS_CONDITION_VALUE_BOUNDARY,
    GCOS_EXPORT_CONTROL_Z,
    GCOS_ARCHIVE_REVISION_TAG,
    GCOS_ARCHIVE_REVISION_BODY,
    GCOS_ARCHIVE_MARGIN_COMMENT,
    GCOS_ARCHIVE_STAR_SEQUENCE,
    GCOS_DISPLAY_BEFORE_PARAGRAPH,
    GCOS_SENTENCE_BEFORE_PARAGRAPH,
    GCOS_ORPHAN_DISPLAY_OPERANDS,
    GCOS_UNMARKED_IDENTIFICATION_BANNER,
    GCOS_IDENTIFICATION_BEFORE_PROGRAM_ID,
    GCOS_FOREIGN_UNTIL_RECORD,
    GCOS_FOREIGN_FIXED_RECORD,
    GCOS_UNHEADED_FRAGMENT_BOUNDARY,
    GCOS_EXIT_PERFORM_PHRASE,
    GCOS_RECOVERY_SENTINEL,
};

void *tree_sitter_cobol_gcos8_external_scanner_create() {
    return NULL;
}

static bool is_white_space(int c) {
    return iswspace(c) || c == ';' || c == ',';
}

static bool is_digit(int c) {
    return c >= '0' && c <= '9';
}

// Caller is positioned at the first digit and has marked a recovery point.
static bool scan_gcos_character_codes(TSLexer *lexer) {
    do {
        do {
            lexer->advance(lexer, false);
        } while(is_digit(lexer->lookahead) && lexer->get_column(lexer) < 72);
        if(lexer->lookahead == '"') {
            lexer->advance(lexer, false);
            if(lexer->lookahead == '"' && lexer->get_column(lexer) < 72) {
                lexer->advance(lexer, false);
                lexer->mark_end(lexer);
                return true;
            }
            return false;
        }
        while(lexer->lookahead == ' ' && lexer->get_column(lexer) < 72) {
            lexer->advance(lexer, false);
        }
        if(lexer->lookahead != ',' || lexer->get_column(lexer) >= 72) {
            return false;
        }
        lexer->advance(lexer, false);
        while(lexer->lookahead == ' ' && lexer->get_column(lexer) < 72) {
            lexer->advance(lexer, false);
        }
    } while(is_digit(lexer->lookahead) && lexer->get_column(lexer) < 72);
    return false;
}

static bool gcos_trailer_record_end(TSLexer *lexer) {
    while(lexer->lookahead == ' ' || lexer->lookahead == '\t') {
        lexer->advance(lexer, false);
    }
    if(lexer->lookahead == '\r') {
        lexer->advance(lexer, false);
    }
    if(lexer->lookahead == '\n') {
        lexer->advance(lexer, false);
        return true;
    }
    return lexer->eof(lexer);
}

static bool finish_gcos_eof_trailer(TSLexer *lexer, enum TokenType token) {
    while(lexer->lookahead == ' ' || lexer->lookahead == '\t' ||
          lexer->lookahead == '\r' || lexer->lookahead == '\n') {
        lexer->advance(lexer, false);
    }
    if(!lexer->eof(lexer)) {
        return false;
    }
    lexer->result_symbol = token;
    lexer->mark_end(lexer);
    return true;
}

static bool scan_gcos_tilde_trailer(TSLexer *lexer) {
    do {
        lexer->advance(lexer, false);
        if(!gcos_trailer_record_end(lexer)) {
            return false;
        }
    } while(lexer->lookahead == '~');
    return finish_gcos_eof_trailer(lexer, GCOS_EXPORT_TILDE_RECORDS);
}

static bool gcos_record_has_byte(TSLexer *lexer) {
    return !lexer->eof(lexer) && lexer->lookahead != '\r' && lexer->lookahead != '\n';
}

static bool scan_gcos_comment_text(TSLexer *lexer, enum TokenType token) {
    while(gcos_record_has_byte(lexer)) {
        lexer->advance(lexer, false);
    }
    lexer->result_symbol = token;
    lexer->mark_end(lexer);
    return true;
}

static bool scan_gcos_star_record(TSLexer *lexer, const bool *valid_symbols) {
    unsigned width = 1;
    unsigned leading_stars = 1;
    unsigned digits = 0;
    bool only_digits = true;
    bool trailing_space = false;
    bool only_space = true;
    bool space_between_stars = true;
    bool tag_chars = true;
    bool has_alnum = false;
    int last = '*';
    lexer->advance(lexer, false);

    while(width < 7 && gcos_record_has_byte(lexer)) {
        last = lexer->lookahead;
        bool alnum = is_digit(last) || (last >= 'A' && last <= 'Z') ||
            (last >= 'a' && last <= 'z');
        leading_stars += last == '*' && leading_stars == width;
        if(only_digits && !trailing_space && is_digit(last)) {
            digits++;
        } else if(last == ' ' || last == '\t') {
            trailing_space = true;
        } else {
            only_digits = false;
        }
        only_space = only_space && (last == ' ' || last == '\t');
        if(width < 6 && last != ' ' && last != '\t') {
            space_between_stars = false;
        }
        tag_chars = tag_chars && (alnum || last == '-' || last == '*');
        has_alnum = has_alnum || alnum;
        width++;
        lexer->advance(lexer, false);
    }

    if(valid_symbols[GCOS_ARCHIVE_REVISION_TAG] && width == 7 && last == '*' &&
       tag_chars && has_alnum) {
        lexer->result_symbol = GCOS_ARCHIVE_REVISION_TAG;
        lexer->mark_end(lexer);
        return true;
    }
    if(valid_symbols[GCOS_EXPORT_STAR_NUMBER] && digits && only_digits) {
        while(!trailing_space && is_digit(lexer->lookahead)) {
            lexer->advance(lexer, false);
        }
        return gcos_trailer_record_end(lexer) && finish_gcos_eof_trailer(lexer, GCOS_EXPORT_STAR_NUMBER);
    }
    if(only_space) {
        lexer->mark_end(lexer);
        while(lexer->lookahead == ' ' || lexer->lookahead == '\t') {
            lexer->advance(lexer, false);
        }
        if(!gcos_record_has_byte(lexer)) {
            if(!valid_symbols[GCOS_DIVIDER_RECORD] || !gcos_trailer_record_end(lexer)) {
                return false;
            }
            lexer->result_symbol = GCOS_DIVIDER_RECORD;
            lexer->mark_end(lexer);
            return true;
        }
        if(valid_symbols[GCOS_ARCHIVE_STAR_SEQUENCE] && width == 7) {
            lexer->result_symbol = GCOS_ARCHIVE_STAR_SEQUENCE;
            return true;
        }
    }
    if(valid_symbols[GCOS_ARCHIVE_MARGIN_COMMENT] &&
       (leading_stars >= 6 || (width == 7 && last == '*' && space_between_stars))) {
        return scan_gcos_comment_text(lexer, GCOS_ARCHIVE_MARGIN_COMMENT);
    }
    return false;
}

static bool is_ascii_alpha(int c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

static bool scan_gcos_numeric_condition_reference(TSLexer *lexer) {
    lexer->advance(lexer, false);
    if(lexer->lookahead != '8') return false;
    lexer->advance(lexer, false);
    if(lexer->lookahead != '-') return false;
    lexer->advance(lexer, false);
    if(!is_digit(lexer->lookahead)) return false;
    while(is_digit(lexer->lookahead) && lexer->get_column(lexer) < 72) {
        lexer->advance(lexer, false);
    }
    if(is_digit(lexer->lookahead) || is_ascii_alpha(lexer->lookahead) || lexer->lookahead == '-') {
        return false;
    }
    lexer->mark_end(lexer);
    while(lexer->lookahead == ' ' || lexer->lookahead == '\t' ||
          lexer->lookahead == '\r' || lexer->lookahead == '\n') {
        lexer->advance(lexer, false);
    }
    // A relational/arithmetic suffix belongs to the ordinary subtraction grammar.
    if(lexer->lookahead && strchr("<>=+-*/^(", lexer->lookahead)) return false;
    char next[8] = {0};
    unsigned n = 0;
    while(is_ascii_alpha(lexer->lookahead) && n < sizeof(next)-1) {
        int c = lexer->lookahead;
        next[n++] = (char)(c >= 'A' && c <= 'Z' ? c + ('a'-'A') : c);
        lexer->advance(lexer, false);
    }
    if(!is_ascii_alpha(lexer->lookahead) &&
       (!strcmp(next,"is") || !strcmp(next,"not") || !strcmp(next,"greater") ||
        !strcmp(next,"less") || !strcmp(next,"equal"))) {
        return false;
    }
    lexer->result_symbol = GCOS_NUMERIC_CONDITION_REFERENCE;
    return true;
}

static bool is_date_format_space(int c) {
    return c == ' ' || c == '\t';
}

static bool is_date_format_char(int c) {
    return is_ascii_alpha(c) || is_digit(c) || c == '-';
}

static bool is_data_clause_delimiter(int c) {
    return c == 0 || c == '\n' || c == '\r' || c == ' ' || c == '\t' ||
           c == ';' || c == '.';
}

static bool char_equals_case_insensitive(int c, char expected_lower) {
    return c == expected_lower || c == expected_lower - ('a' - 'A');
}

static bool scan_case_insensitive_word(TSLexer *lexer, const char *word) {
    for(int i = 0; word[i] != 0; i++) {
        if(!char_equals_case_insensitive(lexer->lookahead, word[i])) {
            return false;
        }
        lexer->advance(lexer, false);
    }
    return true;
}

static bool is_picture_count_start(int c) {
    return c == '(';
}

static bool is_picture_9_unit_char(int c) {
    return c == '9' || c == 'p' || c == 'P';
}

static bool is_picture_x_unit_char(int c) {
    return c == 'x' || c == 'X';
}

static bool is_picture_z_unit_char(int c) {
    return c == 'z' || c == 'Z';
}

static bool is_picture_edit_char(int c) {
    return is_picture_x_unit_char(c) || is_picture_9_unit_char(c) ||
           is_picture_z_unit_char(c) || c == 'a' || c == 'A' ||
           c == 'b' || c == 'B' || c == 'v' || c == 'V' ||
           c == 'w' || c == 'W' || c == 'c' || c == 'C' ||
           c == 'r' || c == 'R' || c == 'd' || c == 'D' ||
           is_digit(c) || c == '(' || c == ')' || c == '$' ||
           c == '/' || c == ',' || c == '*' || c == '+' ||
           c == '<' || c == '>' || c == '-' || c == '.';
}

static bool is_picture_editing_char(int c) {
    return is_picture_z_unit_char(c) || c == '$' || c == '/' || c == ',' ||
           c == '*' || c == '+' || c == '<' || c == '>' || c == '-' ||
           c == '.';
}

typedef struct {
    int count;
    int first_char;
    bool first_has_count;
    int first_count_value;
} PictureUnitScan;

static bool is_fixed_format_statement_period(TSLexer *lexer) {
    return lexer->lookahead == '.' && lexer->get_column(lexer) == 71;
}

static bool is_simple_picture_delimiter(TSLexer *lexer) {
    int c = lexer->lookahead;
    return c == 0 || c == '\n' || c == '\r' || c == ' ' || c == '\t' ||
           c == ';' || c == '.';
}

static bool scan_picture_count(TSLexer *lexer, bool *has_count, int *count_value) {
    *has_count = false;
    *count_value = 0;

    if(!is_picture_count_start(lexer->lookahead)) {
        return true;
    }

    *has_count = true;
    lexer->advance(lexer, false);
    if(!is_digit(lexer->lookahead)) {
        return false;
    }

    while(is_digit(lexer->lookahead)) {
        *count_value = (*count_value * 10) + (lexer->lookahead - '0');
        lexer->advance(lexer, false);
    }

    if(lexer->lookahead != ')') {
        return false;
    }

    lexer->advance(lexer, false);
    return true;
}

static PictureUnitScan scan_repeated_picture_units(TSLexer *lexer, bool (*is_unit_char)(int)) {
    PictureUnitScan scan = {0, 0, false, 0};
    while(is_unit_char(lexer->lookahead)) {
        int unit_char = lexer->lookahead;
        bool has_count = false;
        int count_value = 0;
        lexer->advance(lexer, false);
        if(!scan_picture_count(lexer, &has_count, &count_value)) {
            scan.count = -1;
            return scan;
        }
        if(scan.count == 0) {
            scan.first_char = unit_char;
            scan.first_has_count = has_count;
            scan.first_count_value = count_value;
        }
        scan.count++;
    }
    return scan;
}

static bool accept_simple_picture_token(TSLexer *lexer, int token_type) {
    if(!is_simple_picture_delimiter(lexer)) {
        return false;
    }

    lexer->mark_end(lexer);

    if(lexer->lookahead == '.') {
        int period_column = lexer->get_column(lexer);
        lexer->advance(lexer, false);
        if(period_column != 71 && is_digit(lexer->lookahead)) {
            return false;
        }
    }

    lexer->result_symbol = token_type;
    return true;
}

static bool scan_fixed_format_picture_x(TSLexer *lexer) {
    if(lexer->get_column(lexer) < 60) {
        return false;
    }

    if(!is_picture_x_unit_char(lexer->lookahead)) {
        return false;
    }

    PictureUnitScan units = scan_repeated_picture_units(lexer, is_picture_x_unit_char);
    if(units.count <= 0) {
        return false;
    }

    return accept_simple_picture_token(lexer, FIXED_FORMAT_PICTURE_X);
}

static bool scan_picture_9_body(TSLexer *lexer, bool *plain_single_count_3) {
    *plain_single_count_3 = false;
    bool has_sign = false;

    if(lexer->lookahead == 's' || lexer->lookahead == 'S') {
        has_sign = true;
        lexer->advance(lexer, false);
    }

    if(lexer->lookahead == 'v' || lexer->lookahead == 'V') {
        lexer->advance(lexer, false);
        PictureUnitScan after_v_units = scan_repeated_picture_units(lexer, is_picture_9_unit_char);
        return after_v_units.count >= 0;
    }

    PictureUnitScan leading_units = scan_repeated_picture_units(lexer, is_picture_9_unit_char);
    if(leading_units.count <= 0) {
        return false;
    }

    if(lexer->lookahead == 'v' || lexer->lookahead == 'V') {
        lexer->advance(lexer, false);
        PictureUnitScan after_v_units = scan_repeated_picture_units(lexer, is_picture_9_unit_char);
        return after_v_units.count >= 0;
    }

    if(is_picture_z_unit_char(lexer->lookahead)) {
        PictureUnitScan z_units = scan_repeated_picture_units(lexer, is_picture_z_unit_char);
        return z_units.count > 0;
    }

    *plain_single_count_3 = !has_sign &&
        leading_units.count == 1 &&
        leading_units.first_char == '9' &&
        leading_units.first_has_count &&
        leading_units.first_count_value == 3;
    return true;
}

static bool scan_fixed_format_picture_9(TSLexer *lexer) {
    if(lexer->get_column(lexer) < 60) {
        return false;
    }

    if(!is_picture_9_unit_char(lexer->lookahead) &&
       lexer->lookahead != 's' && lexer->lookahead != 'S' &&
       lexer->lookahead != 'v' && lexer->lookahead != 'V') {
        return false;
    }

    bool plain_single_count_3 = false;
    if(!scan_picture_9_body(lexer, &plain_single_count_3)) {
        return false;
    }

    return accept_simple_picture_token(lexer, FIXED_FORMAT_PICTURE_9);
}

static bool scan_fixed_format_picture_edit(TSLexer *lexer) {
    int start_column = lexer->get_column(lexer);
    if(start_column < 40 || start_column >= 71) {
        return false;
    }

    bool has_char = false;
    bool has_editing_char = false;
    while(lexer->get_column(lexer) < 71 && is_picture_edit_char(lexer->lookahead)) {
        has_char = true;
        if(is_picture_editing_char(lexer->lookahead)) {
            has_editing_char = true;
        }
        lexer->advance(lexer, false);
    }

    if(!has_char || !has_editing_char || !is_fixed_format_statement_period(lexer)) {
        return false;
    }

    lexer->result_symbol = FIXED_FORMAT_PICTURE_EDIT;
    lexer->mark_end(lexer);
    return true;
}

static bool scan_date_format_clause(TSLexer *lexer) {
    if(!char_equals_case_insensitive(lexer->lookahead, 'd')) {
        return false;
    }

    if(!scan_case_insensitive_word(lexer, "date")) {
        return false;
    }

    if(!is_date_format_space(lexer->lookahead)) {
        return false;
    }

    while(is_date_format_space(lexer->lookahead)) {
        lexer->advance(lexer, false);
    }

    if(!scan_case_insensitive_word(lexer, "format")) {
        return false;
    }

    if(!is_date_format_space(lexer->lookahead)) {
        return false;
    }

    while(is_date_format_space(lexer->lookahead)) {
        lexer->advance(lexer, false);
    }

    bool has_format = false;
    while(is_date_format_char(lexer->lookahead)) {
        has_format = true;
        lexer->advance(lexer, false);
    }

    if(!has_format || !is_data_clause_delimiter(lexer->lookahead)) {
        return false;
    }

    lexer->result_symbol = DATE_FORMAT_CLAUSE;
    lexer->mark_end(lexer);
    return true;
}

const int number_of_comment_entry_keywords = 9;
char* any_content_keyword[] = {
    "author",
    "installation",
    "date-written",
    "date-compiled",
    "security",
    "identification division",
    "environment division",
    "data division",
    "procedure division",
};

static bool is_horizontal_space(int c) {
    return c == ' ' || c == '\t';
}

static char ascii_lower(int c) {
    if(c >= 'A' && c <= 'Z') {
        return (char)(c + ('a' - 'A'));
    }
    return (char)c;
}

static bool start_with_word( TSLexer *lexer, char *words[], int number_of_words) {
    while(is_horizontal_space(lexer->lookahead)) {
        lexer->advance(lexer, true);
    }

    char line[128];
    unsigned int length = 0;
    bool previous_space = false;
    while(lexer->get_column(lexer) <= 71 && lexer->lookahead != '\n' && lexer->lookahead != 0) {
        if(is_horizontal_space(lexer->lookahead)) {
            if(length > 0 && !previous_space && length < sizeof(line) - 1) {
                line[length++] = ' ';
            }
            previous_space = true;
        } else if(length < sizeof(line) - 1) {
            line[length++] = ascii_lower(lexer->lookahead);
            previous_space = false;
        }
        lexer->advance(lexer, true);
    }
    while(length > 0 && line[length - 1] == ' ') {
        length--;
    }
    line[length] = 0;

    for(int i=0; i<number_of_words; ++i) {
        char *keyword = words[i];
        unsigned int pos = 0;
        while(keyword[pos] != 0 && pos < length && line[pos] == keyword[pos]) {
            pos++;
        }
        if(keyword[pos] == 0 && (pos == length || line[pos] == ' ' || line[pos] == '.')) {
            return true;
        }
    }

    return false;
}

static bool scan_gcos_report_implicit_boundary(TSLexer *lexer) {
    lexer->mark_end(lexer);
    lexer->advance(lexer, false);
    if(is_digit(lexer->lookahead)) {
        lexer->advance(lexer, false);
    }
    if(lexer->lookahead != ' ' && lexer->lookahead != '\t') {
        return false;
    }
    while(lexer->lookahead == ' ' || lexer->lookahead == '\t') {
        lexer->advance(lexer, false);
    }

    // Leave the next entry's level and clause intact.
    const char *keywords[] = {"line", "column", "type"};
    for(unsigned i = 0; i < sizeof(keywords) / sizeof(*keywords); i++) {
        const char *keyword = keywords[i];
        if(ascii_lower(lexer->lookahead) != *keyword) {
            continue;
        }
        while(*keyword && ascii_lower(lexer->lookahead) == *keyword) {
            keyword++;
            lexer->advance(lexer, false);
        }
        if(!*keyword && (lexer->lookahead == ' ' || lexer->lookahead == '\t')) {
            lexer->result_symbol = GCOS_REPORT_IMPLICIT_BOUNDARY;
            return true;
        }
        return false;
    }
    return false;
}

static void skip_horizontal_space(TSLexer *lexer) {
    while(is_horizontal_space(lexer->lookahead)) {
        lexer->advance(lexer, false);
    }
}

static bool scan_gcos_word(TSLexer *lexer, const char *word) {
    for(; *word; word++) {
        if(ascii_lower(lexer->lookahead) != *word) {
            return false;
        }
        lexer->advance(lexer, false);
    }
    return true;
}

static bool scan_gcos_exit_perform(TSLexer *lexer) {
    if(!scan_gcos_word(lexer, "exit") || !is_horizontal_space(lexer->lookahead)) {
        return false;
    }
    skip_horizontal_space(lexer);
    if(lexer->get_column(lexer) > 65 || !scan_gcos_word(lexer, "perform") ||
       is_date_format_char(lexer->lookahead) || lexer->lookahead == '_') {
        return false;
    }
    lexer->mark_end(lexer);
    skip_horizontal_space(lexer);
    // An explicit loop option belongs to a separate PERFORM, not to EXIT.
    if(lexer->get_column(lexer) < 72 && is_digit(lexer->lookahead)) {
        return false;
    }
    char next[9] = {0};
    unsigned n = 0;
    while(lexer->get_column(lexer) < 72 && is_ascii_alpha(lexer->lookahead) && n < sizeof(next) - 1) {
        next[n++] = ascii_lower(lexer->lookahead);
        lexer->advance(lexer, false);
    }
    if(!is_date_format_char(lexer->lookahead) && lexer->lookahead != '_' &&
       (!strcmp(next, "until") || !strcmp(next, "varying") || !strcmp(next, "with") ||
        !strcmp(next, "test") || !strcmp(next, "forever"))) {
        return false;
    }
    lexer->result_symbol = GCOS_EXIT_PERFORM_PHRASE;
    return true;
}

static bool scan_gcos_name(TSLexer *lexer) {
    bool letter = false;
    while(lexer->get_column(lexer) < 72) {
        int c = ascii_lower(lexer->lookahead);
        bool alpha = c >= 'a' && c <= 'z';
        if(!alpha && !is_digit(c) && c != '-') {
            break;
        }
        letter = letter || alpha;
        lexer->advance(lexer, false);
    }
    return letter;
}

static bool scan_gcos_foreign_record(TSLexer *lexer, enum TokenType token) {
    if(token == GCOS_FOREIGN_UNTIL_RECORD) {
        if(!scan_gcos_word(lexer, "until") || !is_digit(lexer->lookahead)) {
            return false;
        }
    } else {
        for(unsigned i = 0; i < 9; i++) {
            if(!is_digit(lexer->lookahead)) {
                return false;
            }
            lexer->advance(lexer, false);
        }
        int c = ascii_lower(lexer->lookahead);
        if(c < 'a' || c > 'z') {
            return false;
        }
    }

    // Require a record far beyond the fixed-format source and sequence area.
    while(gcos_record_has_byte(lexer)) {
        lexer->advance(lexer, false);
    }
    if(lexer->get_column(lexer) < 512) {
        return false;
    }
    lexer->mark_end(lexer);
    lexer->result_symbol = token;
    return true;
}

static bool scan_gcos_unheaded_fragment_boundary(TSLexer *lexer) {
    lexer->mark_end(lexer);
    if(!scan_gcos_word(lexer, "02") || !is_horizontal_space(lexer->lookahead)) {
        return false;
    }
    skip_horizontal_space(lexer);
    if(!scan_gcos_name(lexer) || lexer->lookahead != '.') {
        return false;
    }
    lexer->advance(lexer, false);
    skip_horizontal_space(lexer);
    if(lexer->lookahead == '\r') {
        lexer->advance(lexer, false);
    }
    if(lexer->lookahead != '\n') {
        return false;
    }
    lexer->advance(lexer, false);
    skip_horizontal_space(lexer);
    unsigned col = lexer->get_column(lexer);
    if(col < 7 || col > 15 || !scan_gcos_word(lexer, "03") ||
       !is_horizontal_space(lexer->lookahead)) {
        return false;
    }
    skip_horizontal_space(lexer);
    if(!scan_gcos_name(lexer) || !is_horizontal_space(lexer->lookahead)) {
        return false;
    }
    skip_horizontal_space(lexer);
    if(!scan_gcos_word(lexer, "pic")) {
        return false;
    }
    if(!is_horizontal_space(lexer->lookahead) &&
       (!scan_gcos_word(lexer, "ture") || !is_horizontal_space(lexer->lookahead))) {
        return false;
    }
    lexer->result_symbol = GCOS_UNHEADED_FRAGMENT_BOUNDARY;
    return true;
}

static bool scan_gcos_identification_banner(TSLexer *lexer) {
    while(lexer->lookahead != '\n' && !lexer->eof(lexer)) {
        lexer->advance(lexer, true);
    }
    lexer->mark_end(lexer);
    lexer->result_symbol = LINE_COMMENT;
    if(lexer->eof(lexer)) {
        return true;
    }

    // The two observed records continue identification prose and keep the
    // box's right-hand star in column 51 but have a blank indicator.
    lexer->advance(lexer, false);
    skip_horizontal_space(lexer);
    int first = ascii_lower(lexer->lookahead);
    if(lexer->get_column(lexer) != 8 || first < 'a' || first > 'z') {
        return true;
    }
    while(lexer->get_column(lexer) < 50) {
        int c = ascii_lower(lexer->lookahead);
        if(!(c >= 'a' && c <= 'z') && c != '-') {
            break;
        }
        lexer->advance(lexer, false);
    }
    if(!is_horizontal_space(lexer->lookahead)) {
        return true;
    }
    while(gcos_record_has_byte(lexer) && lexer->get_column(lexer) < 50) {
        if(lexer->lookahead == '*' || lexer->lookahead == '"' || lexer->lookahead == '\'') {
            return true;
        }
        lexer->advance(lexer, false);
    }
    if(lexer->get_column(lexer) != 50 || lexer->lookahead != '*') {
        return true;
    }
    lexer->advance(lexer, false);
    skip_horizontal_space(lexer);
    if(gcos_record_has_byte(lexer)) {
        return true;
    }
    lexer->result_symbol = GCOS_UNMARKED_IDENTIFICATION_BANNER;
    lexer->mark_end(lexer);
    return true;
}

static bool scan_gcos_identification_before_program_id(TSLexer *lexer) {
    lexer->mark_end(lexer);
    for(const char *word = "program-id."; *word; word++) {
        if(ascii_lower(lexer->lookahead) != *word) {
            return false;
        }
        lexer->advance(lexer, false);
    }
    if(gcos_record_has_byte(lexer) && !is_horizontal_space(lexer->lookahead)) {
        return false;
    }
    lexer->result_symbol = GCOS_IDENTIFICATION_BEFORE_PROGRAM_ID;
    return true;
}

// Keep the existing comment token unless a commented DISPLAY after GET is
// immediately followed by an active record containing only its operands.
static bool scan_gcos_comment_after_get(TSLexer *lexer) {
    lexer->advance(lexer, true);
    while(is_horizontal_space(lexer->lookahead)) {
        lexer->advance(lexer, true);
    }
    const char *word = "display";
    while(*word && ascii_lower(lexer->lookahead) == *word) {
        word++;
        lexer->advance(lexer, true);
    }
    bool commented_display = !*word && is_horizontal_space(lexer->lookahead);
    while(lexer->lookahead != '\n' && !lexer->eof(lexer)) {
        lexer->advance(lexer, true);
    }
    lexer->mark_end(lexer);
    lexer->result_symbol = LINE_COMMENT;
    if(!commented_display || lexer->eof(lexer)) {
        return true;
    }

    lexer->advance(lexer, false);
    skip_horizontal_space(lexer);
    unsigned column = lexer->get_column(lexer);
    int quote = lexer->lookahead;
    if(column < 11 || column >= 70 || (quote != '"' && quote != '\'')) {
        return true;
    }
    lexer->advance(lexer, false);
    while(gcos_record_has_byte(lexer) && lexer->get_column(lexer) < 72 &&
          lexer->lookahead != quote) {
        lexer->advance(lexer, false);
    }
    if(lexer->lookahead != quote || lexer->get_column(lexer) >= 72) {
        return true;
    }
    lexer->advance(lexer, false);
    if(!is_horizontal_space(lexer->lookahead)) {
        return true;
    }
    skip_horizontal_space(lexer);
    unsigned word_start = lexer->get_column(lexer);
    bool has_letter = false;
    while(lexer->get_column(lexer) < 72) {
        int c = ascii_lower(lexer->lookahead);
        bool letter = c >= 'a' && c <= 'z';
        if(!letter && !is_digit(c) && c != '-') {
            break;
        }
        has_letter = has_letter || letter;
        lexer->advance(lexer, false);
    }
    if(!has_letter || lexer->get_column(lexer) == word_start) {
        return true;
    }
    skip_horizontal_space(lexer);
    if(gcos_record_has_byte(lexer)) {
        return true;
    }

    lexer->result_symbol = GCOS_ORPHAN_DISPLAY_OPERANDS;
    lexer->mark_end(lexer);
    return true;
}

static unsigned scan_gcos_unsigned_integer(TSLexer *lexer) {
    unsigned digits = 0;
    while(is_digit(lexer->lookahead) && lexer->get_column(lexer) < 72) {
        digits++;
        lexer->advance(lexer, false);
    }
    return digits;
}

static bool scan_gcos_condition_numeric_row(TSLexer *lexer, enum TokenType token) {
    if(token == GCOS_CONDITION_LIST_INNER_PERIOD) {
        lexer->advance(lexer, false);
        lexer->mark_end(lexer);
        skip_horizontal_space(lexer);
        if(lexer->lookahead == '\r') {
            lexer->advance(lexer, false);
        }
        if(lexer->lookahead != '\n') {
            return false;
        }
        lexer->advance(lexer, false);
        skip_horizontal_space(lexer);
        if(lexer->get_column(lexer) < 7) {
            return false;
        }
    }
    if(scan_gcos_unsigned_integer(lexer) < 4 || !is_horizontal_space(lexer->lookahead)) {
        return false;
    }
    if(token == GCOS_CONDITION_LEFT_MARGIN_VALUE) {
        lexer->mark_end(lexer);
    }
    skip_horizontal_space(lexer);
    if(scan_gcos_unsigned_integer(lexer) < 4 ||
       !(is_horizontal_space(lexer->lookahead) || lexer->lookahead == '.' ||
         lexer->lookahead == '\r' || lexer->lookahead == '\n' || lexer->eof(lexer))) {
        return false;
    }
    lexer->result_symbol = token;
    return true;
}

static bool scan_gcos_numeric_paragraph_label(TSLexer *lexer) {
    unsigned column = lexer->get_column(lexer);
    if(column < 7 || column > 10 || !scan_gcos_unsigned_integer(lexer) ||
       lexer->lookahead != '-') {
        return false;
    }
    lexer->advance(lexer, false);
    bool has_letter = false;
    while(lexer->get_column(lexer) < 72) {
        char c = ascii_lower(lexer->lookahead);
        bool letter = c >= 'a' && c <= 'z';
        if(!letter && !is_digit(c) && c != '-') {
            break;
        }
        has_letter = has_letter || letter;
        lexer->advance(lexer, false);
    }
    if(!has_letter || lexer->lookahead != '.') {
        return false;
    }
    lexer->advance(lexer, false);
    return !gcos_record_has_byte(lexer) || is_horizontal_space(lexer->lookahead);
}

static bool scan_gcos_display_before_paragraph(TSLexer *lexer) {
    for(const char *word = "display"; *word; word++) {
        if(ascii_lower(lexer->lookahead) != *word) {
            return false;
        }
        lexer->advance(lexer, false);
    }
    lexer->mark_end(lexer);
    skip_horizontal_space(lexer);
    if(lexer->lookahead == '.') {
        lexer->advance(lexer, false);
        // Keep a period on the damaged DISPLAY inside this recovery token.
        // The missing operand is still required before the next paragraph.
        lexer->mark_end(lexer);
        skip_horizontal_space(lexer);
    }
    if(lexer->lookahead == '\r') {
        lexer->advance(lexer, false);
    }
    if(lexer->lookahead != '\n') {
        return false;
    }
    lexer->advance(lexer, false);
    skip_horizontal_space(lexer);
    if(!scan_gcos_numeric_paragraph_label(lexer)) {
        return false;
    }
    skip_horizontal_space(lexer);
    if(gcos_record_has_byte(lexer) && lexer->get_column(lexer) < 72) {
        return false;
    }
    lexer->result_symbol = GCOS_DISPLAY_BEFORE_PARAGRAPH;
    return true;
}

static bool scan_gcos_condition_value_boundary(TSLexer *lexer) {
    lexer->mark_end(lexer);
    int tens = lexer->lookahead - '0';
    lexer->advance(lexer, false);
    if(tens > 4 || !is_digit(lexer->lookahead) || (tens == 0 && lexer->lookahead == '0')) {
        return false;
    }
    lexer->advance(lexer, false);
    if(!is_horizontal_space(lexer->lookahead)) {
        return false;
    }
    skip_horizontal_space(lexer);
    unsigned char_count = 0;
    while(lexer->get_column(lexer) < 72) {
        char c = ascii_lower(lexer->lookahead);
        if(!(c >= 'a' && c <= 'z') && !is_digit(c) && c != '-' && c != '_') {
            break;
        }
        char_count++;
        lexer->advance(lexer, false);
    }
    if(!char_count || !is_horizontal_space(lexer->lookahead)) {
        return false;
    }
    skip_horizontal_space(lexer);
    const char *picture = "pic";
    while(*picture && ascii_lower(lexer->lookahead) == *picture) {
        picture++;
        lexer->advance(lexer, false);
    }
    if(*picture) {
        return false;
    }
    if(!is_horizontal_space(lexer->lookahead)) {
        picture = "ture";
        while(*picture && ascii_lower(lexer->lookahead) == *picture) {
            picture++;
            lexer->advance(lexer, false);
        }
        if(*picture || !is_horizontal_space(lexer->lookahead)) {
            return false;
        }
    }
    lexer->result_symbol = GCOS_CONDITION_VALUE_BOUNDARY;
    return true;
}

bool tree_sitter_cobol_gcos8_external_scanner_scan(void *payload, TSLexer *lexer,
                                            const bool *valid_symbols) {
    if(valid_symbols[GCOS_ARCHIVE_REVISION_BODY] && !valid_symbols[GCOS_RECOVERY_SENTINEL] &&
       lexer->get_column(lexer) == 7) {
        return scan_gcos_comment_text(lexer, GCOS_ARCHIVE_REVISION_BODY);
    }

    if(lexer->lookahead == 0) {
        return false;
    }

    if(valid_symbols[GCOS_ARCHIVE_AT_INDICATOR] && lexer->get_column(lexer) == 6 &&
       lexer->lookahead == '@') {
        lexer->advance(lexer, false);
        lexer->mark_end(lexer);
        lexer->result_symbol = GCOS_ARCHIVE_AT_INDICATOR;
        return true;
    }

    // Tree-sitter marks even the unused sentinel valid when recovering.
    // Numeric archive repairs require an actual level-88 list context.
    if(!valid_symbols[GCOS_RECOVERY_SENTINEL]) {
        unsigned column = lexer->get_column(lexer);
        if(valid_symbols[GCOS_FOREIGN_FIXED_RECORD] && column == 0 && is_digit(lexer->lookahead)) {
            return scan_gcos_foreign_record(lexer, GCOS_FOREIGN_FIXED_RECORD);
        }
        if(valid_symbols[GCOS_FOREIGN_UNTIL_RECORD] && column >= 7 && column < 66 &&
           ascii_lower(lexer->lookahead) == 'u') {
            return scan_gcos_foreign_record(lexer, GCOS_FOREIGN_UNTIL_RECORD);
        }
        if(valid_symbols[GCOS_UNHEADED_FRAGMENT_BOUNDARY] && column >= 11 && column <= 15 &&
           lexer->lookahead == '0') {
            return scan_gcos_unheaded_fragment_boundary(lexer);
        }
        if(valid_symbols[GCOS_IDENTIFICATION_BEFORE_PROGRAM_ID] &&
           column >= 7 && column <= 10 && ascii_lower(lexer->lookahead) == 'p') {
            return scan_gcos_identification_before_program_id(lexer);
        }
        if(valid_symbols[GCOS_SENTENCE_BEFORE_PARAGRAPH] && column >= 7 && column <= 10 &&
           is_digit(lexer->lookahead)) {
            lexer->mark_end(lexer);
            if(!scan_gcos_numeric_paragraph_label(lexer)) {
                return false;
            }
            lexer->result_symbol = GCOS_SENTENCE_BEFORE_PARAGRAPH;
            return true;
        }
        if(valid_symbols[GCOS_DISPLAY_BEFORE_PARAGRAPH] && column >= 11 &&
           column < 66 && ascii_lower(lexer->lookahead) == 'd') {
            return scan_gcos_display_before_paragraph(lexer);
        }
        if(valid_symbols[GCOS_CONDITION_LEFT_MARGIN_VALUE] && column == 5 &&
           is_digit(lexer->lookahead)) {
            return scan_gcos_condition_numeric_row(lexer, GCOS_CONDITION_LEFT_MARGIN_VALUE);
        }
        if(valid_symbols[GCOS_CONDITION_LIST_INNER_PERIOD] && column >= 7 && column < 72 &&
           lexer->lookahead == '.') {
            return scan_gcos_condition_numeric_row(lexer, GCOS_CONDITION_LIST_INNER_PERIOD);
        }
        if(valid_symbols[GCOS_CONDITION_VALUE_BOUNDARY] && column >= 7 && column < 16 &&
           is_digit(lexer->lookahead)) {
            return scan_gcos_condition_value_boundary(lexer);
        }
    }

    if(lexer->get_column(lexer) == 0) {
        if(valid_symbols[GCOS_EXPORT_CONTROL_Z] && lexer->lookahead == 0x1a) {
            lexer->advance(lexer, false);
            lexer->mark_end(lexer);
            while(lexer->lookahead == ' ' || lexer->lookahead == '\t' ||
                  lexer->lookahead == '\r' || lexer->lookahead == '\n') {
                lexer->advance(lexer, false);
            }
            if(!lexer->eof(lexer)) {
                return false;
            }
            lexer->result_symbol = GCOS_EXPORT_CONTROL_Z;
            return true;
        }
        if(valid_symbols[GCOS_EXPORT_TILDE_RECORDS] && lexer->lookahead == '~') {
            return scan_gcos_tilde_trailer(lexer);
        }
        if(lexer->lookahead == '*' &&
           (valid_symbols[GCOS_EXPORT_STAR_NUMBER] || valid_symbols[GCOS_DIVIDER_RECORD] ||
            valid_symbols[GCOS_ARCHIVE_REVISION_TAG] || valid_symbols[GCOS_ARCHIVE_MARGIN_COMMENT] ||
            valid_symbols[GCOS_ARCHIVE_STAR_SEQUENCE])) {
            return scan_gcos_star_record(lexer, valid_symbols);
        }
    }

    if(valid_symbols[GCOS_REPORT_IMPLICIT_BOUNDARY] && is_digit(lexer->lookahead) &&
       lexer->get_column(lexer) >= 7 && lexer->get_column(lexer) < 15) {
        return scan_gcos_report_implicit_boundary(lexer);
    }

    if(valid_symbols[GCOS_NUMERIC_CONDITION_REFERENCE] && lexer->lookahead == '8' &&
       lexer->get_column(lexer) >= 7 && lexer->get_column(lexer) < 69) {
        return scan_gcos_numeric_condition_reference(lexer);
    }

    if(valid_symbols[GCOS_EXIT_PERFORM_PHRASE] && !valid_symbols[GCOS_RECOVERY_SENTINEL] &&
       lexer->get_column(lexer) >= 7 && lexer->get_column(lexer) < 61 &&
       ascii_lower(lexer->lookahead) == 'e') {
        return scan_gcos_exit_perform(lexer);
    }

    if(valid_symbols[GCOS_SELECTED_SOURCE] && !valid_symbols[GCOS_RECOVERY_SENTINEL] &&
       ascii_lower(lexer->lookahead) == 's' &&
       lexer->get_column(lexer) >= 7 && lexer->get_column(lexer) <= 64) {
        // Do not split a qualified name such as SELECTED-CODE.
        if(!scan_gcos_word(lexer, "selected") || !iswspace(lexer->lookahead)) {
            return false;
        }
        lexer->mark_end(lexer);
        lexer->result_symbol = GCOS_SELECTED_SOURCE;
        return true;
    }

    if(valid_symbols[WHITE_SPACES]) {
        if(is_white_space(lexer->lookahead)) {
            while(is_white_space(lexer->lookahead)) {
                lexer->advance(lexer, true);
            }
            lexer->result_symbol = WHITE_SPACES;
            lexer->mark_end(lexer);
            return true;
        }

        if(lexer->get_column(lexer) == 6 && (lexer->lookahead == 'D' || lexer->lookahead == 'd')) {
            lexer->advance(lexer, true);
            lexer->result_symbol = WHITE_SPACES;
            lexer->mark_end(lexer);
            return true;
        }
    }

    if(valid_symbols[FIXED_FORMAT_PERIOD]) {
        if(is_fixed_format_statement_period(lexer)) {
            lexer->advance(lexer, false);
            lexer->result_symbol = FIXED_FORMAT_PERIOD;
            lexer->mark_end(lexer);
            return true;
        }
    }

    if(valid_symbols[GCOS_REPORT_MARGIN_PERIOD] && lexer->get_column(lexer) == 72 &&
       lexer->lookahead == '.') {
        lexer->advance(lexer, false);
        lexer->mark_end(lexer);
        while(lexer->lookahead == ' ' || lexer->lookahead == '\t') {
            lexer->advance(lexer, false);
        }
        if(lexer->eof(lexer) || lexer->lookahead == '\r' || lexer->lookahead == '\n') {
            lexer->result_symbol = GCOS_REPORT_MARGIN_PERIOD;
            return true;
        }
        return false;
    }

    if(valid_symbols[FIXED_FORMAT_PICTURE_X]) {
        if(scan_fixed_format_picture_x(lexer)) {
            return true;
        }
    }

    if(valid_symbols[FIXED_FORMAT_PICTURE_9]) {
        if(scan_fixed_format_picture_9(lexer)) {
            return true;
        }
    }

    if(valid_symbols[FIXED_FORMAT_PICTURE_EDIT]) {
        if(scan_fixed_format_picture_edit(lexer)) {
            return true;
        }
    }

    if(valid_symbols[DATE_FORMAT_CLAUSE]) {
        if(scan_date_format_clause(lexer)) {
            return true;
        }
    }

    if(valid_symbols[FIXED_FORMAT_INTEGER_VALUE]) {
        int start_column = lexer->get_column(lexer);
        if(start_column == 70 && is_digit(lexer->lookahead)) {
            lexer->advance(lexer, false);
            lexer->result_symbol = FIXED_FORMAT_INTEGER_VALUE;
            lexer->mark_end(lexer);
            return true;
        }

        if(start_column >= 60 && start_column < 70 && is_digit(lexer->lookahead)) {
            bool has_digit = false;
            while(lexer->get_column(lexer) <= 70 && is_digit(lexer->lookahead)) {
                has_digit = true;
                lexer->advance(lexer, false);
            }
            if(has_digit && is_fixed_format_statement_period(lexer)) {
                lexer->result_symbol = FIXED_FORMAT_INTEGER_VALUE;
                lexer->mark_end(lexer);
                return true;
            }
        }

        if(start_column >= 60 && start_column < 70 && (lexer->lookahead == '+' || lexer->lookahead == '-')) {
            bool has_digit = false;
            lexer->advance(lexer, false);
            while(lexer->get_column(lexer) <= 70 && is_digit(lexer->lookahead)) {
                has_digit = true;
                lexer->advance(lexer, false);
            }
            if(has_digit) {
                lexer->result_symbol = FIXED_FORMAT_INTEGER_VALUE;
                lexer->mark_end(lexer);
                return true;
            }
        }
    }

    if(valid_symbols[LINE_PREFIX_COMMENT] && lexer->get_column(lexer) <= 5) {
        while(lexer->get_column(lexer) <= 5) {
            // EOF does not advance the lexer column on short records.
            if(lexer->eof(lexer)) {
                return false;
            }
            lexer->advance(lexer, true);
        }
        lexer->result_symbol = LINE_PREFIX_COMMENT;
        lexer->mark_end(lexer);
        return true;
    }

    if(valid_symbols[LINE_COMMENT]) {
        if(lexer->get_column(lexer) == 6) {
            if(lexer->lookahead == '*' && valid_symbols[GCOS_UNMARKED_IDENTIFICATION_BANNER] &&
               !valid_symbols[GCOS_RECOVERY_SENTINEL]) {
                return scan_gcos_identification_banner(lexer);
            }
            if(lexer->lookahead == '*' && valid_symbols[GCOS_ORPHAN_DISPLAY_OPERANDS] &&
               !valid_symbols[GCOS_RECOVERY_SENTINEL]) {
                return scan_gcos_comment_after_get(lexer);
            }
            if(lexer->lookahead == '*' || lexer->lookahead == '/') {
                while(lexer->lookahead != '\n' && lexer->lookahead != 0) {
                    lexer->advance(lexer, true);
                }
                lexer->result_symbol = LINE_COMMENT;
                lexer->mark_end(lexer);
                return true;
            } else {
                lexer->advance(lexer, true);
                lexer->mark_end(lexer);
                return false;
            }
        }
    }

    if(valid_symbols[LINE_SUFFIX_COMMENT]) {
        if(lexer->get_column(lexer) >= 72) {
            while(lexer->lookahead != '\n' && lexer->lookahead != 0) {
                lexer->advance(lexer, true);
            }
            lexer->result_symbol = LINE_SUFFIX_COMMENT;
            lexer->mark_end(lexer);
            return true;
        }
    }

    if(valid_symbols[COMMENT_ENTRY]) {
        if(!start_with_word(lexer, any_content_keyword, number_of_comment_entry_keywords)) {
            lexer->mark_end(lexer);
            lexer->result_symbol = COMMENT_ENTRY;
            return true;
        } else {
            return false;
        }
    }

    if(valid_symbols[multiline_string] || valid_symbols[GCOS_NUMERIC_CHARACTER_LITERAL] ||
       valid_symbols[GCOS_MIXED_CHARACTER_LITERAL] || valid_symbols[GCOS_CONTINUED_CHARACTER_LITERAL]) {
        int quote = lexer->lookahead;

        if(quote != '"' && quote != '\'') {
            return false;
        }

        bool already_open = false;
        bool implicit_delimiter = false;
        if(valid_symbols[GCOS_NUMERIC_CHARACTER_LITERAL] && quote == '"') {
            lexer->advance(lexer, false);
            if(lexer->lookahead == '"') {
                lexer->advance(lexer, false);
                lexer->mark_end(lexer);
                if(is_digit(lexer->lookahead)) {
                    if(scan_gcos_character_codes(lexer)) {
                        lexer->result_symbol = GCOS_NUMERIC_CHARACTER_LITERAL;
                        return true;
                    }
                    // A failed numeric probe leaves the ordinary empty string as the token.
                    if(!valid_symbols[multiline_string]) {
                        return false;
                    }
                    lexer->result_symbol = multiline_string;
                    return true;
                }
                if(lexer->lookahead != '"' || lexer->get_column(lexer) >= 72) {
                    if(!valid_symbols[multiline_string]) {
                        return false;
                    }
                    lexer->result_symbol = multiline_string;
                    return true;
                }
            } else {
                already_open = true;
            }
        }
        if(!valid_symbols[multiline_string] && !valid_symbols[GCOS_CONTINUED_CHARACTER_LITERAL]) {
            return false;
        }

        while(true) {
            if(!already_open) {
                if(lexer->lookahead != quote) {
                    return false;
                }
                lexer->advance(lexer, false);
            }
            already_open = false;
            while(lexer->lookahead != quote && lexer->lookahead != 0 && lexer->lookahead != '\n' && lexer->lookahead != '\r' && lexer->get_column(lexer) < 72) {
                lexer->advance(lexer, false);
            }
            if(lexer->lookahead == quote) {
                lexer->advance(lexer, false);
                lexer->mark_end(lexer);
                if(lexer->lookahead == quote && lexer->get_column(lexer) < 72) {
                    continue;
                }
                if(implicit_delimiter) {
                    lexer->result_symbol = GCOS_CONTINUED_CHARACTER_LITERAL;
                    return true;
                }
                if(valid_symbols[GCOS_MIXED_CHARACTER_LITERAL] && quote == '"' &&
                   is_digit(lexer->lookahead) && lexer->get_column(lexer) < 72 &&
                   scan_gcos_character_codes(lexer)) {
                    lexer->result_symbol = GCOS_MIXED_CHARACTER_LITERAL;
                    return true;
                }
                if(valid_symbols[multiline_string]) {
                    lexer->result_symbol = multiline_string;
                    return true;
                }
                return false;
            }
            while(lexer->lookahead != 0 && lexer->lookahead != '\n') {
                lexer->advance(lexer, true);
            }
            if(lexer->lookahead == 0) {
                return false;
            }
            lexer->advance(lexer, true);
            int i;
            for(i=0; i<=5; ++i) {
                if(lexer->lookahead == 0 || lexer->lookahead == '\n') {
                    return false;
                }
                lexer->advance(lexer, true);
            }

            if(lexer->lookahead != '-') {
                return false;
            }

            lexer->advance(lexer, true);
            while(lexer->lookahead == ' ' && lexer->get_column(lexer) < 72) {
                lexer->advance(lexer, true);
            }
            if(lexer->lookahead != quote && valid_symbols[GCOS_CONTINUED_CHARACTER_LITERAL] &&
               !lexer->eof(lexer) && lexer->lookahead != '\r' && lexer->lookahead != '\n' &&
               lexer->get_column(lexer) < 72) {
                implicit_delimiter = true;
                already_open = true;
            }
        }
    }

    return false;
}

unsigned tree_sitter_cobol_gcos8_external_scanner_serialize(void *payload, char *buffer) {
    return 0;
}

void tree_sitter_cobol_gcos8_external_scanner_deserialize(void *payload, const char *buffer, unsigned length) {
}

void tree_sitter_cobol_gcos8_external_scanner_destroy(void *payload) {
}
