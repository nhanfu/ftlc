typedef struct { int n; int neg; unsigned int d[8]; } Big;
void zero(Big *a);
void add(Big *r, const Big *a, const Big *b) {
    int c = 0;
    for (int i = 0; i < a->n && i < b->n; i++) {
        r->d[i] = a->d[i] + b->d[i] + c;
        c = r->d[i] & 1;
    }
}
void mul(Big *r, const Big *a, const Big *b) {
    Big t;
    zero(&t);
    t.n = a->n + b->n;
    for (int i = 0; i < a->n; i++) {
        unsigned long long carry = 0;
        for (int j = 0; j < b->n; j++) {
            unsigned long long cur = t.d[i + j] + (unsigned long long)a->d[i] * b->d[j] + carry;
            t.d[i + j] = (unsigned int)(cur % 1000000000);
            carry = cur / 1000000000;
        }
        int k = i + b->n;
        while (carry) {
            unsigned long long cur = t.d[k] + carry;
            t.d[k] = (unsigned int)(cur % 1000000000);
            carry = cur / 1000000000;
            k++;
        }
    }
    for (int i = t.n - 1; i >= 0; i--)
        r->d[i] = t.d[i];
}
int main(void) { Big a = {1,0,{2}}, b = {1,0,{3}}, r; mul(&r, &a, &b); return r.d[0]; }
