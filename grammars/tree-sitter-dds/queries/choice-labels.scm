(choice_definition_keyword number: (_) @label.number text: (choice_literal_label) @label.text) @label.choice
(push_button_choice_keyword number: (_) @label.number text: (choice_literal_label) @label.text) @label.button
(menu_choice_keyword number: (_) @label.number format: (_) @label.target
  text: (menu_literal_label literal: (choice_literal_label) @label.text)) @label.menu
(choice_literal_label mnemonic: (choice_mnemonic
  mark: (choice_mnemonic_mark) @label.marker
  character: (choice_mnemonic_character) @label.key))
(choice_literal_label segment: (choice_escaped_greater) @label.greater)
