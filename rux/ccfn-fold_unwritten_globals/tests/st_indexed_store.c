int arr[4] = {1, 2, 3, 4};
void w(int i) { arr[i] = 9; }
int f(void) { return arr[1] + arr[3]; }
int main(void) { w(2); return f(); }
