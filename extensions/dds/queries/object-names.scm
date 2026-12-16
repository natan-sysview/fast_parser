(qualified_name qualifier: (_) @object.qualifier name: (_) @object.name)

(library_search policy: (library_list_selector) @object.library_list)

(library_search policy: (current_library_selector) @object.current_library)

(quoted_object_name) @object.quoted

(quoted_object_name (continued_quoted_object_name) @object.quoted_continued)
