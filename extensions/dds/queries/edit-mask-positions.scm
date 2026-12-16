(field_definition
  definition: (field_line
    specification: (field_specification name: (specification_name) @edit_mask.field)
    functions: (function_area (edit_mask_keyword mask: (edit_mask) @edit_mask.mask))))

(field_definition
  definition: (field_line
    specification: (field_specification name: (specification_name) @edit_mask.field))
  (keyword_line
    functions: (function_area (edit_mask_keyword mask: (edit_mask) @edit_mask.mask))))

(edit_mask_keyword mask: (edit_mask protected: (protected_mask_run) @edit_mask.protected))
(edit_mask_keyword mask: (edit_mask editable: (editable_mask_run) @edit_mask.editable))
(edit_mask_keyword mask: (edit_mask (mask_continuation) @edit_mask.continuation))
