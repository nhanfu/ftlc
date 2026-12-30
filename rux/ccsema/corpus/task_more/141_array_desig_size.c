struct P { int x; int y; };
struct P arr[] = { [2] = {7, 8}, [0] = {1, 2} };
int nums[] = { [4] = 7, [1] = 2 };
int main(void) { return arr[2].y + arr[0].x + nums[4] + nums[1]; }
