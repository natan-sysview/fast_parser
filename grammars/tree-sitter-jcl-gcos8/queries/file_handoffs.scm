(job header: (ident_card) @handoff.job
  [(activity start: (_) @handoff.job_activity)
   (configured_activity activity: (activity start: (_) @handoff.job_activity))])
(spawned_job
  [(activity start: (_) @handoff.job_activity)
   (configured_activity activity: (activity start: (_) @handoff.job_activity))]) @handoff.job

(activity start: (_) @handoff.owner
  card: (file_card file_code: (file_code) @handoff.code
    logical_unit: [(logical_unit identifier: (unit_identifier) @handoff.unit
                     disposition: (_)? @handoff.disposition)
                   (file_extended_unit identifier: (unit_identifier) @handoff.unit
                     disposition: (_)? @handoff.disposition)]) @handoff.file)

(activity start: (_) @handoff.owner
  card: (prmfl_card file_code: (_) @handoff.code
    logical_unit: (logical_unit identifier: (unit_identifier) @handoff.unit
      disposition: (_)? @handoff.disposition)) @handoff.permanent)

(activity start: (_) @handoff.owner
  input: (data_block header: (data_card file_code: (file_code) @handoff.code
    disposition: (data_disposition kind: (saved_data_marker) @handoff.disposition)) @handoff.data))

[(file_card creation: (catalog_creation))
 (file_card existing: (catalog_existing))] @handoff.catalog_file
