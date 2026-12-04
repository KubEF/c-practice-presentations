#ifndef HM_H
#define HM_H

#include <stddef.h>

/* узел цепочки: ключ (своя копия) и число */
typedef struct Entry {
    char *key;
    int value;
    struct Entry *next;
} Entry;

/* хеш-таблица: массив из nbuckets цепочек */
typedef struct {
    Entry **buckets;
    size_t nbuckets;
    size_t count;
} HashMap;

/* новая пустая таблица; не хватило памяти -- NULL */
HashMap *hm_new(size_t nbuckets);

/* освободить всё; hm_free(NULL) ничего не делает */
void hm_free(HashMap *t);

/* ключ есть -- заменить значение, нет -- добавить; 0 -- успех, -1 -- нет памяти */
int hm_put(HashMap *t, const char *key, int value);

/* значение по ключу; ключа нет -- 0 */
int hm_get(const HashMap *t, const char *key);

/* удалить ключ; 0 -- удалили, -1 -- ключа не было */
int hm_del(HashMap *t, const char *key);

#endif
