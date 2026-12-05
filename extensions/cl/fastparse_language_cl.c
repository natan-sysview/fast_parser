#include "tsmp.h"

#ifdef _WIN32
#define FASTPARSE_EXTENSION_API __declspec(dllexport)
#else
#define FASTPARSE_EXTENSION_API __attribute__((visibility("default")))
#endif

extern const TSLanguage *tree_sitter_cl(void);

static const FastParseLanguageDescriptor FASTPARSE_CL_LANGUAGE = {
    1u,
    "cl",
    "IBM i Control Language",
    "tree_sitter_cl",
    tree_sitter_cl
};

FASTPARSE_EXTENSION_API const FastParseLanguageDescriptor *fastparse_language_extension_descriptor(void)
{
    return &FASTPARSE_CL_LANGUAGE;
}
