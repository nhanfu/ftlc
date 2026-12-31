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
                nfid++
                fidorder[nfid] = id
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
  if (ft != "") {
    for (fi = 1; fi <= nfid; fi++) {
      id = fidorder[fi]
      nm = hexdecode(fidhex[id])
      if (!(nm in seenft)) {
        seenft[nm] = 1
        print "\t.type " nm ", @function" >> ft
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
  # the largest defined value id is also the largest used one
  maxid = 0
  for (i = 1; i <= n; i++) {
    l = line[i]
    if (substr(l, 1, 3) == "  %") {
      v = def_id(l)
      if (v > maxid) maxid = v
    }
  }
  nextid = maxid + 1
  # mark the first Eq of ccsema's id-to-address Select chains and their Select line
  for (i = 1; i <= n - 2; i++) {
    l = line[i]
    if (substr(l, 1, 3) == "  %" && index(l, " = Eq ") > 0) {
      p = index(l, " = ")
      rest = substr(l, p + 3)
      if (substr(rest, 1, 2) == "Eq" && substr(rest, 3, 1) == " ") {
        rest2 = substr(rest, 4)
        c = index(rest2, ", ")
        if (c > 0) {
          h = substr(rest2, 1, c - 1)
          id = substr(rest2, c + 2) + 0
          if (id in fgid) {
            l2 = line[i + 1]
            if (substr(l2, 1, 3) == "  %" && index(l2, " = GlobalAddr #") > 0) {
              p2 = index(l2, "#")
              gi = substr(l2, p2 + 1) + 0
              if (gi == fgid[id]) {
                l3 = line[i + 2]
                if (substr(l3, 1, 3) == "  %" && index(l3, " = Select ") > 0 && substr(l3, length(l3) - 2) == ", 0") {
                  ist2eq[i] = 1
                  t2h[i + 2] = h
                }
              }
            }
          }
        }
      }
    }
  }
  currfp = 0
  skipmain = 0
  seenir = 0
  for (i = 1; i <= n; i++) {
    l = line[i]
    if (substr(l, 1, 1) == ";") {
      print l
      continue
    }
    if (skipmain == 1) {
      if (l == "}") skipmain = 0
      continue
    }
    if (substr(l, 1, 10) == "func main(") {
      skipmain = 1
      continue
    }
    if (l == "") {
      if (seenir == 1) print l
      continue
    }
    seenir = 1
    if (index(l, "__rux_pf_") > 0) gsub(/@__rux_pf_[0-9]+/, "@printf", l)
    if (index(l, "__rux_user_main") > 0) gsub(/__rux_user_main/, "main", l)
    if (substr(l, 1, 5) == "func ") {
      p = index(l, "(")
      if (p > 6) {
        fname = substr(l, 6, p - 6)
        currfp = (fname in rfp)
      }
      print l
      continue
    }
    if (i in t2h) l = substr(l, 1, length(l) - 1) t2h[i]
    if (substr(l, 1, 6) == "  Ret ") {
      val = substr(l, 7)
      if (currfp == 1) {
        if (is_num(val)) {
          vv = val + 0
          if (vv in fgid) {
            nid = nextid++
            print "  %" nid ":i64 = GlobalAddr #" fgid[vv]
            fpval[nid] = 1
            l = "  Ret %" nid
          }
        } else if (substr(val, 1, 1) == "%") {
          val = conv_ref(val)
          l = "  Ret " val
        }
      }
      print l
      continue
    }
    if (substr(l, 1, 8) == "  Store.") {
      sp = index(substr(l, 3), " ")
      if (sp > 0) {
        op = substr(l, 3, sp - 1)
        rest = substr(l, 3 + sp)
        if (op == "Store.i64!t6") {
          c = index(rest, ", ")
          if (c > 0) {
            val = substr(rest, c + 2)
            if (is_num(val)) {
              vv = val + 0
              if (vv in fgid) {
                nid = nextid++
                print "  %" nid ":i64 = GlobalAddr #" fgid[vv]
                fpval[nid] = 1
                l = "  Store.i64!t6 " substr(rest, 1, c - 1) ", %" nid
              }
            } else if (substr(val, 1, 1) == "%") {
              vv = substr(val, 2) + 0
              if (vv in maybeid) {
                val = conv_ref(val)
                l = "  Store.i64!t6 " substr(rest, 1, c - 1) ", " val
              }
            }
          }
        } else if (op == "Store.i64") {
          c = index(rest, ", ")
          if (c > 0) {
            sp2 = substr(rest, 1, c - 1)
            val = substr(rest, c + 2)
            if (is_num(val)) {
              vv = val + 0
              sl = substr(sp2, 2) + 0
              if (vv in fgid) slotid[sl] = 1
              else slotid[sl] = 0
            }
          }
        }
      }
      print l
      continue
    }
    if (substr(l, 1, 3) == "  %") {
      p = index(l, " = ")
      if (p > 0) {
        head = substr(l, 1, p - 1)
        restall = substr(l, p + 3)
        sp = index(restall, " ")
        if (sp > 0) {
          op = substr(restall, 1, sp - 1)
          rest = substr(restall, sp + 1)
        } else {
          op = restall
          rest = ""
        }
        if (op == "Store.i64!t6") {
          c = index(rest, ", ")
          if (c > 0) {
            val = substr(rest, c + 2)
            if (is_num(val)) {
              vv = val + 0
              if (vv in fgid) {
                nid = nextid++
                print "  %" nid ":i64 = GlobalAddr #" fgid[vv]
                fpval[nid] = 1
                l = head " = Store.i64!t6 " substr(rest, 1, c - 1) ", %" nid
              }
            } else if (substr(val, 1, 1) == "%") {
              vv = substr(val, 2) + 0
              if (vv in maybeid) {
                val = conv_ref(val)
                l = head " = Store.i64!t6 " substr(rest, 1, c - 1) ", " val
              }
            }
          }
        } else if (op == "Store.i64") {
          c = index(rest, ", ")
          if (c > 0) {
            sp2 = substr(rest, 1, c - 1)
            val = substr(rest, c + 2)
            if (is_num(val)) {
              vv = val + 0
              sl = substr(sp2, 2) + 0
              if (vv in fgid) slotid[sl] = 1
              else slotid[sl] = 0
            }
          }
        } else if (op == "Select" && substr(head, length(head) - 3) == ":i64") {
          if (split(rest, sparts, ", ") == 3) {
            a = sparts[2]
            b = sparts[3]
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
            if (changed == 1) l = head " = Select " sparts[1] ", " a ", " b
          }
        } else if (op == "Phi" && substr(head, length(head) - 3) == ":i64") {
          nid = def_id(l)
          for (fid in fgid) {
            if (index(l, ": " fid "]") > 0) {
              maybeid[nid] = 1
              fpval[nid] = 1
            }
          }
        } else if (substr(op, 1, 9) == "Load.i64!") {
          nid = def_id(l)
          fpval[nid] = 1
        } else if ((op == "Load.si64" || op == "Load.i64") && substr(rest, 1, 1) == "%") {
          nid = def_id(l)
          slot = substr(rest, 2) + 0
          if (slotid[slot] == 1) {
            maybeid[nid] = 1
            fpval[nid] = 1
          }
        } else if (op == "Call" && substr(head, length(head) - 3) == ":i64") {
          nid = def_id(l)
          if (substr(rest, 1, 1) == "@") {
            q = index(rest, " ")
            if (q > 0) callee = substr(rest, 2, q - 2)
            else callee = substr(rest, 2)
            if ((callee in rfp) || substr(callee, 1, 17) == "__ftl_fnptr_call<") {
              fpval[nid] = 1
            }
          }
        } else if ((op == "Eq" || op == "Ne") && substr(head, length(head) - 3) == ":i32" && !(i in ist2eq)) {
          c = index(rest, ", ")
          if (c > 0) {
            a = substr(rest, 1, c - 1)
            b = substr(rest, c + 2)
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
                l = head " = " op " %" n1 ", %" n2
              }
            } else if (anum && !bnum) {
              va = a + 0
              if ((va in fgid) && substr(b, 1, 1) == "%") {
                vb = substr(b, 2) + 0
                if (vb in fpval) {
                  n1 = nextid++
                  print "  %" n1 ":i64 = GlobalAddr #" fgid[va]
                  fpval[n1] = 1
                  l = head " = " op " %" n1 ", " b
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
                  l = head " = " op " " a ", %" n1
                }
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
