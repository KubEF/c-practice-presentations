/* Задача 1: учебный потоковый шифр XOR.
   Шифрование и расшифрование -- одна и та же функция: c = m ^ key,
   m = c ^ key. Внимание: учебный пример, не криптостойкий!
   Компиляция: gcc -Wall -Wextra -std=c17 task01.c -o task01 */
#include <stdio.h>
#include <string.h>

static void xor_bytes(unsigned char key, const unsigned char *src,
                      unsigned char *dst, size_t n) {
    for (size_t i = 0; i < n; i++) {
        dst[i] = src[i] ^ key;
    }
}

static void print_hex(const unsigned char *buf, size_t n) {
    for (size_t i = 0; i < n; i++) {
        printf("%02x", buf[i]);
    }
    printf("\n");
}

int main(void) {
    const char *msg = "attack at dawn";
    size_t n = strlen(msg);
    unsigned char enc[64];
    unsigned char dec[64];
    unsigned char key = 0x42;

    xor_bytes(key, (const unsigned char *)msg, enc, n);
    printf("шифротекст: ");
    print_hex(enc, n);
    // шифротекст: 233636232129622336622623352c

    xor_bytes(key, enc, dec, n);   /* та же функция: инволюция */
    printf("расшифровка: %s\n", dec);
    // расшифровка: attack at dawn

    printf("ключ снова: %02x\n", (unsigned char)(enc[0] ^ msg[0]));
    // ключ снова: 42  (по известному байту текста -- см. задачу 12)
    return 0;
}
