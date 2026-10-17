#ifndef SCANNER_TYPES_H
#define SCANNER_TYPES_H

#include <stdint.h>
#include <stdbool.h>
#include "tree_sitter/parser.h"

typedef enum {
    SEMICOLON,
    START,
    END,
    COMMA_END,
    DOT,
    WHERE,
    VARSYM,
    COMMENT,
    FOLD,
    COMMA,
    IN,
    INDENT,
    EMPTY,
    SYMOP,
    PREFIX_SYMOP,
    WATCH,
    START_AND_ARROW,
    OCTOTHORPE,
    DOC_BLOCK,
    GUARD_LAYOUT_START,
    DESTRUCTURE_START,
    TEXT_LITERAL,
    RECORD_ACCESS_AT,
    RECORD_READ_AT,
    RECORD_START,
    RECORD_UPDATE_START,
    FAIL, // always last in list
} Sym;

static char *sym_names[] = {
    "semicolon",
    "start",
    "end",
    "comma end",
    "dot",
    "where",
    "varsym",
    "comment",
    "fold",
    "comma",
    "in",
    "indent",
    "empty",
    "symop",
    "(symop)",
    "watch",
    "start ->",
    "octothorpe",
    "doc block",
    "guard layout start",
    "destructure start",
    "text literal",
    "record access @",
    "record read @",
    "record start",
    "record update start",
    "fail",
};


/**
 * State
 */
typedef struct {
    uint32_t *data;
    size_t len;
    size_t cap;
} indent_vec;

/**
 * This structure contains the external and internal state.
 *
 * The parser provides the lexer interface and the list of valid symbols.
 *
 * The internal state consists of a stack of indentation widths that is manipulated whenever a layout is started or
 * terminated.
 */
typedef struct {
  TSLexer *lexer;
  const bool *symbols;
  indent_vec *indents;
  bool spaced;
#ifdef DEBUG
	int marked;
	char *marked_by;
#endif
} State;

typedef struct {
    Sym sym;
    bool finished;
} Result;

// Short circuit
#define SHORT_SCANNER if (res.finished) return res;
// Move the parser position one character to the right.
#define S_ADVANCE state->lexer->advance(state->lexer, false)
#define S_SKIP state->lexer->advance(state->lexer, true)
#define PEEK state->lexer->lookahead
#define COL state->lexer->get_column(state->lexer)
#define SYM(s) (state->symbols[s])

#endif
