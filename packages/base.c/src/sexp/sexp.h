#pragma once

// Located s-expression ADT and parser.
//
// Syntax:
// - Whitespace is ignored.
// - A line comment starts with `;` at a token boundary and runs to the end of
//   the line. Comments are ignored and never produce nodes.
// - Double-quoted strings are decoded by the lexer.
// - Integers and floats are parsed into int64_t and double.
// - Other non-blank, non-bracket, non-quotation-mark words are symbols.
//
// Syntax normalization:
// - `(...)` produces a list sexp.
// - `[...]` produces a list whose first element is the symbol
//   `@square-bracket`.
// - `{...}` produces a list whose first element is the symbol
//   `@curly-bracket`.
// - `'x` produces `(@quote x)`.
// - `` `x `` produces `(@quasiquote x)`.
// - `,x` produces `(@unquote x)`.
// - `()` produces an empty list.
//
// Locations:
// - Every sexp is located with a `source_location_t` containing a region-owned
//   pathname copy and a span. Span indices are character indices, not byte
//   indices.
// - Atom spans cover their token. List spans cover the opening token through
//   the closing token. A normalized bracket head symbol spans the opening
//   bracket. A normalized quote list spans from the quotation mark through the
//   operand; its synthetic head symbol spans the quotation mark.
// - The document location spans from `origin` to the final lexer position.
//
// Errors:
// - Syntax errors print a diagnostic to stderr and exit(1).
//
// Ownership:
// - `region` owns the document, all sexp nodes, their strings, element arrays,
//   and the pathname copy.
// - `source` is borrowed only during this call.
// - Returned pointers are immutable and valid while the region is alive.
// - Variant accessors require the corresponding `is_*_sexp` predicate to hold.
// - `sexp_document_get` requires `index < sexp_document_length(document)`.
//
// Parse all top-level forms in `source` into a document.
sexp_document_t *parse_sexp_document(
  region_t *region,
  const char *pathname,
  struct position_t origin,
  const char *source
);

region_t *sexp_document_region(const sexp_document_t *self);
size_t sexp_document_length(const sexp_document_t *self);
const sexp_t *sexp_document_get(const sexp_document_t *self, size_t index);
struct source_location_t sexp_document_location(const sexp_document_t *self);

bool is_symbol_sexp(const sexp_t *self);
bool is_string_sexp(const sexp_t *self);
bool is_int_sexp(const sexp_t *self);
bool is_float_sexp(const sexp_t *self);
bool is_list_sexp(const sexp_t *self);

const char *symbol_sexp_content(const sexp_t *self);
const char *string_sexp_content(const sexp_t *self);
int64_t int_sexp_content(const sexp_t *self);
double float_sexp_content(const sexp_t *self);

size_t list_sexp_length(const sexp_t *self);
const sexp_t *list_sexp_get(const sexp_t *self, size_t index);

struct source_location_t sexp_location(const sexp_t *self);
