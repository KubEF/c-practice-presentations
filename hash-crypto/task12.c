/* Задача 2: вскрытие однобайтового XOR.
   Урок: гамма без повторов обязательна -- ключ из одного байта
   восстанавливается по одному известному байту текста.
   Компиляция: gcc -Wall -Wextra -std=c17 task02.c -o task02 */
#include <stdio.h>
#include <string.h>

/* шифротекст = XOR открытого текста с ключом 0x42 (задача 11);
   текст: "attack at dawn, the gold is at the north gate" */
static const unsigned char cipher[] = {
    0x23, 0x36, 0x36, 0x23, 0x21, 0x29, 0x62, 0x23, 0x36, 0x62,
    0x26, 0x23, 0x35, 0x2c, 0x6e, 0x62, 0x36, 0x2a, 0x27, 0x62,
    0x25, 0x2d, 0x2e, 0x26, 0x62, 0x2b, 0x31, 0x62, 0x23, 0x36,
    0x62, 0x36, 0x2a, 0x27, 0x62, 0x2c, 0x2d, 0x30, 0x36, 0x2a,
    0x62, 0x25, 0x23, 0x36, 0x27
};

int main(void) {
    size_t n = sizeof cipher;
    unsigned char buf[80];

    /* а) известный фрагмент "attack" -- ключ из первого байта */
    unsigned char key = cipher[0] ^ (unsigned char)'a';
    printf("ключ по известному байту: %02x\n", key);
    // ключ по известному байту: 42

    /* б) восстановленный текст */
    for (size_t i = 0; i < n; i++) {
        buf[i] = (unsigned char)(cipher[i] ^ key);
    }
    buf[n] = '\0';
    printf("текст: %s\n", buf);
    // текст: attack at dawn, the gold is at the north gate

    /* в) перебор: ключ максимизирует число строчных букв и пробелов */
    int best = -1;
    int best_score = -1;
    for (int k = 1; k < 256; k++) {
        int score = 0;
        for (size_t i = 0; i < n; i++) {
            unsigned char c = (unsigned char)(cipher[i] ^ (unsigned char)k);
            if ((c >= 'a' && c <= 'z') || c == ' ') {
                score++;
            }
        }
        if (score > best_score) {
            best_score = score;
            best = k;
        }
    }
    printf("перебор: ключ=%02x, совпадений=%d из %zu\n",
           (unsigned char)best, best_score, n);
    // перебор: ключ=42, совпадений=44 из 45 (запятая не в «алфавите»)
    return 0;
}
