#include "data.h"
#include "text_editor.h"
#include "syntax_highlighting.h"

char *C_HL_extensions[] = { ".c", ".h", ".cpp", NULL };
char *C_HL_keywords[] = {
	"switch", "if", "while", "for", "break", "continue", "return", "else",
	"struct", "union", "typedef", "static", "enum", "class", "case",
	"int|", "long|", "double|", "float|", "char|", "unsigned|", "signed|",
	"void|", NULL
};

char *PY_HL_extensions[] = { ".py", NULL };
char *PY_HL_keywords[] = {
	"def", "class", "if", "elif", "else", "while", "for", "break", "continue",
	"return", "try", "except", "finally", "raise", "import", "from", "as",
	"with", "pass", "yield", "in", "is", "not", "and", "or", "lambda",
	"global", "nonlocal", "assert", "del",
	"True|", "False|", "None|", NULL
};

struct editorSyntax HLDB[] = {
	{
	"c",
	C_HL_extensions,
	C_HL_keywords,
	"//", "/*", "*/",
	HL_HIGHLIGHT_NUMBERS | HL_HIGHLIGHT_STRINGS
	},
	{
	"py",
	PY_HL_extensions,
	PY_HL_keywords,
	"#", NULL, NULL,
	HL_HIGHLIGHT_NUMBERS | HL_HIGHLIGHT_STRINGS
	}
};

#define HLDB_ENTRIES (sizeof(HLDB) / sizeof(HLDB[0]))