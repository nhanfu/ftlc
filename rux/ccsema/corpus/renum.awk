# Rename the value numbers %N of each function in order of first appearance, so that only the choice of numbers is ignored.
/^func / { delete id; n = 0 }
{ line = $0; out = ""
  while (match(line, /%[0-9]+/)) {
    v = substr(line, RSTART, RLENGTH); if (!(v in id)) id[v] = "%" (n++)
    out = out substr(line, 1, RSTART - 1) id[v]; line = substr(line, RSTART + RLENGTH) }
  print out line }
