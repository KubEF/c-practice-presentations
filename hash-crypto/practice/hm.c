/* strdup -- POSIX: в строгом режиме -std=c17 нужен этот макрос */
#define _POSIX_C_SOURCE 200809L

#include <stdlib.h>
#include <string.h>
#include "hashfun.h"
#include "hm.h"

/* Задачи 3-6: допишите тела функций из hm.h.
   Строки (void)x; -- заглушки, чтобы компилятор не ругался;
   удалите их, когда напишете функцию.
   Проверка: tests/run.sh */

/* Задача 3 */
HashMap *hm_new(size_t nbuckets) {
    /* TODO */
    (void)nbuckets;
    return NULL;
}

/* Задача 3 */
void hm_free(HashMap *t) {
    /* TODO */
    (void)t;
}

/* Задача 4 */
int hm_put(HashMap *t, const char *key, int value) {
    /* TODO */
    (void)t;
    (void)key;
    (void)value;
    return -1;
}

/* Задача 5 */
int hm_get(const HashMap *t, const char *key) {
    /* TODO */
    (void)t;
    (void)key;
    return 0;
}

/* Задача 6 */
int hm_del(HashMap *t, const char *key) {
    /* TODO */
    (void)t;
    (void)key;
    return -1;
}
