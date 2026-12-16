# Tree-sitter grammar for IBM i DDS

This grammar covers fixed-column IBM i Data Description Specifications
for physical, logical and display files. Preserve spaces and columns
45 onward, including continuation markers.

- PF: record layouts, field storage, key declarations and defaults.
- LF: source files, join predicates, derived fields and select/omit clauses.
- DSPF: display coordinates, subfiles, help, response indicators and
  display attributes.

`queries/dependencies.scm` exposes reference roles.
`queries/display-attributes.scm` captures the semantic kind and, for a
split attribute, the original physical span.

Regenerate with Tree-sitter CLI 0.25.4:

```sh
npm exec --yes --package tree-sitter-cli@0.25.4 -- tree-sitter generate --abi 15
npm exec --yes --package tree-sitter-cli@0.25.4 -- tree-sitter test
```

The corpus contains synthetic cases. The initial lab candidate passed
92 Tree-sitter corpus cases, 32 regression checks and a private inventory
of 796 files. Inventory sources and reports are not distributed.
These checks do not certify IBM i compiler equivalence.
