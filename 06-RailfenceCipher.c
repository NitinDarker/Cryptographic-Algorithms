#include <stdio.h>
#include <string.h>

void railFenceEncrypt(char text[], int key) {
    int len = strlen(text);
    char rail[key][len];

    for (int i = 0; i < key; i++)
        for (int j = 0; j < len; j++)
            rail[i][j] = '\0';

    int row = 0, dir = 1;

    for (int i = 0; i < len; i++) {
        rail[row][i] = text[i];

        if (row == 0) dir = 1;
        else if (row == key - 1) dir = -1;

        row += dir;
    }

    int k = 0;
    for (int i = 0; i < key; i++)
        for (int j = 0; j < len; j++)
            if (rail[i][j] != '\0')
                text[k++] = rail[i][j];

    text[k] = '\0';
}

void railFenceDecrypt(char text[], int key) {
    int len = strlen(text);
    char rail[key][len];

    for (int i = 0; i < key; i++)
        for (int j = 0; j < len; j++)
            rail[i][j] = '\0';

    int row = 0, dir = 1;

    for (int i = 0; i < len; i++) {
        rail[row][i] = '*';

        if (row == 0) dir = 1;
        else if (row == key - 1) dir = -1;

        row += dir;
    }

    int k = 0;
    for (int i = 0; i < key; i++)
        for (int j = 0; j < len; j++)
            if (rail[i][j] == '*' && k < len) 
                rail[i][j] = text[k++];

    row = 0; dir = 1;
    k = 0;

    for (int i = 0; i < len; i++) {
        text[k++] = rail[row][i];

        if (row == 0) dir = 1;
        else if (row == key - 1) dir = -1;

        row += dir;
    }
    text[k] = '\0';
}

int main() {
    char text[100];
    int key, choice;

    printf("Enter text: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';

    printf("Enter number of rails: ");
    scanf("%d", &key);

    printf("1. Encrypt\n2. Decrypt\nEnter choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        railFenceEncrypt(text, key);
        printf("Encrypted: %s\n", text);
    } else if (choice == 2) {
        railFenceDecrypt(text, key);
        printf("Decrypted: %s\n", text);
    } else {
        printf("Invalid choice\n");
    }

    return 0;
}