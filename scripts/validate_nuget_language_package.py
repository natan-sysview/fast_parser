#!/usr/bin/env python3
"""Validate a local FastParser language extension NuGet package."""

from __future__ import annotations

import argparse
import json
import os
import platform
import shutil
import subprocess
import tempfile
import zipfile
from pathlib import Path


SOURCE = "https://api.nuget.org/v3/index.json"

CL_PROGRAM = r'''using FastParse;

using var parser = new FastParseClient();
if (parser.LanguageAvailable("cl") || parser.LoadBundledLanguage("cl").Language != "cl" ||
    !parser.LanguageAvailable("cl"))
{
    throw new InvalidOperationException("CL must load from its extension package");
}

var source = System.Text.Encoding.UTF8.GetBytes(
    "PGM PARM(&RUN)\r\nIF (&RUN) THEN(TFRCTL PGM(QTEMP/NEXT) PARM(&RUN))\r\nENDPGM\r\n");
var options = new ParseOptions
{
    Language = "cl",
    Format = FastParseFormat.Binary,
    Normalization = FastParseNormalization.AutoSafe,
    Fields = FastParseField.Rule | FastParseField.Diagnostics | FastParseField.Text | FastParseField.ByteRange
};
var document = FastParseMessagePack.Decode(parser.ParseBytes(source, options).Data);
if (document.HasErrors != false || document.ErrorNodeCount != 0 || document.MissingNodeCount != 0 ||
    !document.Nodes.Any(node => node.Rule == "program_transfer"))
{
    throw new InvalidOperationException("CL MessagePack diagnostics or AST differed from the expected tree");
}

const string nationalVariable = "&SE\u00D1AL";
var nationalSource = System.Text.Encoding.UTF8.GetBytes(
    $"PGM PARM({nationalVariable})\r\nDCL VAR({nationalVariable}) TYPE(*LGL)\r\nENDPGM\r\n");
var nationalTree = FastParseMessagePack.Decode(parser.ParseBytes(nationalSource, options).Data);
var nationalBytes = System.Text.Encoding.UTF8.GetBytes(nationalVariable);
var variables = nationalTree.Nodes.Where(node => node.Rule == "variable").ToArray();
if (nationalTree.HasErrors != false || nationalTree.ErrorNodeCount != 0 || nationalTree.MissingNodeCount != 0 ||
    !nationalTree.Nodes.Any(node => node.Rule == "program_parameters") ||
    !nationalTree.Nodes.Any(node => node.Rule == "variable_declaration") ||
    variables.Length != 2 ||
    variables.Any(node => node.Text is null || !node.Text.AsSpan().SequenceEqual(nationalBytes) ||
        node.StartByte is not ulong start || node.EndByte is not ulong end || end < start ||
        !nationalSource.AsSpan((int)start, (int)(end - start)).SequenceEqual(nationalBytes)))
{
    throw new InvalidOperationException("CL did not preserve the spelling and range of a national variable");
}

var queryPath = Path.Combine(AppContext.BaseDirectory, "fastparse", "languages", "cl", "queries", "control-flow.scm");
var captureResult = parser.QueryBytes(source, File.ReadAllText(queryPath), new QueryOptions
{
    Language = "cl",
    Format = FastParseFormat.Json,
    Fields = FastParseField.CaptureName | FastParseField.Text
});
using var queryResult = captureResult.JsonDocument();
bool linked = queryResult.RootElement.GetProperty("matches").EnumerateArray().Any(match =>
{
    var captures = match.GetProperty("captures").EnumerateArray()
        .ToDictionary(capture => capture.GetProperty("name").GetString()!, capture => capture.GetProperty("text").GetString());
    return captures.GetValueOrDefault("if.condition") == "(&RUN)" &&
        captures.GetValueOrDefault("transfer.target") == "QTEMP/NEXT";
});
if (!linked || captureResult.Text.Contains("call.target", StringComparison.Ordinal))
{
    throw new InvalidOperationException("CL query did not link the conditional transfer correctly");
}

var invalid = System.Text.Encoding.UTF8.GetBytes("SNDUSRMSG MSG('Continue?') MSGRPY('Y')");
var bad = FastParseMessagePack.Decode(parser.ParseBytes(invalid, options).Data);
if (bad.HasErrors != true || (bad.ErrorNodeCount ?? 0) + (bad.MissingNodeCount ?? 0) == 0)
{
    throw new InvalidOperationException("CL failed to diagnose a literal reply receiver");
}

Console.WriteLine("FastParser language NuGet smoke OK");
Console.WriteLine(parser.Version);
Console.WriteLine(parser.LibraryPath);
'''

RPG_PROGRAM = r'''using FastParse;

using var parser = new FastParseClient();
if (parser.LanguageAvailable("rpg") || parser.LoadBundledLanguage("rpg").Language != "rpg" ||
    !parser.LanguageAvailable("rpg"))
{
    throw new InvalidOperationException("RPG must load from its extension package");
}

var options = new ParseOptions
{
    Language = "rpg",
    Format = FastParseFormat.Binary,
    Normalization = FastParseNormalization.AutoSafe,
    Fields = FastParseField.Rule | FastParseField.Diagnostics,
};

byte[] Check(string name, string source, params string[] rules)
{
    var bytes = System.Text.Encoding.UTF8.GetBytes(source);
    var document = FastParseMessagePack.Decode(parser.ParseBytes(bytes, options).Data);
    if (document.HasErrors != false || document.ErrorNodeCount != 0 || document.MissingNodeCount != 0 ||
        rules.Any(rule => !document.Nodes.Any(node => node.Rule == rule)))
    {
        throw new InvalidOperationException($"{name}: unexpected MessagePack tree or diagnostics");
    }
    return bytes;
}

Check("Fixed RPGLE", "     Ddue              S               D   DATFMT(*MDY&)\r\n" +
    "     C                   EVAL      RESULT = %UCS2(NAME :\r\n" +
    "     C                             *UTF16)\r\n",
    "definition_date_format", "ucs2_conversion_arguments");
Check("Free RPGLE", "**FREE\ndcl-s due date(*ISO-);\n" +
    "buffer = %CHAR(due : *ISO0);\n", "date_format", "character_conversion_arguments");
var copybook = Check("COPYILE", "**FREE\r\n/SET CCSID(*CHAR:37) DATFMT(*YMD-)\r\n" +
    "dcl-s due date;\r\n/RESTORE CCSID(*CHAR) DATFMT\r\n",
    "compiler_set_defaults", "default_date_format", "compiler_restore_defaults");

var queryPath = Path.Combine(AppContext.BaseDirectory, "fastparse", "languages", "rpg", "queries", "references.scm");
var sql = Check("Embedded Db2 SQL", """
    **FREE
    exec sql insert into LAB.DEFAULT_LOG default values;
    exec sql merge into LAB.DST D using (select ID from LAB.INPUT) I on D.ID = I.ID
      when not matched then insert (ID) values (I.ID);
    exec sql select ID into :id from LAB.DST
      where exists (select 1 from LAB.OTHER);
    """, "sql_default_values", "sql_merge_branch", "sql_subquery", "sql_exists_predicate");
using var sqlResult = parser.QueryBytes(sql, File.ReadAllText(queryPath), new QueryOptions
{
    Language = "rpg",
    Format = FastParseFormat.Json,
    Fields = FastParseField.CaptureName | FastParseField.Text,
}).JsonDocument();
var sqlCaptures = sqlResult.RootElement.GetProperty("matches").EnumerateArray()
    .SelectMany(match => match.GetProperty("captures").EnumerateArray())
    .Select(capture => (capture.GetProperty("name").GetString(), capture.GetProperty("text").GetString()))
    .ToHashSet();
if (!sqlCaptures.Contains(("sql.read_table", "LAB.INPUT")) ||
    !sqlCaptures.Contains(("sql.read_table", "LAB.OTHER")) ||
    !sqlCaptures.Contains(("sql.write_table", "LAB.DEFAULT_LOG")) ||
    !sqlCaptures.Contains(("sql.write_table", "LAB.DST")))
{
    throw new InvalidOperationException("RPG SQL queries lost a nested read or write dependency");
}
var captureResult = parser.QueryBytes(copybook, File.ReadAllText(queryPath), new QueryOptions
{
    Language = "rpg",
    Format = FastParseFormat.Json,
    Fields = FastParseField.CaptureName | FastParseField.Text,
});
using var queryResult = captureResult.JsonDocument();
bool linked = queryResult.RootElement.GetProperty("matches").EnumerateArray().Any(match =>
{
    var captures = match.GetProperty("captures").EnumerateArray()
        .ToDictionary(capture => capture.GetProperty("name").GetString()!, capture => capture.GetProperty("text").GetString());
    return captures.GetValueOrDefault("default_format.name") == "*YMD" &&
        captures.GetValueOrDefault("default_format.separator") == "-";
});
if (!linked)
{
    throw new InvalidOperationException("RPG query did not return the copybook's format and separator together");
}

var invalid = "**FREE\ndcl-s due date(*HMS:);\n"u8.ToArray();
var bad = FastParseMessagePack.Decode(parser.ParseBytes(invalid, options).Data);
if (bad.HasErrors != true || (bad.ErrorNodeCount ?? 0) + (bad.MissingNodeCount ?? 0) == 0)
{
    throw new InvalidOperationException("RPG did not diagnose an invalid date format");
}

var diagnostics = parser.ParseBytes(invalid, new ParseOptions
{
    Language = "rpg",
    Format = FastParseFormat.Diagnostics,
});
using var diagnosticsJson = diagnostics.JsonDocument();
if (!diagnosticsJson.RootElement.GetProperty("hasErrors").GetBoolean() ||
    diagnosticsJson.RootElement.TryGetProperty("nodes", out _))
{
    throw new InvalidOperationException("RPG diagnostics-only output is incorrect");
}

Console.WriteLine("FastParser language NuGet smoke OK");
Console.WriteLine(parser.Version);
Console.WriteLine(parser.LibraryPath);
'''

DDS_PROGRAM = r'''using FastParse;

using var parser = new FastParseClient();
if (parser.LanguageAvailable("dds") || parser.LoadBundledLanguage("dds").Language != "dds" ||
    !parser.LanguageAvailable("dds"))
{
    throw new InvalidOperationException("DDS must load from its extension package");
}

var options = new ParseOptions
{
    Language = "dds",
    Format = FastParseFormat.Binary,
    Fields = FastParseField.Rule | FastParseField.Diagnostics | FastParseField.FieldName,
};

byte[] Check(string name, string source, params string[] rules)
{
    var bytes = System.Text.Encoding.UTF8.GetBytes(source);
    var tree = FastParseMessagePack.Decode(parser.ParseBytes(bytes, options).Data);
    if (tree.HasErrors != false || tree.ErrorNodeCount != 0 || tree.MissingNodeCount != 0 ||
        rules.Any(rule => !tree.Nodes.Any(node => node.Rule == rule)))
    {
        throw new InvalidOperationException($"{name}: unexpected MessagePack tree or diagnostics");
    }
    return bytes;
}

Check("PF", "00002A          R TESTFMT\n" +
    "     A            AMOUNT         7P 2       TEXT('Amount')\n" +
    "     A          K AMOUNT\n",
    "packed_decimal_type", "description_literal", "key_definition");
Check("LF", "     A          R RECORD\r\n" +
    "     A                                      PFILE(BASE OTHER)\r\n" +
    "     A          S SKU                       COMP(NE 'X')\r\n",
    "physical_file_keyword", "not_equal_to");
var display = Check("DSPF", "     A          R SCREEN\r\n" +
    "     A            ENTRY         10A  I  1  2DSPATR(H-\r\n" +
    "     A                                      I RI)\r\n",
    "display_location", "high_intensity", "reverse_image", "continued_display_attribute");

string queryDir = Path.Combine(AppContext.BaseDirectory, "fastparse", "languages", "dds", "queries");
var captures = parser.QueryBytes(display, File.ReadAllText(Path.Combine(queryDir, "display-attributes.scm")),
    new QueryOptions
    {
        Language = "dds",
        Format = FastParseFormat.Json,
        Fields = FastParseField.CaptureName | FastParseField.Text,
    });
using var query = captures.JsonDocument();
var items = query.RootElement.GetProperty("matches").EnumerateArray()
    .SelectMany(match => match.GetProperty("captures").EnumerateArray()).ToList();
bool Captured(string name, string value) => items.Any(item =>
    item.GetProperty("name").GetString() == name && item.GetProperty("text").GetString() == value);
var physical = "H-\r\n     A                                      I";
if (!Captured("display_attribute.kind", physical) ||
    !Captured("display_attribute.continued", physical) ||
    !Captured("display_attribute.kind", "RI"))
{
    throw new InvalidOperationException("DDS did not preserve the continued attribute in QueryBytes");
}

var invalid = "     A          R SCREEN\n     A            ENTRY         10A  I  1  2DSPATR(BAD)\n"u8.ToArray();
var diagnostics = parser.ParseBytes(invalid, new ParseOptions
{
    Language = "dds",
    Format = FastParseFormat.Diagnostics,
});
using var issues = diagnostics.JsonDocument();
if (!issues.RootElement.GetProperty("hasErrors").GetBoolean() ||
    issues.RootElement.TryGetProperty("nodes", out _))
{
    throw new InvalidOperationException("DDS diagnostics-only output is incorrect");
}

Console.WriteLine("FastParser language NuGet smoke OK");
Console.WriteLine(parser.Version);
Console.WriteLine(parser.LibraryPath);
'''

PYTHON_PROGRAM = r'''using FastParse;

using var parser = new FastParseClient();

var load = parser.LoadBundledLanguage("python");
if (load.Language != "python" || !parser.LanguageAvailable("python"))
{
    throw new InvalidOperationException("FastParser.Language.Python load smoke failed");
}

var json = parser.ParseText(
    "def hello(name):\n    return name\n",
    new ParseOptions
    {
        Language = "python",
        Format = FastParseFormat.Json,
        IncludeRules = "function_definition",
        Fields = FastParseField.Rule | FastParseField.Text | FastParseField.ByteRange
    });

if (json.NodeCount != 1 || !json.Text.Contains("function_definition", StringComparison.Ordinal))
{
    throw new InvalidOperationException("FastParser.Language.Python JSON smoke failed");
}

var diagnostics = parser.ParseText(
    "def broken(\n",
    new ParseOptions
    {
        Language = "python",
        Format = FastParseFormat.Diagnostics
    });

using var diagnosticsDocument = diagnostics.JsonDocument();
if (diagnosticsDocument.RootElement.TryGetProperty("nodes", out _) ||
    !diagnosticsDocument.RootElement.GetProperty("hasErrors").GetBoolean())
{
    throw new InvalidOperationException("FastParser.Language.Python diagnostics smoke failed");
}

Console.WriteLine("FastParser language NuGet smoke OK");
Console.WriteLine(parser.Version);
Console.WriteLine(parser.LibraryPath);
'''

JAVA_FRAMEWORKS_PROGRAM = r'''using FastParse;

using var parser = new FastParseClient();

var load = parser.LoadBundledLanguage("java-frameworks");
if (load.Language != "java-frameworks" || !parser.LanguageAvailable("java-frameworks"))
{
    throw new InvalidOperationException("FastParser.Language.JavaFrameworks load smoke failed");
}

var source = "import org.springframework.stereotype.Service;\n@Service class Demo { void x(){ org.springframework.jdbc.core.JdbcTemplate t; } }\n";
var json = parser.ParseText(
    source,
    new ParseOptions
    {
        Language = "java-frameworks",
        Format = FastParseFormat.Json,
        Fields = FastParseField.Rule | FastParseField.Text | FastParseField.ByteRange
    });

if (json.NodeCount == 0 || !json.Text.Contains("program", StringComparison.Ordinal))
{
    throw new InvalidOperationException("FastParser.Language.JavaFrameworks JSON smoke failed");
}

var queryPath = Path.Combine(AppContext.BaseDirectory, "fastparse", "languages", "java-frameworks", "queries", "frameworks.scm");
if (!File.Exists(queryPath))
{
    throw new InvalidOperationException($"Framework query was not copied to output: {queryPath}");
}

var query = File.ReadAllText(queryPath);
var captures = parser.QueryText(
    source,
    query,
    new QueryOptions
    {
        Language = "java-frameworks",
        Format = FastParseFormat.Stats,
        Fields = FastParseField.CaptureName
    });

if (captures.NodeCount == 0)
{
    throw new InvalidOperationException("FastParser.Language.JavaFrameworks query smoke failed");
}

var diagnostics = parser.ParseText(
    "class Broken {",
    new ParseOptions
    {
        Language = "java-frameworks",
        Format = FastParseFormat.Diagnostics
    });

using var diagnosticsDocument = diagnostics.JsonDocument();
if (!diagnosticsDocument.RootElement.GetProperty("hasErrors").GetBoolean())
{
    throw new InvalidOperationException("FastParser.Language.JavaFrameworks diagnostics smoke failed");
}

Console.WriteLine("FastParser language NuGet smoke OK");
Console.WriteLine(parser.Version);
Console.WriteLine(parser.LibraryPath);
'''

JAVASWING_PROGRAM = r'''using FastParse;

using var parser = new FastParseClient();

var load = parser.LoadBundledLanguage("javaswing");
if (load.Language != "javaswing" || !parser.LanguageAvailable("javaswing"))
{
    throw new InvalidOperationException("FastParser.Language.JavaSwing load smoke failed");
}

var source = """
import javax.swing.*;
class Demo extends JFrame {
    JButton button = new JButton("OK");
    void build() {
        JPanel panel = new JPanel();
        panel.add(button);
    }
}
""";

var json = parser.ParseText(
    source,
    new ParseOptions
    {
        Language = "javaswing",
        Format = FastParseFormat.Json,
        IncludeRules = "javaswing_screen|javaswing_component_creation|javaswing_component_field|javaswing_container_add",
        Fields = FastParseField.Rule | FastParseField.Text | FastParseField.ByteRange
    });

if (json.NodeCount == 0 || !json.Text.Contains("javaswing_", StringComparison.Ordinal))
{
    throw new InvalidOperationException("FastParser.Language.JavaSwing JSON smoke failed");
}

var queryPath = Path.Combine(AppContext.BaseDirectory, "fastparse", "languages", "javaswing", "queries", "swing.scm");
if (!File.Exists(queryPath))
{
    throw new InvalidOperationException($"Swing query was not copied to output: {queryPath}");
}

var query = File.ReadAllText(queryPath);
var captures = parser.QueryTextSummary(
    source,
    query,
    new QueryOptions
    {
        Language = "javaswing",
        Format = FastParseFormat.Stats,
        Fields = FastParseField.CaptureName
    });

if (captures.NodeCount == 0)
{
    throw new InvalidOperationException("FastParser.Language.JavaSwing query smoke failed");
}

var diagnostics = parser.ParseText(
    "class Broken {",
    new ParseOptions
    {
        Language = "javaswing",
        Format = FastParseFormat.Diagnostics
    });

using var diagnosticsDocument = diagnostics.JsonDocument();
if (!diagnosticsDocument.RootElement.GetProperty("hasErrors").GetBoolean())
{
    throw new InvalidOperationException("FastParser.Language.JavaSwing diagnostics smoke failed");
}

Console.WriteLine("FastParser language NuGet smoke OK");
Console.WriteLine(parser.Version);
Console.WriteLine(parser.LibraryPath);
'''


COBOL_PROGRAM = r'''using System.Text;
using FastParse;

using var parser = new FastParseClient();

var load = parser.LoadBundledLanguage("cobol");
if (load.Language != "cobol" || !parser.LanguageAvailable("cobol"))
{
    throw new InvalidOperationException("FastParser.Language.Cobol load smoke failed");
}

var source = """
       IDENTIFICATION DIVISION.
       PROGRAM-ID. HELLO.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 WS-NAME PIC X(10) VALUE 'CARLOS'.
       PROCEDURE DIVISION.
           DISPLAY WS-NAME.
           EXEC SQL
              COMMIT
           END-EXEC.
           GOBACK.
       END PROGRAM HELLO.
""";

var json = parser.ParseText(
    source,
    new ParseOptions
    {
        Language = "cobol",
        Format = FastParseFormat.Json,
        IncludeRules = "program_definition|exec_sql_statement|display_statement",
        Fields = FastParseField.Rule | FastParseField.Text | FastParseField.ByteRange
    });

if (json.NodeCount == 0 ||
    !json.Text.Contains("program_definition", StringComparison.Ordinal) ||
    !json.Text.Contains("exec_sql_statement", StringComparison.Ordinal))
{
    throw new InvalidOperationException("FastParser.Language.Cobol JSON smoke failed");
}

var diagnostics = parser.ParseText(
    source,
    new ParseOptions
    {
        Language = "cobol",
        Format = FastParseFormat.Diagnostics
    });

using var diagnosticsDocument = diagnostics.JsonDocument();
if (diagnosticsDocument.RootElement.GetProperty("hasErrors").GetBoolean())
{
    throw new InvalidOperationException("FastParser.Language.Cobol diagnostics smoke found errors");
}

var ebcdicCopybook = Convert.FromHexString("40404040404040F0F140D9C5C760E3C5D3C1F0F14B0D254040404040404040404040F0F240E2C4E3D4D6E5D4E3D640D7C9C340E74DF1F05D4B0D25");
var ebcdicDiagnostics = parser.ParseBytes(
    ebcdicCopybook,
    new ParseOptions
    {
        Language = "cobol",
        Format = FastParseFormat.Diagnostics,
        Normalization = FastParseNormalization.AutoSafe
    });

using var ebcdicDocument = ebcdicDiagnostics.JsonDocument();
if (ebcdicDocument.RootElement.GetProperty("hasErrors").GetBoolean())
{
    throw new InvalidOperationException("FastParser.Language.Cobol EBCDIC diagnostics smoke found errors");
}

var tabbedCopybook = Encoding.UTF8.GetBytes("       01 RCX11.\n\t 02 FCX11-CDEMP               PIC 9(02).\n");
var tabbedDiagnostics = parser.ParseBytes(
    tabbedCopybook,
    new ParseOptions
    {
        Language = "cobol",
        Format = FastParseFormat.Diagnostics,
        Normalization = FastParseNormalization.AutoSafe
    });

using var tabbedDocument = tabbedDiagnostics.JsonDocument();
if (tabbedDocument.RootElement.GetProperty("hasErrors").GetBoolean())
{
    throw new InvalidOperationException("FastParser.Language.Cobol tab-expanded diagnostics smoke found errors");
}

void AssertAutoSafeCobolClean(string name, string text)
{
    var result = parser.ParseBytes(
        Encoding.UTF8.GetBytes(text),
        new ParseOptions
        {
            Language = "cobol",
            Format = FastParseFormat.Diagnostics,
            Normalization = FastParseNormalization.AutoSafe
        });

    using var document = result.JsonDocument();
    if (document.RootElement.GetProperty("hasErrors").GetBoolean())
    {
        throw new InvalidOperationException($"FastParser.Language.Cobol fixed-layout normalization smoke failed: {name}");
    }
}

AssertAutoSafeCobolClean("left-shifted program", """
 IDENTIFICATION DIVISION.
 PROGRAM-ID. KNORRBK.
 DATA DIVISION.
 WORKING-STORAGE SECTION.
 01 WS-A PIC X.
 PROCEDURE DIVISION.
     GOBACK.
""");

AssertAutoSafeCobolClean("perform thru before paragraph", """
       IDENTIFICATION DIVISION.
       PROGRAM-ID. PCL.
       PROCEDURE DIVISION.
       INICIO-PROGRAMA.
           PERFORM 000-TELA        THRU 000-SAI
      *
       010-INICIALIZACAO.
           GOBACK.
       000-TELA.
           EXIT.
       000-SAI.
           EXIT.
""");

AssertAutoSafeCobolClean("continuation to target", """
       IDENTIFICATION DIVISION.
       PROGRAM-ID. VCP.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 MSGTXT PIC X(80).
       PROCEDURE DIVISION.
           IF MSGTXT = SPACES THEN
              MOVE 'IDENTIFICADOR (,991) NAO FOI INFORMADO'
      -                             TO MSGTXT
           ELSE
              GOBACK.
""");

Console.WriteLine("FastParser language NuGet smoke OK");
Console.WriteLine(parser.Version);
Console.WriteLine(parser.LibraryPath);
'''

PLSQL_PROGRAM = r'''using FastParse;

using var parser = new FastParseClient();

var load = parser.LoadBundledLanguage("plsql");
if (load.Language != "plsql" || !parser.LanguageAvailable("plsql"))
{
    throw new InvalidOperationException("FastParser.Language.Plsql load smoke failed");
}

var source = "CREATE TABLE demo_table (id NUMBER PRIMARY KEY, name VARCHAR2(40));";
var json = parser.ParseText(
    source,
    new ParseOptions
    {
        Language = "plsql",
        Format = FastParseFormat.Json,
        IncludeRules = "create_table",
        Fields = FastParseField.Rule | FastParseField.Text | FastParseField.ByteRange
    });

if (json.NodeCount != 1 || !json.Text.Contains("create_table", StringComparison.Ordinal))
{
    throw new InvalidOperationException("FastParser.Language.Plsql JSON smoke failed");
}

var diagnostics = parser.ParseText(
    "CREATE TABLE broken_table (id NUMBER",
    new ParseOptions
    {
        Language = "plsql",
        Format = FastParseFormat.Diagnostics
    });

using var diagnosticsDocument = diagnostics.JsonDocument();
if (!diagnosticsDocument.RootElement.GetProperty("hasErrors").GetBoolean())
{
    throw new InvalidOperationException("FastParser.Language.Plsql diagnostics smoke failed");
}

static void AssertPlSqlClean(FastParseClient parser, string name, string source)
{
    var result = parser.ParseText(
        source,
        new ParseOptions
        {
            Language = "plsql",
            Format = FastParseFormat.Diagnostics
        });
    using var document = result.JsonDocument();
    var root = document.RootElement;
    if (root.GetProperty("hasErrors").GetBoolean() ||
        root.GetProperty("errorNodeCount").GetInt32() != 0 ||
        root.GetProperty("missingNodeCount").GetInt32() != 0)
    {
        throw new InvalidOperationException($"FastParser.Language.Plsql regression failed for {name}: {root}");
    }
}

static void AssertPlSqlDirty(FastParseClient parser, string name, string source)
{
    var result = parser.ParseText(
        source,
        new ParseOptions
        {
            Language = "plsql",
            Format = FastParseFormat.Diagnostics
        });
    using var document = result.JsonDocument();
    var root = document.RootElement;
    if (!root.GetProperty("hasErrors").GetBoolean() ||
        root.GetProperty("errorNodeCount").GetInt32() == 0)
    {
        throw new InvalidOperationException($"FastParser.Language.Plsql expected diagnostics for {name}: {root}");
    }
}

AssertPlSqlClean(parser, "bare reraises", "BEGIN NULL; EXCEPTION WHEN OTHERS THEN RAISE; END; /");
AssertPlSqlClean(parser, "labelled EXIT", "BEGIN <<outer_loop>> LOOP LOOP EXIT outer_loop WHEN x=1; END LOOP; END LOOP outer_loop; END; /");
AssertPlSqlClean(parser, "labelled CONTINUE", "BEGIN <<outer_loop>> LOOP LOOP CONTINUE outer_loop; END LOOP; END LOOP outer_loop; END; /");
AssertPlSqlClean(parser, "export quote wrapped package", """
"
CREATE OR REPLACE PACKAGE "SAR"."PKG_TEST" IS
  PROCEDURE p;
END PKG_TEST;
 "
""");
var cursorSource = "CREATE PACKAGE p IS " +
    "CURSOR c IS WITH d AS (SELECT app.workday(1) d FROM dual ORDER BY d), " +
    "m AS (SELECT app.next_workday(2) d FROM dual) SELECT d FROM d; " +
    "CURSOR c2 IS SELECT x FROM t; END; /";
AssertPlSqlClean(parser, "package cursor CTE order by", cursorSource);
var cursorResult = parser.ParseText(cursorSource, new ParseOptions
{
    Language = "plsql",
    Format = FastParseFormat.Json,
    IncludeRules = "cursor_definition|ref_call|legacy_package_spec_cursor_definition_blob",
    Fields = FastParseField.Rule | FastParseField.Text | FastParseField.Range
});
using var cursorDocument = cursorResult.JsonDocument();
var cursorNodes = cursorDocument.RootElement.GetProperty("nodes").EnumerateArray().ToArray();
if (cursorNodes.Count(node => node.GetProperty("rule").GetString() == "cursor_definition") != 2 ||
    cursorNodes.Any(node => node.GetProperty("rule").GetString() == "legacy_package_spec_cursor_definition_blob") ||
    !cursorNodes.Any(node => node.GetProperty("rule").GetString() == "ref_call" &&
        node.GetProperty("text").GetString() == "app.workday(1)") ||
    !cursorNodes.Any(node => node.GetProperty("rule").GetString() == "ref_call" &&
        node.GetProperty("text").GetString() == "app.next_workday(2)"))
{
    throw new InvalidOperationException("FastParser.Language.Plsql cursor structure smoke failed");
}
AssertPlSqlDirty(parser, "malformed grant quote", "GRANT SELECT ON CORPO.SIM_CONFIGURACION_KYC TO REPORTES';\nGRANT SELECT ON CORPO.SIM_CONFIGURACION_KYC TO APP;");

Console.WriteLine("FastParser language NuGet smoke OK");
Console.WriteLine(parser.Version);
Console.WriteLine(parser.LibraryPath);
'''


JCL_GCOS8_PROGRAM = r'''using System.Text;
using FastParse;

const string language = "jcl-gcos8";
using var parser = new FastParseClient();
if (parser.LanguageAvailable(language) ||
    parser.LoadBundledLanguage(language).Language != language ||
    !parser.LanguageAvailable(language))
{
    throw new InvalidOperationException("GCOS 8 JCL must load from the extension package");
}

const string job = """
    $ IDENT SAMPLE,DEMO
    $ OPTION CBL74,RELMEM,NOMAP
    $ SELECT DEMO/OBJECTS/APP
    $ EXECUTE
    $ PRMFL A1,Q,A,/DEMO
    $ FILE S3,SITE,200R
    $ SYSOUT L1,ORG,,CUSTOM
    $ ENDJOB
    """;
var source = Encoding.UTF8.GetBytes(job.ReplaceLineEndings("\r\n") + "\r\n");
using var diagnostics = parser.ParseBytes(source, new ParseOptions
{
    Language = language,
    Format = FastParseFormat.Diagnostics,
}).JsonDocument();
var diagnosticsRoot = diagnostics.RootElement;
if (diagnosticsRoot.GetProperty("hasErrors").GetBoolean() ||
    diagnosticsRoot.GetProperty("errorNodeCount").GetInt32() != 0 ||
    diagnosticsRoot.GetProperty("missingNodeCount").GetInt32() != 0)
{
    throw new InvalidOperationException("Unexpected GCOS 8 JCL diagnostics");
}

var queryPath = Path.Combine(AppContext.BaseDirectory, "fastparse", "languages", language,
    "queries", "open_operands.scm");
using var queried = parser.QueryBytes(source, File.ReadAllText(queryPath), new QueryOptions
{
    Language = language,
    Format = FastParseFormat.Json,
    Fields = FastParseField.CaptureName | FastParseField.Text,
}).JsonDocument();
var captures = queried.RootElement.GetProperty("matches").EnumerateArray()
    .SelectMany(match => match.GetProperty("captures").EnumerateArray())
    .Select(capture => (capture.GetProperty("name").GetString(), capture.GetProperty("text").GetString()))
    .ToHashSet();
if (!captures.Contains(("sysout.position_four", "CUSTOM")) ||
    !captures.Contains(("file.named", "SITE")) ||
    !captures.Contains(("prmfl.unverified", "A")) ||
    !captures.Contains(("loader.memory_release", "RELMEM")))
{
    throw new InvalidOperationException("GCOS 8 JCL changed a written operand or its role");
}

Console.WriteLine("FastParser language NuGet smoke OK");
'''


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description="Validate a FastParser.Language.* package from local nupkgs.")
    parser.add_argument("--core-package", type=Path, required=True)
    parser.add_argument("--language-package", type=Path, required=True)
    parser.add_argument("--version", required=True)
    parser.add_argument("--core-version", help="FastParser dependency version. Defaults to --version.")
    parser.add_argument("--language", default="python")
    parser.add_argument("--require-all-rids", action="store_true")
    return parser.parse_args()


def run_command(command: list[str], *, env: dict[str, str]) -> subprocess.CompletedProcess[str]:
    completed = subprocess.run(
        command,
        env=env,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
    )
    if completed.returncode != 0:
        raise RuntimeError(f"command failed ({completed.returncode}): {' '.join(command)}\n{completed.stdout}")
    return completed


def package_language_name(language: str) -> str:
    if native_language_name(language) == "javaswing":
        return "JavaSwing"
    return "".join(part.capitalize() for part in language.replace("-", "_").split("_"))


def native_language_name(language: str) -> str:
    return language.strip().lower().replace("-", "_")


def native_file(language: str, rid: str) -> str:
    native = native_language_name(language)
    if rid.startswith("win-"):
        return f"fastparse_language_{native}.dll"
    if rid.startswith("osx-"):
        return f"libfastparse_language_{native}.dylib"
    return f"libfastparse_language_{native}.so"


def current_rid() -> str:
    system = platform.system()
    machine = platform.machine().lower()
    if machine in {"x86_64", "amd64"}:
        arch = "x64"
    elif machine in {"arm64", "aarch64"}:
        arch = "arm64"
    else:
        arch = machine
    if system == "Darwin":
        return f"osx-{arch}"
    if system == "Windows":
        return f"win-{arch}"
    return f"linux-{arch}"


def smoke_framework(env: dict[str, str]) -> str:
    completed = run_command(["dotnet", "--list-sdks"], env=env)
    majors = []
    for line in completed.stdout.splitlines():
        version = line.split()[0] if line.split() else ""
        major = version.split(".", 1)[0]
        if major.isdigit():
            majors.append(int(major))
    if 9 in majors:
        return "net9.0"
    if 10 in majors:
        return "net10.0"
    if 8 in majors:
        return "net8.0"
    return "net9.0"


def cobol_gcos8_program() -> str:
    return Path(__file__).with_name("smoke").joinpath("cobol_gcos8.cs").read_text(encoding="utf-8")


def prepend_introspection_check(program: str, language: str) -> str:
    using_block, separator, body = program.partition("\n\n")
    if not separator:
        raise ValueError("smoke program must begin with a using-directive block")
    check = f'''var grammarIntrospectionPath = Path.Combine(
    AppContext.BaseDirectory,
    "fastparse",
    "languages",
    "{language}",
    "grammar",
    "introspection.json");
if (!File.Exists(grammarIntrospectionPath))
{{
    throw new InvalidOperationException($"Grammar introspection was not copied to output: {{grammarIntrospectionPath}}");
}}
using (var grammarIntrospection = System.Text.Json.JsonDocument.Parse(File.ReadAllText(grammarIntrospectionPath)))
{{
    var root = grammarIntrospection.RootElement;
    if (root.GetProperty("format").GetString() != "fastparse-grammar-introspection" ||
        root.GetProperty("extension").GetProperty("language").GetString() != "{language}")
    {{
        throw new InvalidOperationException("Grammar introspection identity is invalid");
    }}
}}

'''
    return using_block + separator + check + body


def validate_package_layout(language_package: Path, language: str, require_all_rids: bool) -> None:
    package_name = package_language_name(language)
    required = {
        "README.md",
        f"contentFiles/any/any/fastparse/languages/{language}/manifest.json",
        f"contentFiles/any/any/fastparse/languages/{language}/grammar/introspection.json",
        f"buildTransitive/FastParser.Language.{package_name}.targets",
    }
    rids = ("linux-x64", "osx-arm64", "osx-x64", "win-x64") if require_all_rids else (current_rid(),)
    for rid in rids:
        required.add(f"runtimes/{rid}/native/{native_file(language, rid)}")
    if language == "java-frameworks":
        required.add(f"contentFiles/any/any/fastparse/languages/{language}/queries/frameworks.scm")
    if language == "javaswing":
        required.add(f"contentFiles/any/any/fastparse/languages/{language}/queries/swing.scm")
    if language == "cl":
        for query in ("control-flow.scm", "branch-ownership.scm"):
            required.add(f"contentFiles/any/any/fastparse/languages/cl/queries/{query}")
    if language == "rpg":
        for query in ("references.scm", "highlights.scm"):
            required.add(f"contentFiles/any/any/fastparse/languages/rpg/queries/{query}")
    if language == "dds":
        for query in ("dependencies.scm", "display-attributes.scm"):
            required.add(f"contentFiles/any/any/fastparse/languages/dds/queries/{query}")
    if language == "jcl-gcos8":
        required.add("contentFiles/any/any/fastparse/languages/jcl-gcos8/queries/open_operands.scm")
    if language == "cobol-gcos8":
        required.add("contentFiles/any/any/fastparse/languages/cobol-gcos8/queries/gcos8.scm")
    introspection_name = f"contentFiles/any/any/fastparse/languages/{language}/grammar/introspection.json"
    with zipfile.ZipFile(language_package) as zf:
        names = set(zf.namelist())
        descriptor = json.loads(zf.read(introspection_name)) if introspection_name in names else None
        if language in {"cl", "rpg", "dds", "jcl-gcos8", "cobol-gcos8"}:
            manifest_name = f"contentFiles/any/any/fastparse/languages/{language}/manifest.json"
            if manifest_name in names:
                platforms = set(json.loads(zf.read(manifest_name))["platforms"])
                assets = {
                    entry.split("/")[1] for entry in names
                    if entry.startswith("runtimes/") and "/native/" in entry
                }
                if platforms != assets:
                    raise AssertionError(f"{language} manifest platforms do not match the packaged native assets")
    missing = sorted(required - names)
    if missing:
        raise AssertionError(f"language NuGet package missing entries: {', '.join(missing)}")
    if not isinstance(descriptor, dict) or descriptor.get("format") != "fastparse-grammar-introspection":
        raise AssertionError("language NuGet package has an invalid grammar introspection descriptor")
    if descriptor.get("extension", {}).get("language") != language:
        raise AssertionError("language NuGet package grammar descriptor has the wrong language")


def main() -> int:
    args = parse_args()
    core_version = args.core_version or args.version
    core_package = args.core_package.resolve()
    language_package = args.language_package.resolve()
    if not core_package.is_file():
        raise FileNotFoundError(core_package)
    if not language_package.is_file():
        raise FileNotFoundError(language_package)
    validate_package_layout(language_package, args.language, args.require_all_rids)

    print("Local language NuGet smoke environment", flush=True)
    print(f"  Python  : {platform.python_version()} {platform.platform()}", flush=True)
    print(f"  Machine : {platform.machine()}", flush=True)
    dotnet_info = run_command(["dotnet", "--info"], env=os.environ.copy())
    print(dotnet_info.stdout, flush=True)

    with tempfile.TemporaryDirectory(prefix="fastparser-language-nuget-smoke-") as temp:
        temp_dir = Path(temp)
        package_source = temp_dir / "packages"
        package_source.mkdir()
        shutil.copy2(core_package, package_source / core_package.name)
        shutil.copy2(language_package, package_source / language_package.name)

        project_dir = temp_dir / "consumer"
        env = os.environ.copy()
        env["NUGET_PACKAGES"] = str(temp_dir / "global-packages")
        env.pop("FASTPARSE_LIBRARY_PATH", None)
        env.pop("TSMP_LIBRARY_PATH", None)
        env.pop(f"FASTPARSE_LANGUAGE_{native_language_name(args.language).upper()}_PATH", None)

        run_command(
            ["dotnet", "new", "console", "--framework", smoke_framework(env), "--output", str(project_dir)],
            env=env,
        )
        project = str(project_dir / "consumer.csproj")
        run_command(
            ["dotnet", "add", project, "package", "FastParser", "--version", core_version, "--source", str(package_source)],
            env=env,
        )
        run_command(
            [
                "dotnet",
                "add",
                project,
                "package",
                f"FastParser.Language.{package_language_name(args.language)}",
                "--version",
                args.version,
                "--source",
                str(package_source),
            ],
            env=env,
        )
        if args.language == "cl":
            program = CL_PROGRAM
        elif args.language == "rpg":
            program = RPG_PROGRAM
        elif args.language == "dds":
            program = DDS_PROGRAM
        elif args.language == "jcl-gcos8":
            program = JCL_GCOS8_PROGRAM
        elif args.language == "cobol-gcos8":
            program = cobol_gcos8_program()
        elif args.language == "java-frameworks":
            program = JAVA_FRAMEWORKS_PROGRAM
        elif args.language == "javaswing":
            program = JAVASWING_PROGRAM
        elif args.language == "cobol":
            program = COBOL_PROGRAM
        elif args.language == "plsql":
            program = PLSQL_PROGRAM
        else:
            program = PYTHON_PROGRAM
        (project_dir / "Program.cs").write_text(
            prepend_introspection_check(program, args.language), encoding="utf-8"
        )
        completed = run_command(["dotnet", "run", "--project", project], env=env)
        if "FastParser language NuGet smoke OK" not in completed.stdout:
            raise AssertionError(f"language NuGet smoke failed:\n{completed.stdout}")

    print(f"Validated local language NuGet package: {language_package}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
