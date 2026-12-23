[
  (prmfl_card file_code: (file_code role: (_) @system_file.allocated))
  (file_card file_code: (file_code role: (_) @system_file.allocated))
  (sysout_card file_code: (file_code role: (_) @system_file.allocated))
] @system_file.allocation_card
(ffile_card file_code: (file_code role: (_) @system_file.fcb_code)) @system_file.fcb_card
(library_card file_code: (file_code role: (site_library_file_code) @system_file.site_library))
(library_card file_code: (file_code role: (system_library_file_code) @system_file.system_library))
(sysout_card file_code: (file_code role: (sysout_file_code) @system_file.standard_output))
(sysout_card file_code: (file_code role: (sysout_file_code) @system_file.destination_code)
  destination: (_) @system_file.destination)
(prmfl_card file_code: (file_code role: (sysout_file_code) @system_file.output_override)
  (catalog_path) @system_file.path)
(prmfl_card file_code: (file_code role: (istar_file_code) @system_file.input_override)
  (catalog_path) @system_file.path)
