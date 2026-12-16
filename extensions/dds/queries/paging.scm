(scroll_keyword
  direction: (scroll_direction action: (page_down_action) @paging.down)
  indicator: (response_indicator)? @paging.indicator)
(scroll_keyword
  direction: (scroll_direction action: (page_up_action) @paging.up)
  indicator: (response_indicator)? @paging.indicator)

(alternative_page_key_keyword
  direction: (alternative_page_direction action: (page_down_action) @paging.down)
  key: (command_function_key)? @paging.cf)
(alternative_page_key_keyword
  direction: (alternative_page_direction action: (page_up_action) @paging.up)
  key: (command_function_key)? @paging.cf)

(mouse_button_keyword
  event: (pointer_event) @paging.mouse_event
  action: (special_command_key page_action: (page_down_action) @paging.down))
(mouse_button_keyword
  event: (pointer_event) @paging.mouse_event
  action: (special_command_key page_action: (page_up_action) @paging.up))

(push_button_choice_keyword
  key: (special_command_key page_action: (page_down_action) @paging.down))
(push_button_choice_keyword
  key: (special_command_key page_action: (page_up_action) @paging.up))
