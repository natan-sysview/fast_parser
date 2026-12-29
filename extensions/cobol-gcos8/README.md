# FastParser.Language.CobolGcos8

GCOS 8 COBOL grammar extension for FastParser 0.1.4. It is installed separately
from the standard COBOL extension and has its own language ID.

```csharp
using FastParse;

using var parser = new FastParseClient();
parser.LoadBundledLanguage("cobol-gcos8");
var result = parser.ParseBytes(sourceBytes, new ParseOptions
{
    Language = "cobol-gcos8",
    Normalization = FastParseNormalization.None,
    Format = FastParseFormat.Diagnostics
});
```

Use UTF-8 input with the original fixed-format columns and no normalization.
The package includes native assets for Linux x64, Windows x64, macOS x64 and
macOS arm64. Grammar queries are installed below
`fastparse/languages/cobol-gcos8/queries`.
