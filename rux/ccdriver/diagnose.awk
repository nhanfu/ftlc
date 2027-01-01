# diagnose.awk: turn the front end's refusal into file:line:column, a message and the source line.
# First input: the stage's standard error (the "w<why>" line and "refused: <text at the failing token>").
# Second input: the preprocessed unit with its # line markers. The failing place is the first one where the text,
# white space aside, appears in the unit.
FNR == 1 { nfile++ }
# the driver renames main before the front end reads the unit
{ gsub(/__rux_user_main/, "main") }
nfile == 1 {
  if (substr($0, 1, 9) == "refused: ") { want = substr($0, 10); refused = 1 }
  else if ($0 ~ /^w[0-9]$/) why = substr($0, 2) + 0
  next
}
/^# *[0-9]+ "/ {
  line = $2 + 0
  if ($1 != "#") { line = substr($1, 2) + 0 }
  match($0, /"[^"]*"/)
  file = substr($0, RSTART + 1, RLENGTH - 2)
  marked = 1
  next
}
/^#/ { if (marked) line++; next }
{
  if (!marked) { line = FNR }
  text = $0
  n = length(text)
  for (i = 1; i <= n; i++) {
    c = substr(text, i, 1)
    if (c != " " && c != "\t" && c != "\r") {
      len++
      all = all c
      at_file[len] = (marked ? file : "")
      at_line[len] = line
      at_col[len] = i
    }
  }
  src[(marked ? file : "") SUBSEP line] = text
  line++
}
END {
  if (!refused) exit 1
  if (want == "") {
    print input ": error: invalid or unsupported construct"
    exit 0
  }
  # a name followed by another name is a declaration with a type nothing declares
  untyped = match(want, /^[A-Za-z_][A-Za-z_0-9]*[ \t]+[*]*[ \t]*[A-Za-z_]/)
  word = ""
  if (match(want, /^[A-Za-z_][A-Za-z_0-9]*/)) word = substr(want, 1, RLENGTH)
  gsub(/[ \t\r]/, "", want)
  p = 0
  for (take = length(want); take > 0 && p == 0; take = int(take * 2 / 3)) {
    if (take < 6 && take < length(want)) break
    p = index(all, substr(want, 1, take))
  }
  if (p == 0) exit 1
  f = at_file[p]; l = at_line[p]; col = at_col[p]
  msg = "invalid or unsupported construct"
  if (why >= 2 && why <= 5) {
    # the caret goes just after the token before the missing one
    tlen = 1
    rest = substr(src[f SUBSEP l], col)
    if (match(rest, /^[A-Za-z_0-9]+/)) tlen = RLENGTH
    else if (match(rest, /^("([^"\\]|\\.)*"|'([^'\\]|\\.)*')/)) tlen = RLENGTH
    col += tlen
    msg = "expected '" substr(";)]}", why - 1, 1) "'"
  } else if (why == 1) {
    msg = (untyped ? "unknown type name '" : "use of undeclared identifier '") word "'"
  } else if (why == 6) {
    msg = "no member named '" word "'"
  } else if (why == 7) {
    msg = "expression is not assignable"
  } else if (why == 8) {
    msg = "too many arguments to function call"
  } else if (why == 9) {
    msg = "too few arguments to function call"
  }
  if (f == "") f = input
  printf "%s:%d:%d: error: %s\n", f, l, col, msg
  text = src[(marked ? f : "") SUBSEP l]
  if (text != "") {
    pad = substr(text, 1, col - 1)
    gsub(/[^\t]/, " ", pad)
    printf "%5d | %s\n      | %s^\n", l, text, pad
  }
}
