# Tree-sitter grammar for IBM i Control Language

The vendored CL grammar powers the optional FastParse extension. The source
rules and generated parser are promoted from the validated laboratory snapshot
without changing the AST. The corpus uses synthetic CL examples.

Use Tree-sitter CLI 0.25.4 to run `tree-sitter generate` and `tree-sitter test`
in this directory. The adjacent queries describe the FastParse control-flow and
branch ownership extraction contract. See `extensions/cl/README.md` at the
repository root for package and platform details.
