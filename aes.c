#include <stdio.h>
#include <stdint.h>
#include <string.h>

/* ================== 1. BẢNG HẰNG SỐ CỦA AES ================== */

// Bảng thay thế S-box (Substitution Box) tạo tính phi tuyến qua GF(2^8)
static const uint8_t sbox[256] = {
    0x63, 0x7c, 0x77, 0x7b, 0xf2, 0x6b, 0x6f, 0xc5, 0x30, 0x01, 0x67, 0x2b, 0xfe, 0xd7, 0xab, 0x76,
    0xca, 0x82, 0xc9, 0x7d, 0xfa, 0x59, 0x47, 0xf0, 0xad, 0xd4, 0xa2, 0xaf, 0x9c, 0xa4, 0x72, 0xc0,
    0xb7, 0xfd, 0x93, 0x26, 0x36, 0x3f, 0xf7, 0xcc, 0x34, 0xa5, 0xe5, 0xf1, 0x71, 0xd8, 0x31, 0x15,
    0x04, 0xc7, 0x23, 0xc3, 0x18, 0x96, 0x05, 0x9a, 0x07, 0x12, 0x80, 0xe2, 0xeb, 0x27, 0xb2, 0x75,
    0x09, 0x83, 0x2c, 0x1a, 0x1b, 0x6e, 0x5a, 0xa0, 0x52, 0x3b, 0xd6, 0xb3, 0x29, 0xe3, 0x2f, 0x84,
    0x53, 0xd1, 0x00, 0xed, 0x20, 0xfc, 0xb1, 0x5b, 0x6a, 0xcb, 0xbe, 0x39, 0x4a, 0x4c, 0x58, 0xcf,
    0xd0, 0xef, 0xaa, 0xfb, 0x43, 0x4d, 0x33, 0x85, 0x45, 0xf9, 0x02, 0x7f, 0x50, 0x3c, 0x9f, 0xa8,
    0x51, 0xa3, 0x40, 0x8f, 0x92, 0x9d, 0x38, 0xf5, 0xbc, 0xb6, 0xda, 0x21, 0x10, 0xff, 0xf3, 0xd2,
    0xcd, 0x0c, 0x13, 0xec, 0x5f, 0x97, 0x44, 0x17, 0xc4, 0xa7, 0x7e, 0x3d, 0x64, 0x5d, 0x19, 0x73,
    0x60, 0x81, 0x4f, 0xdc, 0x22, 0x2a, 0x90, 0x88, 0x46, 0xee, 0xb8, 0x14, 0xde, 0x5e, 0x0b, 0xdb,
    0xe0, 0x32, 0x3a, 0x0a, 0x49, 0x06, 0x24, 0x5c, 0xc2, 0xd3, 0xac, 0x62, 0x91, 0x95, 0xe4, 0x79,
    0xe7, 0xc8, 0x37, 0x6d, 0x8d, 0xd5, 0x4e, 0xa9, 0x6c, 0x56, 0xf4, 0xea, 0x65, 0x7a, 0xae, 0x08,
    0xba, 0x78, 0x25, 0x2e, 0x1c, 0xa6, 0xb4, 0xc6, 0xe8, 0xdd, 0x74, 0x1f, 0x4b, 0xbd, 0x8b, 0x8a,
    0x70, 0x3e, 0xb5, 0x66, 0x48, 0x03, 0xf6, 0x0e, 0x61, 0x35, 0x57, 0xb9, 0x86, 0xc1, 0x1d, 0x9e,
    0xe1, 0xf8, 0x98, 0x11, 0x69, 0xd9, 0x8e, 0x94, 0x9b, 0x1e, 0x87, 0xe9, 0xce, 0x55, 0x28, 0xdf,
    0x8c, 0xa1, 0x89, 0x0d, 0xbf, 0xe6, 0x42, 0x68, 0x41, 0x99, 0x2d, 0x0f, 0xb0, 0x54, 0xbb, 0x16
};

// Mảng Rcon (Round Constant) dùng để phá vỡ tính đối xứng trong Key Expansion
static const uint8_t Rcon[11] = {
    0x00, 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x1B, 0x36
};

/* ================== 2. QUÁ TRÌNH MỞ RỘNG KHÓA (KEY EXPANSION) ================== */

// Quá trình này tạo ra 11 khóa vòng (từ K_0 đến K_10), mỗi khóa 16 byte.
// Tổng cộng: 176 byte (Lưu trong mảng RoundKey).
void KeyExpansion(const uint8_t* key, uint8_t* RoundKey) {
    uint8_t temp[4];
    uint32_t i = 0;

    // 4 từ (word) đầu tiên chính là Khóa gốc
    while (i < 16) {
        RoundKey[i] = key[i];
        i++;
    }

    i = 16;
    while (i < 176) {
        // Lấy từ (4 bytes) trước đó
        for (int j = 0; j < 4; j++) temp[j] = RoundKey[i - 4 + j];

        if (i % 16 == 0) {
            // RotWord: Xoay vòng các byte
            uint8_t k = temp[0];
            temp[0] = temp[1];
            temp[1] = temp[2];
            temp[2] = temp[3];
            temp[3] = k;

            // SubWord: Thay thế qua S-box và XOR với Rcon
            temp[0] = sbox[temp[0]] ^ Rcon[i / 16];
            temp[1] = sbox[temp[1]];
            temp[2] = sbox[temp[2]];
            temp[3] = sbox[temp[3]];
        }

        // w_i = w_{i-4} XOR temp
        for (int j = 0; j < 4; j++) {
            RoundKey[i] = RoundKey[i - 16] ^ temp[j];
            i++;
        }
    }
}

/* ================== 3. CÁC PHÉP BIẾN ĐỔI TRONG VÒNG LẶP ================== */

// 3.1. AddRoundKey: XOR ma trận trạng thái với Khóa vòng (K_i)
void AddRoundKey(uint8_t round, uint8_t* state, const uint8_t* RoundKey) {
    for (int i = 0; i < 16; ++i) {
        state[i] ^= RoundKey[(round * 16) + i];
    }
}

// 3.2. SubBytes: Thay thế byte độc lập qua S-box
void SubBytes(uint8_t* state) {
    for (int i = 0; i < 16; ++i) {
        state[i] = sbox[state[i]];
    }
}

// 3.3. ShiftRows: Dịch vòng các hàng của ma trận
// Lưu ý: state[16] lưu trữ theo cột (Column-major)
// Cột 0: 0,1,2,3 | Cột 1: 4,5,6,7 | Cột 2: 8,9,10,11 | Cột 3: 12,13,14,15
void ShiftRows(uint8_t* state) {
    uint8_t temp;
    
    // Hàng 1: Dịch trái 1 byte (vị trí: 1, 5, 9, 13)
    temp = state[1];
    state[1] = state[5];
    state[5] = state[9];
    state[9] = state[13];
    state[13] = temp;

    // Hàng 2: Dịch trái 2 byte (vị trí: 2, 6, 10, 14)
    temp = state[2];
    state[2] = state[10];
    state[10] = temp;
    temp = state[6];
    state[6] = state[14];
    state[14] = temp;

    // Hàng 3: Dịch trái 3 byte (vị trí: 3, 7, 11, 15)
    temp = state[15];
    state[15] = state[11];
    state[11] = state[7];
    state[7] = state[3];
    state[3] = temp;
}

// Hàm bổ trợ cho MixColumns: Nhân với x (tức đa thức 0x02) trong GF(2^8)
uint8_t xtime(uint8_t x) {
    return (x << 1) ^ (((x >> 7) & 1) * 0x1b);
}

// 3.4. MixColumns: Trộn các cột bằng cách nhân ma trận trong trường GF(2^8)
void MixColumns(uint8_t* state) {
    uint8_t Tmp, Tm, t;
    for (int i = 0; i < 16; i += 4) { // Lặp qua 4 cột
        t   = state[i];
        Tmp = state[i] ^ state[i+1] ^ state[i+2] ^ state[i+3];
        
        Tm  = state[i] ^ state[i+1]; Tm = xtime(Tm); state[i] ^= Tm ^ Tmp;
        Tm  = state[i+1] ^ state[i+2]; Tm = xtime(Tm); state[i+1] ^= Tm ^ Tmp;
        Tm  = state[i+2] ^ state[i+3]; Tm = xtime(Tm); state[i+2] ^= Tm ^ Tmp;
        Tm  = state[i+3] ^ t;        Tm = xtime(Tm); state[i+3] ^= Tm ^ Tmp;
    }
}

/* ================== 4. QUY TRÌNH MÃ HÓA CHÍNH (CIPHER) ================== */

void AES_EncryptBlock(uint8_t* state, const uint8_t* RoundKey) {
    // Bước 1: Biến đổi khởi đầu (Pre-round) với K_0
    AddRoundKey(0, state, RoundKey);

    // Bước 2: 9 vòng lặp tiêu chuẩn (Vòng 1 đến 9)
    for (uint8_t round = 1; round < 10; ++round) {
        SubBytes(state);
        ShiftRows(state);
        MixColumns(state);
        AddRoundKey(round, state, RoundKey);
    }

    // Bước 3: Vòng lặp cuối cùng (Vòng 10) - Không có MixColumns
    SubBytes(state);
    ShiftRows(state);
    AddRoundKey(10, state, RoundKey);
}

/* ================== 5. HÀM MAIN KIỂM THỬ ================== */

void print_hex(const char* label, const uint8_t* data, int len) {
    printf("%s: ", label);
    for (int i = 0; i < len; i++) {
        printf("%02x ", data[i]);
    }
    printf("\n");
}

int main() {
    // 1. Dữ liệu đầu vào: Khóa 16-byte (128 bit)
    uint8_t key[16] = {
        0x24, 0x75, 0xA2, 0xB3, 0x34, 0x75, 0x56, 0x88, 
        0x31, 0xE2, 0x12, 0x00, 0x13, 0xAA, 0x54, 0x87
    };

    // Bản rõ (Plaintext) 16-byte
    uint8_t plaintext[16] = {
        0x00, 0x04, 0x12, 0x14, 0x12, 0x04, 0x12, 0x00, 0x0C, 0x00, 0x13, 0x11, 0x08, 0x23, 0x19, 0x19
    };

    // Buffer chứa khóa vòng (11 vòng * 16 byte = 176 byte)
    uint8_t RoundKey[176];

    print_hex("Plaintext", plaintext, 16);
    print_hex("Key   ", key, 16);

    // BƯỚC A: Mở rộng khóa
    KeyExpansion(key, RoundKey);

    // BƯỚC B: Tiến hành mã hóa (Kết quả sẽ ghi đè trực tiếp lên mảng plaintext)
    AES_EncryptBlock(plaintext, RoundKey);

    printf("\n");
    print_hex("Ciphertext", plaintext, 16);

    return 0;
}