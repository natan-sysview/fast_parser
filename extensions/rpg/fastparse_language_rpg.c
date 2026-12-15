#include "tsmp.h"

#ifdef _WIN32
#define FASTPARSE_EXTENSION_API __declspec(dllexport)
#else
#define FASTPARSE_EXTENSION_API __attribute__((visibility("default")))
#endif

extern const TSLanguage *tree_sitter_rpg(void);

static const FastParseLanguageDescriptor FASTPARSE_RPG_LANGUAGE = {
    1u,
    "rpg",
    "IBM i ILE RPG",
    "tree_sitter_rpg",
    tree_sitter_rpg
};

FASTPARSE_EXTENSION_API const FastParseLanguageDescriptor *fastparse_language_extension_descriptor(void)
{
    return &FASTPARSE_RPG_LANGUAGE;
}
