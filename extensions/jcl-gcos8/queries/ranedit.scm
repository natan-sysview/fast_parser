; Structural candidates only. Filter literal paths in ranedit_refs.py.
[
  (execution_setup
    card: (select_card target: (catalog_path) @ranedit.deck_path) @ranedit.selection)
  (activity
    inclusion: (select_card target: (catalog_path) @ranedit.deck_path) @ranedit.selection)
]

(activity start: (execute_card) @ranedit.execute
  card: (prmfl_card
    file_code: (file_code role: (double_star_file_code) @ranedit.loader_code)
    organization: (random_organization) @ranedit.organization
    path: (catalog_path) @ranedit.override_path) @ranedit.override)
