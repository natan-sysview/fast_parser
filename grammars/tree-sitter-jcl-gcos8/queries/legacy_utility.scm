(activity start: (_) @on_abort.activity
          abort: (abort_subactivity header: (abort_card) @on_abort.header
                                    card: (futil_card) @on_abort.operation_card))
(activity start: (legacy_utility_card) @utility.legacy_activity
          card: (futil_card) @utility.legacy_operation_card)
(futil_card
  first_file: (file_code) @utility.first_file second_file: (file_code) @utility.second_file
  operation: (futil_source_operation kind: (futil_source_kind) @utility.operation count: (futil_count) @utility.count))
(futil_range_operation kind: (futil_range_kind) @utility.range_operation
                       second_count: (futil_count) @utility.second_count)
(futil_count files: (futil_file_count number: (integer) @utility.files)
             records: (futil_record_count number: (integer) @utility.records))
(futil_repeat parameter_count: (futil_repeat_parameter_count value: (integer) @utility.repeat_parameters)
  times: (futil_repeat_times value: (integer) @utility.repeat_times))
(futil_repeat_record specification: (futil_repeat) @utility.repeat_specification
  operation: (_) @utility.same_record_operation)
