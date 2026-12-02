/* Задача 7: AES-256-CBC через OpenSSL EVP.
   Современный подход: EVP_* API (не низкоуровневые AES_*).
   IV здесь фиксированный -- только для воспроизводимого вывода!
   В реальном протоколе IV случайный и уникальный, а режим -- GCM
   (встроенная целостность), не CBC.
   Компиляция: gcc -Wall -Wextra -std=c17 task07.c -lcrypto -o task07 */
#include <stdio.h>
#include <string.h>
#include <openssl/evp.h>

/* 32 байта ключа и 16 байт IV; в демо -- константы, в проде -- CSPRNG */
static const unsigned char key[32] = {
    0x60, 0x3d, 0xeb, 0x10, 0x15, 0xca, 0x71, 0xbe,
    0x2b, 0x73, 0xae, 0xf0, 0x85, 0x7d, 0x77, 0x81,
    0x1e, 0x35, 0x45, 0xc4, 0x75, 0x9a, 0xe9, 0x06,
    0x9a, 0xc7, 0x32, 0xa1, 0x45, 0x3e, 0x1c, 0xb2
};
static const unsigned char iv[16] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
    0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f
};

static void print_hex(const char *title, const unsigned char *buf, int n) {
    printf("%s: ", title);
    for (int i = 0; i < n; i++) {
        printf("%02x", buf[i]);
    }
    printf("\n");
}

int main(void) {
    const char *msg = "session key: 0x2a7f";
    int mlen = (int)strlen(msg);
    unsigned char enc[128];
    unsigned char dec[128];
    int elen = 0;
    int elen2 = 0;
    int dlen = 0;
    int dlen2 = 0;

    /* шифрование: Init -> Update -> Final (Final добавляет PKCS#7 padding) */
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv);
    EVP_EncryptUpdate(ctx, enc, &elen, (const unsigned char *)msg, mlen);
    EVP_EncryptFinal_ex(ctx, enc + elen, &elen2);
    elen += elen2;
    EVP_CIPHER_CTX_free(ctx);
    print_hex("шифротекст", enc, elen);
    // шифротекст: 55b40ad58974eba004f1b3a3d6c979063e82d7f7d1e2bdb46de7971bf82dfbcb

    /* расшифрование теми же вызовами с Decrypt* */
    ctx = EVP_CIPHER_CTX_new();
    EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv);
    EVP_DecryptUpdate(ctx, dec, &dlen, enc, elen);
    EVP_DecryptFinal_ex(ctx, dec + dlen, &dlen2);
    dlen += dlen2;
    EVP_CIPHER_CTX_free(ctx);
    dec[dlen] = '\0';
    printf("расшифровка (%d байт): %s\n", dlen, dec);
    // расшифровка (20 байт): session key: 0x2a7f
    return 0;
}
