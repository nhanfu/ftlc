# shape.awk: turns the functions section of the typed dump (rux/ccsema/ref) into the tree that the parser would give
# for the same program, with the types the parser knows: the header is `func NAME RET`; the implicit Cast lines and their
# operands' conversions are removed (the operands move up one level); the types and categories of the other nodes are
# removed; a Var, a Call and an Int keep the types of the source (an Int is int, except one that is an argument of a
# call, which keeps the parameter type the parser gives it). Used by typing_check.sh for the inputs of this folder.
BEGIN { t = 0; skip = 0; ncast = 0 }
/^functions$/ { t = 1; next }
!t { next }
/^func / {
  if ($0 ~ / decl /) { skip = 1; next }
  skip = 0
  ret = $3; sub(/.*\)->/, "", ret)
  print "func " $2 " " ret
  ncast = 0
  next
}
skip { next }
/^  (param|local) / { next }
{
  match($0, /^ */); ind = RLENGTH; d = ind / 2
  line = substr($0, ind + 1)
  split(line, w, " ")
  kind = w[1]
  while (ncast > 0 && castd[ncast] >= d) ncast--
  if (kind == "Cast") { ncast++; castd[ncast] = d; next }
  nd = d - ncast
  pk[nd] = kind
  parent = (nd > 0) ? pk[nd - 1] : ""
  if (kind == "Var" || kind == "Call" || kind == "Int") {
    sub(/ (lvalue|prvalue)$/, "", line)
    if (kind == "Int" && parent != "Call") sub(/ : [a-z]+$/, " : int", line)
  } else if (kind ~ /^(Block|Expr|Decl|Return|If|While|DoWhile|For|Break|Continue|Empty)/) {
    # statements carry no type
  } else {
    sub(/ : .*/, "", line)
  }
  pad = ""
  for (i = 0; i < nd; i++) pad = pad "  "
  print pad line
}
