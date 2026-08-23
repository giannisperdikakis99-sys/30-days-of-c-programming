#include <stdio.h>

#define MAX_N 50

long memo[MAX_N];
int computed[MAX_N];

long naive_calls = 0;
long memo_calls = 0;

long fib_naive(int n) {
    naive_calls++;
    if (n <= 1) {
        return n;
    }
    return fib_naive(n - 1) + fib_naive(n - 2);
}

long fib_memo(int n) {
    memo_calls++;
    if (n <= 1) {
        return n;
    }
    if (computed[n]) {
        return memo[n];
    }
    long result = fib_memo(n - 1) + fib_memo(n - 2);
    memo[n] = result;
    computed[n] = 1;
    return result;
}

int main(void) {
    int n = 25;

    long naive_result = fib_naive(n);
    long memo_result = fib_memo(n);

    printf("fib_naive(%d) = %ld, calls = %ld\n", n, naive_result, naive_calls);
    printf("fib_memo(%d)  = %ld, calls = %ld\n", n, memo_result, memo_calls);

    return 0;
}
