#include <stdio.h>
#include <stdlib.h>


int compare(const void *a, const void *b) {
    long long x = *(long long *)a;
    long long y = *(long long *)b;
    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}

long long pthFactor(long long n, long long p) {
    long long factors[200000];
    int count = 0;

   
    for (long long i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            factors[count++] = i;          
            if (i != n / i) {
                factors[count++] = n / i; 
            }
        }
    }
    qsort(factors, count, sizeof(long long), compare);

    
    if (p > count) return 0;
    return factors[p - 1];
}

int main() {
    printf("%lld\n", pthFactor(10, 3));   
    printf("%lld\n", pthFactor(10, 5));   
    printf("%lld\n", pthFactor(36, 5));   
    printf("%lld\n", pthFactor(36, 9));   
    printf("%lld\n", pthFactor(1, 1));    
    return 0;
}