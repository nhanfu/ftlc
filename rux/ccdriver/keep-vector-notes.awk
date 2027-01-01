# keep-vector-notes.awk BEFORE AFTER: the passes with their own printer leave out the immediate of a Splat, VLane or
# VToInt and the lane type note ("  ; mem=T"). Print AFTER with them put back from BEFORE, matched by function, value
# id and op name.
/^func / { fn = $0 }
{
  id = ""; op = ""
  if (substr($0, 1, 3) == "  %" && match($0, /^  %[0-9]+:[a-z0-9]+ = [A-Za-z0-9]+/)) {
    head = substr($0, 1, RLENGTH)
    rest = substr($0, RLENGTH + 1)
    split(head, w, " ")
    id = fn SUBSEP w[1] SUBSEP w[3]
    op = w[3]
  }
}
FNR == NR {
  if (id == "") next
  if ((op == "Splat" || op == "VLane" || op == "VToInt") && match(rest, /^ #[0-9]+/)) imm[id] = substr(rest, 1, RLENGTH)
  if (match($0, /  ; mem=[a-z0-9]+$/)) note[id] = substr($0, RSTART)
  next
}
{
  if (id != "" && (id in imm) && rest !~ /^ #/) $0 = head imm[id] rest
  if (id != "" && (id in note) && $0 !~ /  ; mem=[a-z0-9]+$/) $0 = $0 note[id]
  print
}
