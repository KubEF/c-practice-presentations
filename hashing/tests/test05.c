// Задача 5: hm_put -- вставка и обновление
#include "hm.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    HashMap *t = hm_new(16);
    assert(t != NULL);
    assert(t->count == 0);
    for (int i = 0; i < 100; i++) {
        char key[16];
        snprintf(key, sizeof key, "k%d", i);
        assert(hm_put(t, key, (void *)(size_t)(i + 1000)) == 0);
    }
    assert(t->count == 100);
    // обновление существующего ключа не растит таблицу
    assert(hm_put(t, "k7", (void *)(size_t)5007) == 0);
    assert(t->count == 100);
    // таблица владеет копией ключа: меняем оригинал
    char orig[16] = "hello";
    assert(hm_put(t, orig, (void *)42) == 0);
    orig[0] = 'X';
    assert(hm_get(t, "hello") == (void *)42);
    assert(hm_get(t, "Xello") == NULL);
    assert(hm_put(t, "", (void *)1) == 0); // пустой ключ допустим
    hm_free(t);
    puts("test05: ok");
    return 0;
}
