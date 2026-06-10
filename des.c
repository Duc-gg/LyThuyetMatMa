#include <stdio.h>
#include <stdint.h>

const int IP_Table[64] = {
    58, 50, 42, 34, 26, 18, 10, 2,  60, 52, 44, 36, 28, 20, 12, 4,
    62, 54, 46, 38, 30, 22, 14, 6,  64, 56, 48, 40, 32, 24, 16, 8,
    57, 49, 41, 33, 25, 17,  9, 1,  59, 51, 43, 35, 27, 19, 11, 3,
    61, 53, 45, 37, 29, 21, 13, 5,  63, 55, 47, 39, 31, 23, 15, 7
};

const int FP_Table[64] = {
    40, 8, 48, 16, 56, 24, 64, 32,  39, 7, 47, 15, 55, 23, 63, 31,
    38, 6, 46, 14, 54, 22, 62, 30,  37, 5, 45, 13, 53, 21, 61, 29,
    36, 4, 44, 12, 52, 20, 60, 28,  35, 3, 43, 11, 51, 19, 59, 27,
    34, 2, 42, 10, 50, 18, 58, 26,  33, 1, 41,  9, 49, 17, 57, 25
};

const int PC1_Table[56] = {
    57, 49, 41, 33, 25, 17,  9,  1, 58, 50, 42, 34, 26, 18,
    10,  2, 59, 51, 43, 35, 27, 19, 11,  3, 60, 52, 44, 36,
    63, 55, 47, 39, 31, 23, 15,  7, 62, 54, 46, 38, 30, 22,
    14,  6, 61, 53, 45, 37, 29, 21, 13,  5, 28, 20, 12,  4
};

const int PC2_Table[48] = {
    14, 17, 11, 24,  1,  5,  3, 28, 15,  6, 21, 10,
    23, 19, 12,  4, 26,  8, 16,  7, 27, 20, 13,  2,
    41, 52, 31, 37, 47, 55, 30, 40, 51, 45, 33, 48,
    44, 49, 39, 56, 34, 53, 46, 42, 50, 36, 29, 32
};

const int Shift_Table[16] = {1, 1, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 1};

const int E_Table[48] = {
    32,  1,  2,  3,  4,  5,   4,  5,  6,  7,  8,  9,
     8,  9, 10, 11, 12, 13,  12, 13, 14, 15, 16, 17,
    16, 17, 18, 19, 20, 21,  20, 21, 22, 23, 24, 25,
    24, 25, 26, 27, 28, 29,  28, 29, 30, 31, 32,  1
};

const int P_Table[32] = {
    16,  7, 20, 21, 29, 12, 28, 17,  1, 15, 23, 26,  5, 18, 31, 10,
     2,  8, 24, 14, 32, 27,  3,  9, 19, 13, 30,  6, 22, 11,  4, 25
};

const int S_Box[8][64] = {
    {14,4,13,1,2,15,11,8,3,10,6,12,5,9,0,7, 0,15,7,4,14,2,13,1,10,6,12,11,9,5,3,8, 4,1,14,8,13,6,2,11,15,12,9,7,3,10,5,0, 15,12,8,2,4,9,1,7,5,11,3,14,10,0,6,13},
    {15,1,8,14,6,11,3,4,9,7,2,13,12,0,5,10, 3,13,4,7,15,2,8,14,12,0,1,10,6,9,11,5, 0,14,7,11,10,4,13,1,5,8,12,6,9,3,2,15, 13,8,10,1,3,15,4,2,11,6,7,12,0,5,14,9},
    {10,0,9,14,6,3,15,5,1,13,12,7,11,4,2,8, 13,7,0,9,3,4,6,10,2,8,5,14,12,11,15,1, 13,6,4,9,8,15,3,0,11,1,2,12,5,10,14,7, 1,10,13,0,6,9,8,7,4,15,14,3,11,5,2,12},
    {7,13,14,3,0,6,9,10,1,2,8,5,11,12,4,15, 13,8,11,5,6,15,0,3,4,7,2,12,1,10,14,9, 10,6,9,0,12,11,7,13,15,1,3,14,5,2,8,4, 3,15,0,6,10,1,13,8,9,4,5,11,12,7,2,14},
    {2,12,4,1,7,10,11,6,8,5,3,15,13,0,14,9, 14,11,2,12,4,7,13,1,5,0,15,10,3,9,8,6, 4,2,1,11,10,13,7,8,15,9,12,5,6,3,0,14, 11,8,12,7,1,14,2,13,6,15,0,9,10,4,5,3},
    {12,1,10,15,9,2,6,8,0,13,3,4,14,7,5,11, 10,15,4,2,7,12,9,5,6,1,13,14,0,11,3,8, 9,14,15,5,2,8,12,3,7,0,4,10,1,13,11,6, 4,3,2,12,9,5,15,10,11,14,1,7,6,0,8,13},
    {4,11,2,14,15,0,8,13,3,12,9,7,5,10,6,1, 13,0,11,7,4,9,1,10,14,3,5,12,2,15,8,6, 1,4,11,13,12,3,7,14,10,15,6,8,0,5,9,2, 6,11,13,8,1,4,10,7,9,5,0,15,14,2,3,12},
    {13,2,8,4,6,15,11,1,10,9,3,14,5,0,12,7, 1,15,13,8,10,3,7,4,12,5,6,11,0,14,9,2, 7,11,4,1,9,12,14,2,0,6,10,13,15,3,5,8, 2,1,14,7,4,10,8,13,15,12,9,0,3,5,6,11}
};


// Hàm hoán vị bit chung
uint64_t permute(uint64_t input, const int *table, int table_size, int input_size) {
    uint64_t result = 0;
    for (int i = 0; i < table_size; i++) {
        int bit_pos = input_size - table[i]; // DES tables dùng index từ 1 (trái sang phải)
        uint64_t bit = (input >> bit_pos) & 1ULL;
        result |= (bit << (table_size - 1 - i));
    }
    return result;
}

// Sinh 16 Khóa vòng (Key Generation)
void generate_subkeys(uint64_t key, uint64_t subkeys[16]) {
    // 1. Loại bỏ bit chẵn lẻ (PC-1) - Trích xuất 56 bit
    uint64_t k56 = permute(key, PC1_Table, 56, 64);
    printf("[PC-1] Khoa 56-bit sau Parity Drop : 0x%014llX\n\n", k56);
    // Tách C0 và D0 (mỗi nửa 28 bit)
    uint32_t C = (k56 >> 28) & 0x0FFFFFFF;
    uint32_t D = k56 & 0x0FFFFFFF;
    
    for (int i = 0; i < 16; i++) {
        // 2. Dịch trái (Shift Left)
        int shift = Shift_Table[i];
        C = ((C << shift) | (C >> (28 - shift))) & 0x0FFFFFFF;
        D = ((D << shift) | (D >> (28 - shift))) & 0x0FFFFFFF;
        
        // 3. Hoán vị nén (PC-2) để tạo khóa vòng 48 bit
        uint64_t cd = ((uint64_t)C << 28) | D;
        subkeys[i] = permute(cd, PC2_Table, 48, 56);
        printf("  + Vong %02d | Dich %d bit | Khoa nen PC-2 (K%02d): 0x%012llX\n", i + 1, shift, i + 1, subkeys[i]);
    }
}

// Hàm f (Trái tim của thuật toán DES)
uint32_t f_function(uint32_t R, uint64_t K) {
    // 1. Hoán vị mở rộng (E P-box): 32 bit -> 48 bit
    uint64_t expanded_R = permute(R, E_Table, 48, 32);
    
    // 2. Trộn khóa (Whitener): XOR với K
    uint64_t xor_res = expanded_R ^ K;
    
    // 3. Nhóm S-box (Substitution)
    uint32_t sbox_output = 0;
    for (int i = 0; i < 8; i++) {
        // Lấy từng nhóm 6 bit từ trái sang phải
        int shift_amount = 42 - (i * 6);
        uint8_t group_6bit = (xor_res >> shift_amount) & 0x3F;
        
        // Tính hàng và cột cho S-Box
        int row = ((group_6bit & 0x20) >> 4) | (group_6bit & 0x01); // Lấy bit đầu và cuối
        int col = (group_6bit & 0x1E) >> 1; // Lấy 4 bit giữa
        
        uint32_t s_val = S_Box[i][row * 16 + col];
        sbox_output |= (s_val << (28 - (i * 4))); // Ghép 4 bit vào kết quả 32 bit
    }
    printf("    + Dau ra sau S-Box : 0x%08X\n", sbox_output);
    
    uint32_t pbox_output = (uint32_t)permute(sbox_output, P_Table, 32, 32);

    printf("    + Dau ra sau P-Box : 0x%08X\n", pbox_output);
    return pbox_output;
}

// Khối xử lý chính (dùng chung cho Mã hóa và Giải mã)
uint64_t des_process(uint64_t input, uint64_t subkeys[16], int is_decrypt) {
    // Bước 1: Hoán vị đầu (IP)
    uint64_t ip_res = permute(input, IP_Table, 64, 64);
    
    // Bước 2: Chia khối
    uint32_t L = (ip_res >> 32) & 0xFFFFFFFF;
    uint32_t R = ip_res & 0xFFFFFFFF;
    
    // Bước 3: 16 vòng Feistel
    for (int i = 0; i < 16; i++) {
        uint32_t L_prev = L;
        uint32_t R_prev = R;
        
        L = R_prev;
        // Nếu giải mã, thứ tự khóa ngược lại từ K16 về K1
        uint64_t round_key = is_decrypt ? subkeys[15 - i] : subkeys[i]; 
        R = L_prev ^ f_function(R_prev, round_key);
        printf("Vong %02d | Khoa K: 0x%012llX | L: 0x%08X | R: 0x%08X\n", i + 1, round_key, L, R);
    }
    
    // Bước 4: Hoán đổi cuối cùng (Ghép R16 và L16)
    uint64_t pre_output = ((uint64_t)R << 32) | (uint64_t)L;
    
    // Bước 5: Hoán vị cuối (IP^-1 hoặc FP)
    return permute(pre_output, FP_Table, 64, 64);
}

int main() {
    uint64_t key       = 0xAABB09182736CCDD;
    uint64_t plaintext = 0x123456ABCD132536; 
    
    printf("Plaintext: 0x%016llX\n", plaintext);
    printf("Key   : 0x%016llX\n\n", key);

    uint64_t subkeys[16];
    generate_subkeys(key, subkeys);
    
    // Mã hóa
    uint64_t ciphertext = des_process(plaintext, subkeys, 0);
    printf("-> Ciphertext: 0x%016llX\n", ciphertext);
    
    // Giải mã
    uint64_t decryptedtext = des_process(ciphertext, subkeys, 1);
    printf("-> Deciphertext: 0x%016llX\n", decryptedtext);
    
    if (plaintext == decryptedtext) {
        printf("\nSuccess!\n");
    } else {
        printf("\nFail!\n");
    }
    
    return 0;
}