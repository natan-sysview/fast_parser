# IBM i Control Language for FastParse

The optional `FastParser.Language.Cl` candidate registers language ID `cl`. It is
built from the vendored grammar in `grammars/tree-sitter-cl`, not from a separate
local checkout. File-based clients can associate `.cl`, `.clp`, and `.clle` with
`cl`. Supply `cl` explicitly for source with other extensions.

To install the preview from NuGet.org after publication:

```sh
dotnet add package FastParser --version 0.1.4
dotnet add package FastParser.Language.Cl --version 0.1.0-preview.2
```

Call `LoadBundledLanguage("cl")` before starting parse workers.
CL is not built into the FastParser core. Pass source
bytes directly using `ParseBytes`; the caller is responsible for decoding legacy
encodings to UTF-8, just as in the inventory validation.
This preview accepts uppercase and lowercase enye in CL variable names and
preserves the original spelling and byte ranges in the UTF-8 input.

The package includes the control-flow and branch ownership queries. Use
`QueryBytes` to read structured fields such as a conditional call's program
target or a distinct transfer of control. The grammar describes source
structure; it does not resolve IBM i object names or replace the IBM i compiler.
The known-source validation is predominantly OPM CLP and does not establish
exhaustive ILE or command-catalog coverage.

Build a native archive locally using
`python scripts/package_language_extension.py --language cl --version 0.1.0-preview.2`.
The CI workflow builds Windows x64, Linux x64, macOS x64 and macOS arm64, and
tests an isolated NuGet consumer on each. A manual run on `main` with
`publish` enabled publishes the exact tested package through Trusted
Publishing, then repeats the checks with a fresh install from NuGet.org.
