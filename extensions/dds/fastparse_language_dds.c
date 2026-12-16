#include "tsmp.h"

#ifdef _WIN32
#define FASTPARSE_EXTENSION_API __declspec(dllexport)
#else
#define FASTPARSE_EXTENSION_API __attribute__((visibility("default")))
#endif

extern const TSLanguage *tree_sitter_dds(void);

static const FastParseLanguageDescriptor FASTPARSE_DDS_LANGUAGE = {
    1u, "dds", "IBM i Data Description Specifications", "tree_sitter_dds", tree_sitter_dds
};

FASTPARSE_EXTENSION_API const FastParseLanguageDescriptor *fastparse_language_extension_descriptor(void)
{
    return &FASTPARSE_DDS_LANGUAGE;
}
