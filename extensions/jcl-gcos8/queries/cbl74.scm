(compile_card compiler: (compiler_directive kind: (cbl74_compiler_directive)) @cbl74.compiler)
(compile_card compiler: (compiler_directive kind: (cbl74_compiler_directive)) @cbl74.option_owner
  option: [(cbl74_cross_reference) @cbl74.cross_reference
           (cbl74_map) @cbl74.map
           (cbl74_pmap) @cbl74.pmap
           (cbl74_clist) @cbl74.clist
           (object_generation) @cbl74.object_generation
           (copy_expansion) @cbl74.copy_expansion])
(activity start: (compile_card compiler: (compiler_directive kind: (cbl74_compiler_directive)) @cbl74.file_owner)
  card: (prmfl_card file_code: (file_code role: (sstar_file_code) @cbl74.source_code)
    path: (catalog_path) @cbl74.source_path))
(activity start: (compile_card compiler: (compiler_directive kind: (cbl74_compiler_directive)) @cbl74.file_owner)
  card: (prmfl_card file_code: (file_code role: (cstar_file_code) @cbl74.object_code)
    path: (catalog_path) @cbl74.object_path))
(activity start: (compile_card compiler: (compiler_directive kind: (cbl74_compiler_directive)) @cbl74.file_owner)
  card: (prmfl_card file_code: (file_code role: (dot_l_file_code) @cbl74.copy_library_code)
    path: (catalog_path) @cbl74.copy_library_path))
