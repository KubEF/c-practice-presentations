// Задача 5: hm_get -- считаем слова в тексте
#include "hm.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    const char *text[] = {
        "в", "лесу", "родилась", "ёлочка",
        "в", "лесу", "она", "росла",
        "зимой", "и", "летом", "стройная",
        "зелёная", "была",
    };
    size_t n = sizeof text / sizeof text[0];
    HashMap *t = hm_new(4);
    assert(t != NULL);
    assert(hm_get(t, "лесу") == 0); // пустая таблица
    for (size_t i = 0; i < n; i++) {
        int c = hm_get(t, text[i]);
        assert(hm_put(t, text[i], c + 1) == 0);
    }
    assert(t->count == 12); // разных слов
    assert(hm_get(t, "в") == 2);
    assert(hm_get(t, "лесу") == 2);
    assert(hm_get(t, "ёлочка") == 1);
    assert(hm_get(t, "была") == 1);
    assert(hm_get(t, "ель") == 0);   // такого слова нет
    assert(hm_get(t, "лес") == 0);   // похожее -- не то же самое
    assert(hm_get(t, "лесу ") == 0);
    hm_free(t);
    puts("test05: ok");
    return 0;
}
