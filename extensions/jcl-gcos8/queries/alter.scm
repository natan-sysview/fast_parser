(activity start: (_) @alter.activity input: (alter_update_block) @alter.update)
(update_card listing: (alter_listing) @alter.listing)
(update_card identification: (alter_identification) @alter.identification)
(alter_insert before: (alter_number) @alter.insert_before records: (alter_records) @alter.insert_text)
(alter_range first: (alter_number) @alter.delete_first last: (alter_number) @alter.delete_last !replacement)
(alter_range first: (alter_number) @alter.replace_first last: (alter_number) @alter.replace_last
             replacement: (alter_records) @alter.replace_text)
