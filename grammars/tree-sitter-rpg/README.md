# IBM i ILE RPG for FastParse

Tree-sitter grammar for fixed-format and free-form ILE RPG, including
RPGLE source files and COPYILE fragments. The language identifier is
`rpg`. The parser exposes named operands, declaration fields, file and
procedure references, compiler directives and embedded SQL structures.

Parsing does not expand copy members, resolve IBM i objects, parse DDS,
or replace the RPG compiler or Db2 SQL precompiler. Copy members are
parsed independently. Support for compiler versions and dialects is
limited to syntax covered by the corpus.

From this directory, using Tree-sitter CLI 0.25.4:

```sh
tree-sitter generate --abi 14
tree-sitter test --show-fields
```

The corpus contains synthetic examples and includes malformed forms.
`queries/references.scm` provides captures for structural analysis;
`queries/highlights.scm` provides basic highlighting. See the
[FastParse RPG extension](../../extensions/rpg/README.md) for NuGet
installation and native library loading.
