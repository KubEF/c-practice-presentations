#include "crypto.h"

/* Задачи 8-12: допишите тела функций из crypto.h.
   Строки (void)x; -- заглушки, чтобы компилятор не ругался;
   удалите их, когда напишете функцию.
   Проверка: tests/run.sh 08 09 ... */

/* Задача 8 */
void xor_bytes(unsigned char key, const unsigned char *src, unsigned char *dst, size_t n) {
    /* TODO */
    (void)key;
    (void)src;
    (void)dst;
    (void)n;
}

/* Задача 9 */
uint64_t modpow(uint64_t x, uint64_t e, uint64_t m) {
    /* TODO */
    (void)x;
    (void)e;
    (void)m;
    return 0;
}

/* Задача 10 */
int64_t extgcd(int64_t a, int64_t b, int64_t *x, int64_t *y) {
    /* TODO */
    (void)a;
    (void)b;
    (void)x;
    (void)y;
    return 0;
}

/* Задача 10 */
uint64_t inv(uint64_t e, uint64_t m) {
    /* TODO */
    (void)e;
    (void)m;
    return 0;
}

/* Задача 11 */
RsaKey rsa_keys(uint64_t p, uint64_t q, uint64_t e) {
    RsaKey k = {0, 0, 0};
    /* TODO */
    (void)p;
    (void)q;
    (void)e;
    return k;
}

/* Задача 11 */
uint64_t rsa_encrypt(RsaKey k, uint64_t m) {
    /* TODO */
    (void)k;
    (void)m;
    return 0;
}

/* Задача 11 */
uint64_t rsa_decrypt(RsaKey k, uint64_t c) {
    /* TODO */
    (void)k;
    (void)c;
    return 0;
}

/* Задача 12 */
uint64_t envelope_seal(RsaKey k, unsigned char s, const unsigned char *msg, unsigned char *out, size_t n) {
    /* TODO */
    (void)k;
    (void)s;
    (void)msg;
    (void)out;
    (void)n;
    return 0;
}

/* Задача 12 */
void envelope_open(RsaKey k, uint64_t c, const unsigned char *in, unsigned char *out, size_t n) {
    /* TODO */
    (void)k;
    (void)c;
    (void)in;
    (void)out;
    (void)n;
}
