# FastParser.Language.JclGcos8

Native FastParser extension for Honeywell/Bull GCOS 8 Job Control Language.
This package does not parse IBM z/OS JCL.

```sh
dotnet add package FastParser.Language.JclGcos8 --version 0.1.0-preview.1
```

Load it with `parser.LoadBundledLanguage("jcl-gcos8")` and pass
`Language = "jcl-gcos8"` to `ParseBytes` or `QueryBytes`. Select the
dialect explicitly: `.jcl` is shared with other JCL dialects.
The extension ships Linux x64, Windows x64, macOS x64 and macOS arm64 assets.
Input is not normalized by the extension. Decode site-specific legacy
encodings before parsing when needed.

The syntax tree models job and activity boundaries, files, routing, setup,
control flow, compiler and loader options, and utility and startup cards.
Bundled queries are under `fastparse/languages/jcl-gcos8/queries`.
Unverified site-specific operands retain their text and locations without
asserting their runtime semantics. This parser does not execute jobs or
validate installation configuration.

Release validation: 728 private files parsed without syntax diagnostics in
the lab. No private sources or validation artifacts are distributed.

To regenerate the parser for a native build, run
`tree-sitter generate --abi 15` from `grammars/tree-sitter-jcl-gcos8` using
Tree-sitter CLI 0.25.4. CI checks the generated parser hash before packaging.
