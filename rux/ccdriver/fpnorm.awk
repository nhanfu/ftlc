# fpnorm.awk: normalize function pointer values in driver IR before ccemit.
# Reads metadata lines and plain IR; rewrites pointer stores and function
# returns of function ids to the function symbol's address, and makes the
# ccsema id-to-address Select conversion pass an existing address through.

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

function def_id(l,   p) {
  if (substr(l, 1, 3) != "  %") return -1
  p = index(l, ":")
  if (p <= 4) return -1
  return substr(l, 4, p - 4) + 0
}

function is_num(s) {
  return s ~ /^[0-9]+$/
}

function conv_ref(cur,   fid, eq, ad, selv) {
  for (fid in fgid) {
    eq = nextid++
    print "  %" eq ":i32 = Eq " cur ", " fid
    ad = nextid++
    print "  %" ad ":i64 = GlobalAddr #" fgid[fid]
    selv = nextid++
    print "  %" selv ":i64 = Select %" eq ", %" ad ", " cur
    cur = "%" selv
    fpval[selv] = 1
  }
  return cur
}

END {
  # metadata first: fnid names, global names, functions returning function pointers
  for (i = 1; i <= n; i++) {
    l = line[i]
    if (substr(l, 1, 2) == "; ") {
      if (substr(l, 1, 9) == "; module ") {
        cnt = split(l, tok, " ")
        for (j = 2; j <= cnt; j++) {
          t = tok[j]
          if (substr(t, 1, 5) == "fnid=") {
            rest = substr(t, 6)
            c1 = index(rest, ":")
            if (c1 > 0) {
              rest2 = substr(rest, c1 + 1)
              c2 = index(rest2, ":")
              if (c2 > 0) {
                id = substr(rest, 1, c1 - 1) + 0
                fidhex[id] = substr(rest2, 1, c2 - 1)
              }
            }
          } else if (substr(t, 1, 7) == "fretfp=") {
            rfp[substr(t, 8)] = 1
          }
        }
      } else if (substr(l, 1, 9) == "; global ") {
        cnt = split(l, tok, " ")
        if (cnt >= 4) {
          gi = tok[3] + 0
          for (j = 4; j <= cnt; j++) {
            if (substr(tok[j], 1, 5) == "name=") {
              gname[gi] = substr(tok[j], 6)
              ghas[gi] = 1
            }
          }
        }
      }
    }
  }
  # map function id to the metadata global holding its symbol address
  for (id in fidhex) {
    nm = hexdecode(fidhex[id])
    for (gi in ghas) {
      if (gname[gi] == nm) {
        fgid[id] = gi
        break
      }
    }
  }
  # find the largest value id used anywhere
  maxid = 0
  for (i = 1; i <= n; i++) {
    s = line[i]
    while (match(s, /%[0-9]+/)) {
      v = substr(s, RSTART + 1, RLENGTH - 1) + 0
      if (v > maxid) maxid = v
      s = substr(s, RSTART + RLENGTH)
    }
  }
  nextid = maxid + 1
  # mark the first Eq of ccsema's id-to-address Select chains and their Select line
  for (i = 1; i <= n - 2; i++) {
    l = line[i]
    if (l ~ /^  %[0-9]+:i32 = Eq %[0-9]+, [0-9]+$/) {
      p = index(l, " = ")
      rest = substr(l, p + 3)
      rest2 = substr(rest, 4)
      c = index(rest2, ", ")
      if (c > 0) {
        h = substr(rest2, 1, c - 1)
        id = substr(rest2, c + 2) + 0
        if (id in fgid) {
          l2 = line[i + 1]
          if (l2 ~ /^  %[0-9]+:i64 = GlobalAddr #[0-9]+$/) {
            p2 = index(l2, "#")
            gi = substr(l2, p2 + 1) + 0
            if (gi == fgid[id]) {
              l3 = line[i + 2]
              if (l3 ~ /^  %[0-9]+:i64 = Select %[0-9]+, %[0-9]+, 0$/) {
                ist2eq[i] = 1
                t2h[i + 2] = h
              }
            }
          }
        }
      }
    }
  }
  currfp = 0
  for (i = 1; i <= n; i++) {
    l = line[i]
    if (substr(l, 1, 5) == "func ") {
      p = index(l, "(")
      if (p > 6) {
        fname = substr(l, 6, p - 6)
        currfp = (fname in rfp)
      }
    } else if (substr(l, 1, 1) != ";") {
      # Select fallback in id-to-address conversion: keep an existing address
      if (i in t2h) {
        l = substr(l, 1, length(l) - 1) t2h[i]
      }
      # Store of a function id into pointer-typed memory
      if (l ~ /^  Store\.i64!t6 %[0-9]+, /) {
        c = index(l, ", ")
        if (c > 0) {
          val = substr(l, c + 2)
          if (is_num(val)) {
            vv = val + 0
            if (vv in fgid) {
              nid = nextid++
              print "  %" nid ":i64 = GlobalAddr #" fgid[vv]
              fpval[nid] = 1
              l = substr(l, 1, c - 1) ", %" nid
            }
          } else if (substr(val, 1, 1) == "%") {
            vv = substr(val, 2) + 0
            if (vv in maybeid) {
              val = conv_ref(val)
              l = substr(l, 1, c - 1) ", " val
            }
          }
        }
      } else if (l ~ /^  Store\.i64 %[0-9]+, /) {
        c = index(l, ", ")
        if (c > 0) {
          pp = index(l, "%")
          slot = substr(l, pp + 1, c - pp - 1) + 0
          val = substr(l, c + 2)
          if (is_num(val)) {
            vv = val + 0
            if (vv in fgid) {
              slotid[slot] = 1
            } else {
              slotid[slot] = 0
            }
          }
        }
      }
      # Ternary selection of function ids becomes a selection of addresses
      if (l ~ /^  %[0-9]+:i64 = Select /) {
        p = index(l, " = ")
        rest = substr(l, p + 3)
        rest2 = substr(rest, 8)
        if (split(rest2, sp, ", ") == 3) {
          a = sp[2]
          b = sp[3]
          changed = 0
          if (is_num(a)) {
            va = a + 0
            if (va in fgid) {
              n1 = nextid++
              print "  %" n1 ":i64 = GlobalAddr #" fgid[va]
              fpval[n1] = 1
              a = "%" n1
              changed = 1
            }
          }
          if (is_num(b)) {
            vb = b + 0
            if (vb in fgid) {
              n2 = nextid++
              print "  %" n2 ":i64 = GlobalAddr #" fgid[vb]
              fpval[n2] = 1
              b = "%" n2
              changed = 1
            }
          }
          if (changed == 1) {
            l = substr(l, 1, p + 2) "Select " sp[1] ", " a ", " b
          }
        }
      }
      # Return from a function that returns a function pointer: literal ids
      # become addresses, other values are passed through a runtime id-to-
      # address mapping so ids surviving in locals convert too.
      if (currfp && l ~ /^  Ret [0-9]+$/) {
        val = substr(l, 7) + 0
        if (val in fgid) {
          nid = nextid++
          print "  %" nid ":i64 = GlobalAddr #" fgid[val]
          fpval[nid] = 1
          l = "  Ret %" nid
        }
      } else if (currfp && l ~ /^  Ret %[0-9]+$/) {
        cur = substr(l, 7)
        cur = conv_ref(cur)
        l = "  Ret " cur
      }
      # Remember pointer-valued calls and loads
      nid = def_id(l)
      if (nid >= 0) {
        if (l ~ /:i64 = Call @/) {
          p = index(l, "@") + 1
          q = p
          while (q <= length(l) && substr(l, q, 1) != " ") q++
          callee = substr(l, p, q - p)
          if ((callee in rfp) || substr(callee, 1, 17) == "__ftl_fnptr_call<") {
            fpval[nid] = 1
          }
        } else if (l ~ /:i64 = Load\.i64!t6 /) {
          fpval[nid] = 1
        }
      }
      if (l ~ /^  %[0-9]+:i64 = Phi \[/) {
        nid = def_id(l)
        for (fid in fgid) {
          if (index(l, ": " fid "]") > 0) {
            maybeid[nid] = 1
            fpval[nid] = 1
          }
        }
      }
      if (l ~ /^  %[0-9]+:i64 = Load\.s?i64 %[0-9]+$/) {
        nid = def_id(l)
        p = index(l, "Load.")
        k = index(substr(l, p), "%")
        slot = substr(l, p + k) + 0
        if (slotid[slot] == 1) {
          maybeid[nid] = 1
          fpval[nid] = 1
        }
      }
      # Compare of function pointer value with a function id literal
      if (!(i in ist2eq) && l ~ /^  %[0-9]+:i32 = (Eq|Ne) /) {
        p = index(l, " = ")
        rest = substr(l, p + 3)
        if (substr(rest, 1, 2) == "Eq") {
          op = "Eq"
          rest2 = substr(rest, 4)
        } else {
          op = "Ne"
          rest2 = substr(rest, 4)
        }
        c = index(rest2, ", ")
        if (c > 0) {
          a = substr(rest2, 1, c - 1)
          b = substr(rest2, c + 2)
          anum = is_num(a)
          bnum = is_num(b)
          if (anum && bnum) {
            va = a + 0
            vb = b + 0
            if ((va in fgid) && (vb in fgid)) {
              n1 = nextid++
              print "  %" n1 ":i64 = GlobalAddr #" fgid[va]
              fpval[n1] = 1
              n2 = nextid++
              print "  %" n2 ":i64 = GlobalAddr #" fgid[vb]
              fpval[n2] = 1
              l = substr(l, 1, p + 2) op " %" n1 ", %" n2
            }
          } else if (anum && !bnum) {
            va = a + 0
            if ((va in fgid) && substr(b, 1, 1) == "%") {
              vb = substr(b, 2) + 0
              if (vb in fpval) {
                n1 = nextid++
                print "  %" n1 ":i64 = GlobalAddr #" fgid[va]
                fpval[n1] = 1
                l = substr(l, 1, p + 2) op " %" n1 ", " b
              }
            }
          } else if (!anum && bnum) {
            vb = b + 0
            if ((vb in fgid) && substr(a, 1, 1) == "%") {
              va = substr(a, 2) + 0
              if (va in fpval) {
                n1 = nextid++
                print "  %" n1 ":i64 = GlobalAddr #" fgid[vb]
                fpval[n1] = 1
                l = substr(l, 1, p + 2) op " " a ", %" n1
              }
            }
          }
        }
      }
    }
    print l
  }
}
{
  n++
  line[n] = $0
}
