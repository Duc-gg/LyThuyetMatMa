#include <stdio.h>
#include <string.h>
#include <ctype.h>

void vigenereEncrypt(char text[], char key[], char result[]) {
    int textLen = strlen(text);
    int keyLen = strlen(key);
    int j = 0; 
    for (int i = 0; i < textLen; i++) {
        char c = text[i];
        if (isalpha(c)) {
            char textBase = isupper(c) ? 'A' : 'a';
            char keyChar = key[j % keyLen];
            char keyBase = isupper(keyChar) ? 'A' : 'a';
            int shift = keyChar - keyBase;
            // C = (P + K) % 26
            result[i] = (c - textBase + shift) % 26 + textBase;
            j++; 
        } else {

            result[i] = c;
        }
    }
    result[textLen] = '\0';
}

// Hàm giải mã Vigenere
void vigenereDecrypt(char cipher[], char key[], char result[]) {
    int cipherLen = strlen(cipher);
    int keyLen = strlen(key);
    int j = 0;

    for (int i = 0; i < cipherLen; i++) {
        char c = cipher[i];

        if (isalpha(c)) {
            char cipherBase = isupper(c) ? 'A' : 'a';
            char keyChar = key[j % keyLen];
            char keyBase = isupper(keyChar) ? 'A' : 'a';

            int shift = keyChar - keyBase;

            // Công thức giải mã: P = (C - K + 26) % 26 
            // (+26 để tránh số âm trong toán tử chia lấy dư của C)
            result[i] = (c - cipherBase - shift + 26) % 26 + cipherBase;
            
            j++; 
        } else {
            result[i] = c;
        }
    }
    result[cipherLen] = '\0';
}

int main() {
    char text[] = "She is listening";
    char key[] = "PASCAL"; // Từ khóa mã hóa
    
    char ciphertext[1000];
    char decryptedtext[1000];

    printf("--- HE THONG MAT MA VIGENERE ---\n");
    printf("Van ban goc: %s\n", text);
    printf("Tu khoa (Key): %s\n\n", key);

    vigenereEncrypt(text, key, ciphertext);
    printf("Van ban MA HOA (Ciphertext): %s\n", ciphertext);

    vigenereDecrypt(ciphertext, key, decryptedtext);
    printf("Plaintext (Decrypted):  %s\n", decryptedtext);

    return 0;
}