/* strdup -- POSIX: в строгом режиме -std=c17 нужен feature macro */
#define _POSIX_C_SOURCE 200809L

#include <stdlib.h>
#include <string.h>
#include "hashfun.h"
#include "hm.h"

/* Раздатка: заполните заглушки по задачам 4-8 колоды.
   Проверка: tests/run.sh (под ASan/UBSan). */

/* порог загрузки: hm_put растёт при count > 3/4 * nbuckets */
#define LOAD_NUM 3
#define LOAD_DEN 4

/* Задача 4: calloc для таблицы и массива корзин;
   провал любого выделения -- NULL и без утечек */
HashMap *hm_new(size_t nbuckets) {
    /* TODO(4) */
    (void)nbuckets;
    return NULL;
}

/* Задача 4: сначала next, потом free(e); hm_free(NULL) допустим.
   Значения (value) не освобождаются: владение у клиента. */
void hm_free(HashMap *t) {
    /* TODO(4) */
    (void)t;
}

/* Задача 5: обновление существующего ключа, вставка в голову списка,
   ключ копируется strdup-ом (владение -- у таблицы) */
int hm_put(HashMap *t, const char *key, void *value) {
    /* TODO(5) */
    (void)t;
    (void)key;
    (void)value;
    return -1;
}

/* Задача 6: поиск только по своей корзине, ключи сравнивает strcmp */
void *hm_get(const HashMap *t, const char *key) {
    /* TODO(6) */
    (void)t;
    (void)key;
    return NULL;
}

/* Задача 7: удаление через Entry **: один код для головы и середины */
int hm_del(HashMap *t, const char *key) {
    /* TODO(7) */
    (void)t;
    (void)key;
    return -1;
}

/* Задача 8: расширение вдвое, перелинковка всех цепочек, newn -- степень двойки;
   провал calloc -- не катастрофа (возвращаем -1, таблица работает) */
static int hm_rehash(HashMap *t) {
    /* TODO(8) */
    (void)t;
    return -1;
}
