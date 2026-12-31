struct node { int value : 5; unsigned low : 3; struct node* next; union { long l; double d; } u; };
struct hidden;
static struct node table[4];
struct hidden* handle;
int counts[2][3];
static int walk(const struct node* n, void (*seen)(int)) {
    int total = 0;
    while (n) {
        if (seen) seen(n->value);
        total += n->value, n = n->next;
    }
    return total;
}
int main(void) {
    table[0].next = &table[1];
    table[1].value = 7;
    long double big = 1.5L;
    char text[] = "text";
#line 500 "generated.y"
    {
        short inner = (short)walk(table, 0);
#line 20
        return inner + text[0] + (int)big + counts[1][2] - 7 - 't' - 1;
    }
}
