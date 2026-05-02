#include <stdio.h>

long long modexp(long long base, long long exp, long long mod) {
    long long res = 1;
    base %= mod;

    while (exp > 0) {
        if (exp & 1) res = (res * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return res;
}

long long generatePublic(long long g, long long privateKey, long long p) {
    return modexp(g, privateKey, p);
}

long long generateShared(long long receivedPublic, long long privateKey, long long p) {
    return modexp(receivedPublic, privateKey, p);
}

int main() {
    long long p, g;
    long long a, b; // private keys
    long long A, B; // public keys
    long long Ka, Kb;

    printf("Enter prime (p): ");
    scanf("%lld", &p);

    printf("Enter primitive root (g): ");
    scanf("%lld", &g);

    printf("Enter Alice's private key: ");
    scanf("%lld", &a);

    printf("Enter Bob's private key: ");
    scanf("%lld", &b);

    A = generatePublic(g, a, p);
    B = generatePublic(g, b, p);

    printf("Alice's Public Key: %lld\n", A);
    printf("Bob's Public Key: %lld\n", B);

    Ka = generateShared(B, a, p);
    Kb = generateShared(A, b, p);

    printf("Shared Secret (Alice): %lld\n", Ka);
    printf("Shared Secret (Bob): %lld\n", Kb);

    return 0;
}