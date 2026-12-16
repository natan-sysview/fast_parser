(color_keyword color: (display_color kind: (_) @color.kind) @color.code) @color.owner

(_ color: [
  (choice_color value: (display_color kind: (_) @color.kind) @color.code)
  (window_title_color value: (display_color kind: (_) @color.kind) @color.code)
]) @color.owner

(display_color kind: (_ (continued_color_code) @color.continued))
