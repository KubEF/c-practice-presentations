// Задача 4: hm_new и hm_free
#include "hm.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    HashMap *t = hm_new(64);
    assert(t != NULL);
    assert(t->nbuckets == 64);
    assert(t->count == 0);
    for (size_t i = 0; i < t->nbuckets; i++) {
        assert(t->buckets[i] == NULL); // calloc обнулил корзины
    }
    hm_free(t);                        // ASan поймает утечку/двойной free
    hm_free(NULL);                     // легальный no-op
    hm_free(hm_new(4));                // сразу освободили
    puts("test04: ok");
    return 0;
}
