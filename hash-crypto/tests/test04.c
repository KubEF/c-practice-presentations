// Задача 4: hm_put -- частотный словарь
// hm_get ещё не написан, поэтому значения ищем прямо в цепочках
#include "hm.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

// значение ключа, найденное обходом всех корзин; нет ключа -- -1
static int find(const HashMap *t, const char *key) {
    for (size_t i = 0; i < t->nbuckets; i++) {
        for (Entry *e = t->buckets[i]; e != NULL; e = e->next) {
            if (strcmp(e->key, key) == 0) {
                return e->value;
            }
        }
    }
    return -1;
}

int main(void) {
    HashMap *t = hm_new(8);
    assert(t != NULL);
    assert(hm_put(t, "кот", 1) == 0);
    assert(hm_put(t, "пёс", 1) == 0);
    assert(t->count == 2);
    // тот же ключ -- значение меняется, новых записей нет
    assert(hm_put(t, "кот", 2) == 0);
    assert(t->count == 2);
    assert(find(t, "кот") == 2);
    assert(find(t, "пёс") == 1);
    // таблица хранит свою копию ключа
    char word[16] = "сыр";
    assert(hm_put(t, word, 7) == 0);
    strcpy(word, "мыш");
    assert(find(t, "сыр") == 7);
    assert(find(t, "мыш") == -1);
    // много слов в маленькой таблице: цепочки длинные, но всё на месте
    for (int i = 0; i < 100; i++) {
        char key[16];
        snprintf(key, sizeof key, "слово%d", i);
        assert(hm_put(t, key, i) == 0);
    }
    assert(t->count == 103);
    assert(find(t, "слово42") == 42);
    hm_free(t);
    puts("test04: ok");
    return 0;
}
