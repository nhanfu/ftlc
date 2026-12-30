extern int ext_count;

int counter = 5;
const int limit = 10;
static unsigned char table[4] = {1, 2, 3, 4};
char *name;
struct pair {
    int first;
    long second;
};
struct pair origin = {1, 2};

int next(void) {
    counter = counter + 1;
    return counter < limit ? table[0] : ext_count;
}

int main(void) {
    return next();
}
