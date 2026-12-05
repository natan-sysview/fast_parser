(conditional_chain head: (if_statement) @head) @chain
(conditional_chain alternative: (else_statement) @branch) @chain

[(if_statement condition: (_) @condition)
 (nested_if_do_header condition: (_) @condition)] @if
(if_statement consequence: [
  (do_group start: (reordered_then_header condition: (_) @condition))
  (select_group start: (reordered_then_header condition: (_) @condition))
]) @if
[(if_statement consequence: (_) @then)
 (nested_if_do_header consequence: (_) @then)] @if
(if_statement alternative: (else_statement) @branch) @if

(else_statement) @branch
(else_statement alternative: (_) @action) @branch

(command (if_statement) @embedded) @wrapper
(do_group start: (_) @embedded) @wrapper
(wrapped_do_header header: (nested_if_do_header) @embedded) @wrapper
(reordered_then_header (wrapped_do_header) @embedded) @wrapper
