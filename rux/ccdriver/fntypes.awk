# fntypes.awk: from the module metadata, print .type directives for function
# names whose ids appear in the IR (metadata globals are used for function
# addresses; the assembler and linker need to know they are functions).
function hexval(c,   n) {
  n = index("0123456789abcdef", c)
  if (n > 0) return n - 1
  n = index("0123456789ABCDEF", c)
  if (n > 0) return n - 1
  return -1
}
function hexdecode(s,   i, n, r, v) {
  r = ""
  n = length(s)
  for (i = 1; i + 1 <= n; i += 2) {
    v = hexval(substr(s, i, 1)) * 16 + hexval(substr(s, i + 1, 1))
    r = r sprintf("%c", v)
  }
  return r
}
/^; module / {
  cnt = split($0, tok, " ")
  for (j = 1; j <= cnt; j++) {
    if (substr(tok[j], 1, 5) == "fnid=") {
      rest = substr(tok[j], 6)
      c1 = index(rest, ":")
      if (c1 > 0) {
        rest2 = substr(rest, c1 + 1)
        c2 = index(rest2, ":")
        if (c2 > 0) {
          nm = hexdecode(substr(rest2, 1, c2 - 1))
          if (!(nm in seen)) {
            seen[nm] = 1
            print "\t.type " nm ", @function"
          }
        }
      }
    }
  }
}
