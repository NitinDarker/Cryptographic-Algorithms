#include <stdio.h>

int P10[] = {3, 5, 2, 7, 4, 10, 1, 9, 8, 6};
int P8[] = {6, 3, 7, 4, 8, 5, 10, 9};
int IP[] = {2, 6, 3, 1, 4, 8, 5, 7};
int IPinv[] = {4, 1, 3, 5, 7, 2, 8, 6};
int EP[] = {4, 1, 2, 3, 2, 3, 4, 1};
int P4[] = {2, 4, 3, 1};

int S0[4][4] = {
    {1, 0, 3, 2},
    {3, 2, 1, 0},
    {0, 2, 1, 3},
    {3, 1, 3, 2}};

int S1[4][4] = {
    {0, 1, 2, 3},
    {2, 0, 1, 3},
    {3, 0, 1, 0},
    {2, 1, 0, 3}};

// Generic permutation
int permute(int input, int perm[], int n, int inputSize) {
    int output = 0;
    for (int i = 0; i < n; i++) {
        output <<= 1;
        output |= (input >> (inputSize - perm[i])) & 1;
    }
    return output;
}

// Circular left shift (5-bit halves)
int left_shift(int key, int shift) {
    int left = (key >> 5) & 0x1F;
    int right = key & 0x1F;

    left = ((left << shift) | (left >> (5 - shift))) & 0x1F;
    right = ((right << shift) | (right >> (5 - shift))) & 0x1F;

    return (left << 5) | right;
}

// Key generation
void generateKeys(int key, int *K1, int *K2) {
    int p10 = permute(key, P10, 10, 10);

    int ls1 = left_shift(p10, 1);
    *K1 = permute(ls1, P8, 8, 10);

    int ls2 = left_shift(ls1, 2);
    *K2 = permute(ls2, P8, 8, 10);
}

// Round function
int fk(int bits, int key) {
    int L = (bits >> 4) & 0xF;
    int R = bits & 0xF;

    int ep = permute(R, EP, 8, 4);
    ep ^= key;

    int l = (ep >> 4) & 0xF;
    int r = ep & 0xF;

    int row = ((l & 0x8) >> 2) | (l & 1);
    int col = (l >> 1) & 3;
    int s0 = S0[row][col];

    row = ((r & 0x8) >> 2) | (r & 1);
    col = (r >> 1) & 3;
    int s1 = S1[row][col];

    int p4 = permute((s0 << 2) | s1, P4, 4, 4);

    return ((L ^ p4) << 4) | R;
}

// Core S-DES transform
int sdes(int input, int K1, int K2) {
    int ip = permute(input, IP, 8, 8);

    int step1 = fk(ip, K1);

    int sw = ((step1 & 0xF) << 4) | ((step1 >> 4) & 0xF);

    int step2 = fk(sw, K2);

    return permute(step2, IPinv, 8, 8);
}

int main() {
    int key, input, choice;
    int K1, K2;

    printf("Enter 10-bit key (decimal): ");
    scanf("%d", &key);

    printf("Enter 8-bit input (decimal): ");
    scanf("%d", &input);

    generateKeys(key, &K1, &K2);

    printf("1. Encrypt\n2. Decrypt\nEnter choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        int result = sdes(input, K1, K2);
        printf("Encrypted: %d\n", result);
    } else if (choice == 2) {
        int result = sdes(input, K2, K1); // reverse keys
        printf("Decrypted: %d\n", result);
    } else {
        printf("Invalid choice\n");
    }

    return 0;
}