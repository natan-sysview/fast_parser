; Published native deck: a written H* allocation before the I* GET.
(activity start: (lodlib_card) @lodlib_binding.owner
  card: (file_card file_code: (file_code role: (hstar_file_code)) @lodlib_binding.file_code
    logical_unit: [
      (logical_unit identifier: (unit_identifier) @lodlib_binding.unit)
      (file_extended_unit identifier: (unit_identifier) @lodlib_binding.unit)
    ]) @lodlib_binding.file
  input: (lodlib_input
    command: (lodlib_get file: (file_code role: (hstar_file_code)) @lodlib_binding.get_code)))

; This is a written writable binding after the native deck, not an inferred destination.
(activity start: (lodlib_card) @lodlib_binding.owner
  input: (lodlib_input)
  card: (prmfl_card file_code: (file_code) @lodlib_binding.writable_code
    access: (access_mode permission: (write_permission) @lodlib_binding.write_permission)
    path: (catalog_path) @lodlib_binding.writable_path) @lodlib_binding.permanent)

(activity start: (lodlib_card) @lodlib_binding.owner
  card: (prmfl_card binding: (slflib_binding_prefix)) @lodlib_binding.explicit_replacement)
