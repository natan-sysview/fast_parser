(message_identifier prefix: (message_prefix) @message.prefix
  suffix: (message_suffix
    group: (message_group_code) @message.group
    subtype: (message_subtype_code) @message.subtype)) @message.fixed_id

(prefixed_message_id prefix: (message_prefix) @message.prefix
  suffix: (message_suffix
    group: (message_group_code) @message.group
    subtype: (message_subtype_code) @message.subtype)) @message.separate_id
