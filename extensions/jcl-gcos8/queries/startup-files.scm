; Capture declarations and uses by Startup section, independently of symbol resolution.
(startup_section
  header: (startup_section_header kind: (startup_edit_section))
  (startup_fildef_card device: (startup_mass_storage_device) @edit.fildef_device
    name: (startup_system_filename) @edit.fildef_name
    format: (startup_fildef_format)? @edit.fildef_format))
(startup_section
  header: (startup_section_header kind: (startup_edit_section))
  (startup_dtfile header: (startup_dtfile_card device: (startup_mass_storage_device) @edit.dtfile_device
    name: (startup_system_filename) @edit.dtfile_name)))
(startup_section header: (startup_section_header kind: (startup_files_section))
  (startup_dfiles_card file: (startup_system_filename) @files.dfiles_name))
(startup_section header: (startup_section_header kind: (startup_files_section))
  (startup_system_card file: (startup_system_filename) @files.system_name))
(startup_section header: (startup_section_header kind: (startup_files_section))
  (startup_library_card system: (startup_random_library file: (startup_system_filename) @files.system_library)))
(startup_section header: (startup_section_header kind: (startup_files_section))
  (startup_library_card user: (startup_random_library file: (startup_system_filename) @files.user_library)))
(startup_section header: (startup_section_header kind: (startup_files_section))
  (startup_sysout_files_card file: (startup_sysout_filename) @files.sysout_name))
