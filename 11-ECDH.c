#include <stdio.h>

int a = 2, b = 2, p = 17;

struct Point {
    int x, y;
};

int modInverse(int n, int mod) {
    n = (n % mod + mod) % mod;
    for (int x = 1; x < mod; x++) {
        if ((n * x) % mod == 1) return x;
    }
    return -1;
}

struct Point add(struct Point P, struct Point Q) {
    struct Point R;
    int lambda;

    if (P.x == Q.x && P.y == Q.y) {
        int num = (3 * P.x * P.x + a) % p;
        int den = modInverse(2 * P.y, p);
        lambda = (num * den) % p;
    } else {
        int num = (Q.y - P.y + p) % p;
        int den = modInverse(Q.x - P.x + p, p);
        lambda = (num * den) % p;
    }

    R.x = (lambda * lambda - P.x - Q.x + 2 * p) % p;
    R.y = (lambda * (P.x - R.x) - P.y + p) % p;
    return R;
}

struct Point scalarMul(struct Point P, int k) {
    struct Point result = P;
    k--;

    while (k > 0) {
        result = add(result, P);
        k--;
    }
    return result;
}

struct Point ecdh(struct Point P, int privateKey) {
    return scalarMul(P, privateKey);
}

int main() {
    struct Point G = {5, 1};
    int nA, nB;
    int choice;

    printf("Base Point G: (%d, %d)\n", G.x, G.y);

    printf("Enter Alice private key: ");
    scanf("%d", &nA);

    printf("Enter Bob private key: ");
    scanf("%d", &nB);

    struct Point PA = ecdh(G, nA);
    struct Point PB = ecdh(G, nB);

    printf("Alice Public Key: (%d, %d)\n", PA.x, PA.y);
    printf("Bob Public Key: (%d, %d)\n", PB.x, PB.y);

    while (1) {
        printf("\n1. Compute Shared Secret\n2. Exit\nEnter choice: ");
        scanf("%d", &choice);

        if (choice == 2) break;

        if (choice == 1) {
            struct Point KA = ecdh(PB, nA);
            struct Point KB = ecdh(PA, nB);

            printf("Shared Secret (Alice): (%d, %d)\n", KA.x, KA.y);
            printf("Shared Secret (Bob): (%d, %d)\n", KB.x, KB.y);
        } else {
            printf("Invalid choice\n");
        }
    }

    return 0;
}