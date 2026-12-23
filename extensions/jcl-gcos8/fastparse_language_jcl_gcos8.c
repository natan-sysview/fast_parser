#include "tsmp.h"

#ifdef _WIN32
#define FASTPARSE_EXTENSION_API __declspec(dllexport)
#else
#define FASTPARSE_EXTENSION_API __attribute__((visibility("default")))
#endif

extern const TSLanguage *tree_sitter_jcl_gcos8(void);

static const FastParseLanguageDescriptor LANGUAGE = {
    1u, "jcl-gcos8", "GCOS 8 Job Control Language",
    "tree_sitter_jcl_gcos8", tree_sitter_jcl_gcos8
};

FASTPARSE_EXTENSION_API const FastParseLanguageDescriptor *fastparse_language_extension_descriptor(void)
{
    return &LANGUAGE;
}
