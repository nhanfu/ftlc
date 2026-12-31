/* a framework (a library name without a slash) and a dylib path, both imported */
__attribute__((import_module("Foundation"), import_name("NSLog"))) void ns_log(void* s);
__attribute__((import_module("/usr/lib/libz.dylib"))) int zlibVersion(void);
int main(void) {
    ns_log(0);
    return zlibVersion() != 0;
}
