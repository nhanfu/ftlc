// functions of <cstdio>, <cstdlib>, <cstring> and <cctype> that the front end does not know by itself
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>

static void bye() { puts("bye"); }

int main() {
    setvbuf(stdout, nullptr, _IOLBF, BUFSIZ);
    std::atexit(bye);
    printf("%zu %zu %s %s\n", std::strspn("aab", "a"), std::strcspn("abc", "c"), std::strpbrk("abc", "cb"), std::strerror(2));
    printf("%zu %d %d\n", strnlen("abcdef", 3), strcasecmp("AbC", "abc"), strncasecmp("ABx", "aby", 2));
    char words[] = "a,b,,c", *save = nullptr;
    for (char *w = strtok_r(words, ",", &save); w; w = strtok_r(nullptr, ",", &save))
        printf("[%s]", w);
    printf("\n%lld %llu %lld %g %d\n", std::llabs(-5LL), std::strtoull("42", nullptr, 10), std::strtoll("-9", nullptr, 10),
           (double)std::strtof("1.5", nullptr), EXIT_FAILURE);
    setenv("FTLC_T", "v", 1);
    printf("%s ", getenv("FTLC_T"));
    unsetenv("FTLC_T");
    printf("%d\n", getenv("FTLC_T") == nullptr);
    printf("%d %d %d %d\n", std::isprint('a') != 0, std::isblank('\t') != 0, std::iscntrl(1) != 0, std::isgraph(' ') != 0);
    FILE *f = std::tmpfile();
    fputs("line\n", f);
    rewind(f);
    printf("%d ", std::fgetc(f));
    printf("%d %d %d\n", std::ferror(f), fileno(stdout), EOF);
    fclose(f);
    fflush(stdout);
    FILE *p = popen("echo piped", "r");
    char line[32];
    if (fgets(line, sizeof line, p))
        fputs(line, stdout);
    printf("%d\n", pclose(p));
    printf("%d\n", std::system("exit 0"));
    return 0;
}
