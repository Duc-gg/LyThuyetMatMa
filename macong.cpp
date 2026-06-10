#include <iostream>
using namespace std;
int main (){
    char plaintext[100] = "hello";
    char ciphertext[100] = "";
    int i;
    for (i = 0; plaintext[i] != '\0'; i++){
        if (plaintext[i] >= 'A' && plaintext[i] <= 'Z') {
            ciphertext[i] = (plaintext[i] - 'A' + 15) % 26 + 'A';
        }
        else if (plaintext[i] >= 'a' && plaintext[i] <= 'z') {
            ciphertext[i] = (plaintext[i] - 'a' + 15) % 26 + 'a';
        }
        else {
            ciphertext[i] = plaintext[i]; // giữ nguyên khoảng trắng
        }
    }
    ciphertext[i] = '\0';

    cout << ciphertext;
}