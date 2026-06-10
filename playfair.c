#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define SIZE 5

int mod5(int a) {
    return (a % 5 + 5) % 5;
}

void prepareText(char text[], char prepared[]) {
    int len = strlen(text);
    int j = 0;
    for (int i = 0; i < len; i++) {
        if (isalpha(text[i])) {
            char c = toupper(text[i]);
            if (c == 'J') c = 'I'; 
            prepared[j++] = c;
        }
    }
    prepared[j] = '\0';

    // Chèn 'X' nếu có 2 ký tự giống nhau liên tiếp
    char temp[1000];
    int k = 0;
    for (int i = 0; i < j; i++) {
        temp[k++] = prepared[i];
        if (i + 1 < j && prepared[i] == prepared[i + 1]) {
            temp[k++] = 'X';
        }
    }
    
    // Nếu độ dài lẻ, thêm 'X' vào cuối
    if (k % 2 != 0) {
        temp[k++] = 'X';
    }
    temp[k] = '\0';
    strcpy(prepared, temp);
}

void search(char keyT[SIZE][SIZE], char a, char b, int pos[]) {
    if (a == 'J') a = 'I';
    if (b == 'J') b = 'I';

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (keyT[i][j] == a) {
                pos[0] = i; pos[1] = j;
            } else if (keyT[i][j] == b) {
                pos[2] = i; pos[3] = j;
            }
        }
    }
}

// isEncrypt = 1: Mã hóa, isEncrypt = 0: Giải mã
void playfairProcess(char str[], char keyT[SIZE][SIZE], int isEncrypt) {
    int pos[4];
    int len = strlen(str);
    int shift = isEncrypt ? 1 : -1;

    for (int i = 0; i < len; i += 2) {
        search(keyT, str[i], str[i + 1], pos);

        if (pos[0] == pos[2]) {
            str[i] = keyT[pos[0]][mod5(pos[1] + shift)];
            str[i + 1] = keyT[pos[0]][mod5(pos[3] + shift)];
        }
        else if (pos[1] == pos[3]) {
            str[i] = keyT[mod5(pos[0] + shift)][pos[1]];
            str[i + 1] = keyT[mod5(pos[2] + shift)][pos[1]];
        }
        else {
            str[i] = keyT[pos[0]][pos[3]];
            str[i + 1] = keyT[pos[2]][pos[1]];
        }
    }
}

void printKeyTable(char keyT[SIZE][SIZE]) {
    printf("Ma tran khoa Playfair 5x5:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", keyT[i][j]);
        }
        printf("\n");
    }
    printf("--------------------------\n");
}

int main() {
    char text[] = "hello";
    
    char keyTable[SIZE][SIZE] = {
        {'L', 'G', 'D', 'B', 'A'},
        {'Q', 'M', 'H', 'E', 'C'},
        {'U', 'R', 'N', 'I', 'F'},  // Ô 'I/J' lấy ký tự 'I' làm đại diện
        {'X', 'V', 'S', 'O', 'K'},
        {'Z', 'Y', 'W', 'T', 'P'}
    };
    char preparedText[1000];

    printf("Plaintext: %s\n\n", text);
    printKeyTable(keyTable);

    prepareText(text, preparedText);
    printf("Van ban sau khi chuan bi (ghep cap): %s\n", preparedText);

    playfairProcess(preparedText, keyTable, 1);
    printf("Van ban MA HOA (Ciphertext): %s\n", preparedText);

    playfairProcess(preparedText, keyTable, 0);
    printf("Van ban GIAI MA (Decrypted): %s\n", preparedText);

    return 0;
}