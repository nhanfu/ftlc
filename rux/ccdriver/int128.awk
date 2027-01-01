# The port's front end knows __int128 by the two typedef names of rt/int128.h: rewrite `unsigned __int128`,
# `signed __int128` and `__int128` outside string and character literals.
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
        if (t[i] != "__int128") continue
        t[i] = "__int128_t"
        for (d = -1; d <= 1; d += 2) {
            j = i + d
            while (j >= 1 && j <= n && t[j] ~ /^[ \t]+$/) j += d
            if (j < 1 || j > n) continue
            if (t[j] == "unsigned") { t[i] = "__uint128_t"; t[j] = "" }
            else if (t[j] == "signed" || t[j] == "__signed__") t[j] = ""
        }
    }
    out = ""
    for (i = 1; i <= n; i++) out = out t[i]
    print out
}
