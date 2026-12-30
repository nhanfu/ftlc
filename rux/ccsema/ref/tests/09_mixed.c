struct node {
    int value;
    struct node *next;
};

static struct node pool[3];
int pool_used;

struct node *push(struct node *head, int value) {
    struct node *n = &pool[pool_used];
    pool_used = pool_used + 1;
    n->value = value;
    n->next = head;
    return n;
}

int total(struct node *head) {
    int t = 0;
    while (head) {
        t += head->value;
        head = head->next;
    }
    return t;
}

int main(void) {
    struct node *list = 0;
    list = push(list, 2);
    list = push(list, 3);
    return total(list) != 5 ? 1 : 0;
}
