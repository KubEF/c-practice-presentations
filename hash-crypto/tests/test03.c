// Задача 3: hm_new и hm_free (утечки ловит ASan)
#include "hm.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    HashMap *t = hm_new(8);
    assert(t != NULL);
    assert(t->nbuckets == 8);
    assert(t->count == 0);
    for (size_t i = 0; i < t->nbuckets; i++) {
        assert(t->buckets[i] == NULL); // все корзины пустые
    }
    hm_free(t);
    hm_free(NULL); // допустимо, ничего не делает
    puts("test03: ok");
    return 0;
}
