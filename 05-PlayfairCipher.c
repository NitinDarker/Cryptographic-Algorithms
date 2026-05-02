#include <ctype.h>
#include <stdio.h>
#include <string.h>

#define SIZE 5

void generateMatrix(char key[], char matrix[SIZE][SIZE]) {
    int used[26] = {0};
    int k = 0;

    used['J' - 'A'] = 1;

    for (int i = 0; key[i]; i++) {
        char ch = toupper(key[i]);
        if (!isalpha(ch))
            continue;
        if (ch == 'J')
            ch = 'I';

        if (!used[ch - 'A']) {
            matrix[k / 5][k % 5] = ch;
            used[ch - 'A'] = 1;
            k++;
        }
    }

    for (int i = 0; i < 26; i++) {
        if (!used[i]) {
            matrix[k / 5][k % 5] = 'A' + i;
            k++;
        }
    }
}

void findPos(char matrix[SIZE][SIZE], char ch, int *r, int *c) {
    if (ch == 'J')
        ch = 'I';

    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (matrix[i][j] == ch) {
                *r = i;
                *c = j;
                return;
            }
}

void playfair(char text[], char matrix[SIZE][SIZE], int dir) {
    for (int i = 0; text[i]; i += 2) {
        int r1, c1, r2, c2;

        findPos(matrix, text[i], &r1, &c1);
        findPos(matrix, text[i + 1], &r2, &c2);

        if (r1 == r2) {
            text[i] = matrix[r1][(c1 + dir + SIZE) % SIZE];
            text[i + 1] = matrix[r2][(c2 + dir + SIZE) % SIZE];
        } else if (c1 == c2) {
            text[i] = matrix[(r1 + dir + SIZE) % SIZE][c1];
            text[i + 1] = matrix[(r2 + dir + SIZE) % SIZE][c2];
        } else {
            text[i] = matrix[r1][c2];
            text[i + 1] = matrix[r2][c1];
        }
    }
}

void preprocess(char text[]) {
    char temp[100];
    int k = 0;

    for (int i = 0; text[i]; i++) {
        if (isalpha(text[i])) {
            char ch = toupper(text[i]);
            if (ch == 'J')
                ch = 'I';
            temp[k++] = ch;
        }
    }
    temp[k] = '\0';

    int i = 0, j = 0;
    while (temp[i]) {
        text[j++] = temp[i];

        if (!temp[i + 1]) {
            text[j++] = 'X';
            break;
        }

        if (temp[i] == temp[i + 1]) {
            text[j++] = 'X';
            i++;
        } else {
            text[j++] = temp[i + 1];
            i += 2;
        }
    }

    text[j] = '\0';
}

int main() {
    char key[100], text[100];
    char matrix[SIZE][SIZE];
    int choice;

    printf("Enter key: ");
    fgets(key, sizeof(key), stdin);
    key[strcspn(key, "\n")] = '\0';

    generateMatrix(key, matrix);

    printf("Enter text: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';

    preprocess(text);

    printf("1. Encrypt\n2. Decrypt\nEnter choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        playfair(text, matrix, +1);
        printf("Encrypted: %s\n", text);
    } else if (choice == 2) {
        playfair(text, matrix, -1);
        printf("Decrypted: %s\n", text);
    } else {
        printf("Invalid choice\n");
    }

    return 0;
}