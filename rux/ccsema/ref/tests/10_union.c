union num {
    int i;
    char bytes[6];
    long big;
};

struct tagged {
    int kind;
    union num value;
};

union nested {
    struct tagged t;
    short s;
    char pad[3];
};

union num g_num;
struct tagged g_tag;
union nested g_nest;

int get(union num *n) {
    return n->i;
}

int main(void) {
    return get(&g_num) + g_tag.kind;
}
