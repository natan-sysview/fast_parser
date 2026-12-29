# GCOS 8 COBOL grammar

The grammar extends the pinned COBOL base in `vendor/cobol-base.js` using
the GCOS 8 scanner and rules. The base snapshot is distributed with its MIT
license. It is not loaded from, and does not replace, the standard FastParser
COBOL extension. The native grammar symbol is `tree_sitter_cobol_gcos8` and
the FastParser language ID is `cobol-gcos8`.

Regenerate `src/parser.c` with Tree-sitter CLI 0.25.4
(`tree-sitter generate --abi 15`), then run `tree-sitter test --show-fields`.
Generated files are built by CI from this source. Corpus files contain
synthetic fixtures only.

Pass UTF-8 fixed-format input with normalization disabled. The extension
does not rewrite archived source. Queries cover GCOS file controls,
IDS/II, TP8, report writer, and local recovery details. A typed recovery
can coexist with native diagnostics and is not proof of compilability.
