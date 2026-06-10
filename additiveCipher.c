#include <stdio.h>
#include <string.h>

// Hàm nhận vào chuỗi gốc (plaintext), khóa (key) và mảng để chứa kết quả (ciphertext)
void Cipher(const char plaintext[], int key, char ciphertext[]) {
    int i = 0;
    size_t len = strlen(plaintext);

    for (i = 0; i < len; i++) {
        if (plaintext[i] >= 'a' && plaintext[i] <= 'z') {
            ciphertext[i] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"[(plaintext[i] - 'a' + key) % 26];
        } else {
            ciphertext[i] = plaintext[i]; 
        }
    }
    
    ciphertext[i] = '\0'; 
}

void Decipher(const char ciphertext[], int key, char plaintext[]) {
    int i = 0;
    size_t len = strlen(ciphertext);

    for (i = 0; i < len; i++) {
        if (ciphertext[i] >= 'A' && ciphertext[i] <= 'Z') {
            plaintext[i] = "abcdefghijklmnopqrstuvwxyz"[(ciphertext[i] - 'A' - key + 26) % 26];
        } else {
            plaintext[i] = ciphertext[i]; 
        }
    }
    
    // Đặt dấu kết thúc chuỗi chuẩn xác tại vị trí i
    plaintext[i] = '\0'; 
}
int main() {
    char plaintext[1000] = "hello";
    char ciphertext[1000]; 

    Cipher(plaintext, 15, ciphertext);
    Decipher(ciphertext, 15, plaintext);

    // In kết quả kiểm tra
    printf("Plaintext : %s\n", plaintext);
    printf("Ciphertext: %s\n", ciphertext);


    return 0;
}