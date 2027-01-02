# makes the qualified and operator names of C++ functions assembler symbols: in "func NAME(...)" and "@NAME"
function sym(s) {
  if (s ~ /^__ftl_fnptr_call</) return s  # a call through a pointer: the emitter expands it
  if (s == "__builtin_is_constant_evaluated") return "__cxxrt_is_constant_evaluated"
  sub(/^__ftl_/, "__cxxrt_", s)  # the C path drops functions of the reserved prefix
  gsub(/::/, "__", s); gsub(/~/, ".dtor.", s); gsub(/\+/, ".pl", s); gsub(/-/, ".mi", s); gsub(/\*/, ".ml", s)
  gsub(/\//, ".dv", s); gsub(/%/, ".rm", s); gsub(/=/, ".eq", s); gsub(/</, ".lt", s); gsub(/>/, ".gt", s)
  gsub(/!/, ".nt", s); gsub(/&/, ".an", s); gsub(/\|/, ".or", s); gsub(/\^/, ".xo", s); gsub(/\(/, ".lp", s)
  gsub(/\)/, ".rp", s); gsub(/\[/, ".lb", s); gsub(/\]/, ".rb", s); gsub(/,/, ".cm", s); gsub(/ /, ".sp", s)
  return s
}
# a function whose address is taken (a destructor handed to the runtime) has its name in its global line too
/^; global / && / undef=1 / {
  if (match($0, / name=.* size=/))
    $0 = substr($0, 1, RSTART + 5) sym(substr($0, RSTART + 6, RLENGTH - 12)) substr($0, RSTART + RLENGTH - 6)
  print; next
}
/^;/ { print; next }
/^func / {
  head = $0; sub(/ -> [^>]*$/, "", head); tail = substr($0, length(head) + 1)
  p = 0
  for (i = length(head); i > 0; i--) if (substr(head, i, 1) == "(") { p = i; break }
  print "func " sym(substr(head, 6, p - 6)) substr(head, p) tail
  next
}
{
  at = index($0, "@")
  if (at > 0) {
    rest = substr($0, at + 1)
    e = index(rest, " ")
    if (e == 0) e = length(rest) + 1
    print substr($0, 1, at) sym(substr(rest, 1, e - 1)) substr(rest, e)
    next
  }
  print
}
