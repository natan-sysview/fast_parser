# IBM i DDS for FastParse

Optional language extension for fixed-column physical files (`.pf`),
logical files (`.lf`) and display files (`.dspf`). It is not a compiler
and does not look up IBM i objects or emulate display devices.

```sh
dotnet add package FastParser.Language.Dds --version 0.1.0-preview.1
```

Use `FastParseClient.LoadBundledLanguage("dds")` once per process before
parsing with `ParseOptions.Language = "dds"`. Pass UTF-8 bytes to
`ParseBytes`; callers should decode legacy CCSIDs before parsing and
preserve the original column layout and continuation markers. The package
includes the language manifest, grammar introspection and DDS queries.

Supported runtimes: Linux x64, Windows x64, and macOS Intel and Apple Silicon.
The DDS extension is tested against FastParser 0.1.4. See the
[grammar README](../../grammars/tree-sitter-dds/README.md) for tree examples
and how to run the corpus.
