# The port's front end knows the complex types by the typedef names of rt/complex_types.h: rewrite `_Complex` with its
# `double` or `float` outside string and character literals. `long double _Complex` is left as it is (refused).
{
    n = 0
    s = $0
    while (length(s)) {
        if (match(s, /^"([^"\\]|\\.)*"/) || match(s, /^'([^'\\]|\\.)*'/) || match(s, /^[A-Za-z_0-9]+/) || match(s, /^[ \t]+/)) len = RLENGTH
        else len = 1
        t[++n] = substr(s, 1, len)
        s = substr(s, len + 1)
    }
    for (i = 1; i <= n; i++) {
        if (t[i] != "_Complex" && t[i] != "__complex__") continue
        found = ""
        long = 0
        for (d = -1; d <= 1; d += 2) {
            j = i + d
            while (j >= 1 && j <= n && (t[j] ~ /^[ \t]+$/ || t[j] == "")) j += d
            if (j < 1 || j > n) continue
            if (t[j] == "long") long = 1
            if (found == "" && (t[j] == "double" || t[j] == "float")) {
                found = t[j]
                at = j
                k = j - 1
                while (k >= 1 && (t[k] ~ /^[ \t]+$/ || t[k] == "")) k--
                if (k >= 1 && t[k] == "long") long = 1
            }
        }
        if (long) continue
        if (found != "") t[at] = ""
        t[i] = found == "float" ? "__ftl_cf_t" : "__ftl_cd_t"
    }
    out = ""
    for (i = 1; i <= n; i++) out = out t[i]
    print out
}
