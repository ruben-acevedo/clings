// 08 - Loops: for, while, do-while
//
//   for (int i = 0; i < n; i++) { ... }   // when you know how many iterations
//   while (condition) { ... }             // tests before each iteration
//   do { ... } while (condition);         // runs at least once
// break leaves the loop; continue skips to the next iteration.
//
// TASK: 1) fix sum_to (it must add 1 + 2 + ... + n);
//       2) implement count_digits (0 has 1 digit; 12345 has 5);
//       3) implement is_prime (1 if n is prime, 0 if not).
// HINT: sum_to stops one iteration too early. Look at the for condition.
// HINT: count_digits: divide n by 10 until it reaches 0, counting the iterations (do-while fits well).
// HINT: is_prime: n < 2 is not prime; test whether some i from 2 to n-1 divides n (n % i == 0).
#include <assert.h>

int sum_to(int n) {
    int total = 0;
    for (int i = 1; i <= n; i++)
        total += i;
    return total;
}

int count_digits(int n) {
    int digits = 0;
    do {
        digits++;
        n /= 10;
    } while (n != 0);
    return digits;
}

int is_prime(int n) {
    if (n < 2)
        return 0;
    for (int i = 2; i * i <= n; i++)
        if (n % i == 0)
            return 0;
    return 1;
}

int main(void) {
    assert(sum_to(1) == 1);
    assert(sum_to(10) == 55);

    assert(count_digits(0) == 1);
    assert(count_digits(7) == 1);
    assert(count_digits(12345) == 5);

    assert(!is_prime(0) && !is_prime(1));
    assert(is_prime(2) && is_prime(3) && is_prime(97));
    assert(!is_prime(4) && !is_prime(91));
    return 0;
}
