# FastParser.Language.Rpg

IBM i ILE RPG extension for FastParser. Use the same extension for RPGLE
and COPYILE. This package includes native assets for Linux x64, Windows
x64, and macOS on Intel and Apple Silicon.

```sh
dotnet add package FastParser --version 0.1.4
dotnet add package FastParser.Language.Rpg --version 0.1.2
```

Version 0.1.2 improves fixed, mixed, and fully free RPG parsing, including
inferred varying-array capacity and named operands for traditional operations.
The SQL CALL `arguments` field now points to `sql_call_arguments`, whose
ordered `argument` children distinguish nested or quoted commas.

```csharp
using FastParse;

using var parser = new FastParseClient();
parser.LoadBundledLanguage("rpg");
var result = parser.ParseBytes("**FREE\ndcl-s due date(*ISO);\n"u8.ToArray(), new ParseOptions
{
    Language = "rpg",
    Format = FastParseFormat.Binary,
    Normalization = FastParseNormalization.AutoSafe,
    Fields = FastParseField.Rule | FastParseField.Diagnostics,
});
var document = FastParseMessagePack.Decode(result.Data);
Console.WriteLine(document.HasErrors);
```

The caller owns source I/O. Binary output is MessagePack, not text.
Input bytes must use an encoding supported by the core; convert other
encodings to UTF-8 before parsing. Use a client per worker, and register
the extension before starting workers. Native failures are distinct
from the tree's syntax diagnostics.

Bundled queries and grammar introspection are copied to
`fastparse/languages/rpg/` under the consumer's build output. The
[grammar documentation](https://github.com/natan-sysview/fast_parser/tree/main/grammars/tree-sitter-rpg)
describes the supported source forms and limits.
