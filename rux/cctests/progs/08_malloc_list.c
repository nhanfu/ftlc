#include <stdio.h>
#include <stdlib.h>
struct node { int value; struct node *next; };
static struct node *push(struct node *head, int v) {
    struct node *n = malloc(sizeof *n);
    n->value = v;
    n->next = head;
    return n;
}
int main(void) {
    struct node *head = NULL;
    for (int i = 1; i <= 10; i++) head = push(head, i * i);
    long sum = 0;
    for (struct node *p = head; p; p = p->next) {
        printf("%d ", p->value);
        sum += p->value;
    }
    printf("\nsum=%ld\n", sum);
    while (head) {
        struct node *n = head->next;
        free(head);
        head = n;
    }
    int *arr = calloc(8, sizeof *arr);
    arr = realloc(arr, 16 * sizeof *arr);
    for (int i = 0; i < 16; i++) arr[i] = i * 3;
    printf("arr[15]=%d arr[0]=%d\n", arr[15], arr[0]);
    free(arr);
    return 0;
}
