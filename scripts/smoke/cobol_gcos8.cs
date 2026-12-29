using System.Diagnostics;
using System.Text;
using FastParse;

const string language = "cobol-gcos8";
const string program =
    "       IDENTIFICATION DIVISION.\n" +
    "       PROGRAM-ID. DEMO.\n" +
    "       PROCEDURE DIVISION.\n" +
    "           STOP RUN.\n";

using var parser = new FastParseClient();
if (parser.LanguageAvailable(language) ||
    parser.LoadBundledLanguage(language).Language != language ||
    !parser.LanguageAvailable(language))
    throw new InvalidOperationException("Expected the separate GCOS 8 COBOL extension");

if (args.Length == 1)
{
    var character = (char)Convert.ToInt32(args[0], 16);
    using var result = parser.ParseBytes(Encoding.UTF8.GetBytes(program + character),
        new ParseOptions
        {
            Language = language,
            Normalization = FastParseNormalization.None,
            Format = FastParseFormat.Diagnostics,
        }).JsonDocument();
    bool hasErrors = result.RootElement.GetProperty("hasErrors").GetBoolean();
    if (hasErrors != (character == '\x7f'))
        throw new InvalidOperationException($"Unexpected diagnostic for terminal byte {args[0]}");
    return;
}

foreach (var hex in new[] { "1A", "7F", "2A" })
{
    var info = new ProcessStartInfo(Environment.ProcessPath!) { UseShellExecute = false };
    if (Path.GetFileNameWithoutExtension(info.FileName).Equals("dotnet", StringComparison.OrdinalIgnoreCase))
        info.ArgumentList.Add(System.Reflection.Assembly.GetExecutingAssembly().Location);
    info.ArgumentList.Add(hex);
    using var child = Process.Start(info) ?? throw new InvalidOperationException("Could not launch native regression");
    if (!child.WaitForExit(10_000))
    {
        child.Kill(entireProcessTree: true);
        child.WaitForExit();
        throw new TimeoutException($"Native parser did not return for terminal byte {hex}");
    }
    if (child.ExitCode != 0)
        throw new InvalidOperationException($"Native regression failed for terminal byte {hex}");
}

const string procedure =
    "       IDENTIFICATION DIVISION.\n" +
    "       PROGRAM-ID. DEMO.\n" +
    "       DATA DIVISION.\n" +
    "       WORKING-STORAGE SECTION.\n" +
    "       01 X PIC 9 VALUE 0.\n" +
    "       PROCEDURE DIVISION.\n" +
    "           PERFORM UNTIL X = 1\n" +
    "               EXIT PERFORM\n" +
    "               DISPLAY 'BODY'\n" +
    "           END-PERFORM\n" +
    "           STOP RUN.\n";

using var tree = parser.ParseBytes(Encoding.UTF8.GetBytes(procedure), new ParseOptions
{
    Language = language,
    Normalization = FastParseNormalization.None,
    Format = FastParseFormat.Json,
    Fields = FastParseField.Rule | FastParseField.Text | FastParseField.Diagnostics | FastParseField.ByteRange,
}).JsonDocument();
var treeRoot = tree.RootElement;
if (treeRoot.GetProperty("hasErrors").GetBoolean())
    throw new InvalidOperationException("Unexpected EXIT PERFORM diagnostics");
var nodes = treeRoot.GetProperty("nodes").EnumerateArray().ToArray();
var loop = nodes.Single(n => n.GetProperty("rule").GetString() == "perform_statement_loop");
var exit = nodes.Single(n => n.GetProperty("rule").GetString() == "exit_statement");
var display = nodes.Single(n => n.GetProperty("rule").GetString() == "display_statement");
var end = nodes.Single(n => n.GetProperty("rule").GetString() == "END_PERFORM");
if (exit.GetProperty("text").GetString() != "EXIT PERFORM" ||
    display.GetProperty("text").GetString() != "DISPLAY 'BODY'" ||
    Array.IndexOf(nodes, loop) >= Array.IndexOf(nodes, exit) ||
    Array.IndexOf(nodes, exit) >= Array.IndexOf(nodes, display) ||
    Array.IndexOf(nodes, display) >= Array.IndexOf(nodes, end))
    throw new InvalidOperationException("Inline PERFORM no longer contains the expected exit and DISPLAY");

Console.WriteLine("FastParser language NuGet smoke OK");
Console.WriteLine(parser.Version);
Console.WriteLine(parser.LibraryPath);
