(display_size_keyword primary: (named_display_size) @primary.name)
(display_size_keyword secondary: (named_display_size) @secondary.name)

(display_size_keyword primary: (explicit_display_size
  rows: (integer) @primary.rows columns: (integer) @primary.columns
  name: [(named_display_size) (custom_display_size)]? @primary.name))

(display_size_keyword secondary: (explicit_display_size
  rows: (integer) @secondary.rows columns: (integer) @secondary.columns
  name: [(named_display_size) (custom_display_size)]? @secondary.name))
