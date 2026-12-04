#include "crypto.h"

/* Задача 8: XOR дважды с тем же ключом возвращает исходный байт */
void xor_bytes(unsigned char key, const unsigned char *src, unsigned char *dst, size_t n) {
    for (size_t i = 0; i < n; i++) {
        dst[i] = src[i] ^ key;
    }
}

/* Задача 9: идём по битам e от младшего; x пробегает x, x^2, x^4, x^8, ... */
uint64_t modpow(uint64_t x, uint64_t e, uint64_t m) {
    uint64_t r = 1 % m;
    x = x % m;
    while (e > 0) {
        if (e % 2 == 1) {
            r = r * x % m;  // бит равен 1 -- домножаем ответ
        }
        x = x * x % m;
        e = e / 2;          // следующий бит
    }
    return r;
}

/* Задача 10: НОД(a, b) = НОД(b, a % b), а a % b = a - (a / b) * b */
int64_t extgcd(int64_t a, int64_t b, int64_t *x, int64_t *y) {
    if (b == 0) {
        *x = 1;             // a * 1 + 0 * 0 == a
        *y = 0;
        return a;
    }
    int64_t x1 = 0;
    int64_t y1 = 0;
    int64_t g = extgcd(b, a % b, &x1, &y1);
    *x = y1;
    *y = x1 - (a / b) * y1;
    return g;
}

/* Задача 10: e*x + m*y == 1 значит e*x mod m == 1 */
uint64_t inv(uint64_t e, uint64_t m) {
    int64_t x = 0;
    int64_t y = 0;
    if (extgcd((int64_t)e, (int64_t)m, &x, &y) != 1) {
        return 0;
    }
    x = x % (int64_t)m;
    if (x < 0) {
        x = x + (int64_t)m;  // x бывает отрицательным
    }
    return (uint64_t)x;
}

/* Задача 11: n = pq, phi = (p-1)(q-1), d = e^-1 mod phi */
RsaKey rsa_keys(uint64_t p, uint64_t q, uint64_t e) {
    RsaKey k;
    k.n = p * q;
    k.e = e;
    k.d = inv(e, (p - 1) * (q - 1));
    return k;
}

/* Задача 11: шифруем открытым ключом */
uint64_t rsa_encrypt(RsaKey k, uint64_t m) {
    return modpow(m, k.e, k.n);
}

/* Задача 11: расшифровываем закрытым */
uint64_t rsa_decrypt(RsaKey k, uint64_t c) {
    return modpow(c, k.d, k.n);
}

/* Задача 12: данные -- симметрично, сеансовый ключ -- асимметрично */
uint64_t envelope_seal(RsaKey k, unsigned char s, const unsigned char *msg, unsigned char *out, size_t n) {
    xor_bytes(s, msg, out, n);
    return rsa_encrypt(k, s);
}

/* Задача 12: сначала ключ из конверта, потом сообщение */
void envelope_open(RsaKey k, uint64_t c, const unsigned char *in, unsigned char *out, size_t n) {
    unsigned char s = (unsigned char)rsa_decrypt(k, c);
    xor_bytes(s, in, out, n);
}
