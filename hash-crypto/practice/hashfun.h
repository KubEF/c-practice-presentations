#ifndef HASHFUN_H
#define HASHFUN_H

#include <stdint.h>
#include <stddef.h>

/* Задачи 1-2: допишите тела функций.
   Строки (void)x; -- заглушки, чтобы компилятор не ругался;
   удалите их, когда напишете функцию. */

/* Задача 1: сумма байтов */
static inline uint32_t hash_sum(const char *s) {
    uint32_t h = 0;
    /* TODO */
    (void)s;
    return h;
}

/* Задача 1: K&R -- h = h * 31 + байт */
static inline uint32_t hash_kr(const char *s) {
    uint32_t h = 0;
    /* TODO */
    (void)s;
    return h;
}

/* Задача 1: FNV-1a -- h = (h ^ байт) * 16777619 */
static inline uint32_t hash_fnv1a(const char *s) {
    uint32_t h = 2166136261u;
    /* TODO */
    (void)s;
    return h;
}

/* Задача 2: номер корзины для хеша h в таблице из m корзин */
static inline size_t bucket_of(uint32_t h, size_t m) {
    /* TODO */
    (void)h;
    (void)m;
    return 0;
}

#endif
