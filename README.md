# Практика по C: презентации (presenterm)

```
intro/                     # вводная колода, демо presenterm (presenterm -x -X)
pointers/                  # указатели (presenterm -x)
pointers-alt/              # указатели, альтернативный набор
arrays/                    # массивы
c-basics/                  # базовые примеры (presenterm -x)
compilation/               # компиляция; examples/ — исходные примеры с лекции
bitops-floats/             # битовые операции и float
spare/                     # запасные задачи
adt/                       # АТД «список»: list.h, две реализации, main.c;
                           # tests/run.sh — тест на каждую задачу
allocators/                # аллокаторы, ASan, make, CMake; practice/ — раздатка
                           # студентам, solution/ — решения
hash-crypto/               # одна практика к лекции «Хеширование и шифрование»:
                           # задачи 1-10 — хеш-таблица на цепочках (раздатка
                           # hashfun.h + hm.c, эталон solution/, тесты
                           # tests/run.sh [solution] под ASan/UBSan, task09.c —
                           # эксперимент djb2 vs FNV-1a);
                           # задачи 11-20 — шифрование (exec-free taskNN.c):
                           # учебный XOR и его вскрытие, modpow, обратный
                           # элемент, игрушечный RSA, ключи RSA на libgmp
                           # (-lgmp), AES-256-CBC и SHA-256 через OpenSSL EVP
                           # (-lcrypto), гибридный конверт
themes/                    # тема latte-projector.yaml, шаблон slides.typ
tools/                     # прогон, экспорт, сборка typst, проверка контраста
AGENTS.md                  # правила создания колод
```

Каждая колода — `<тема>/presentation.md`, код задач лежит рядом в `taskNN.c`.

## Шрифты

Код в экспортированном PDF набран JetBrains Mono: задано в `export.pdf.fonts`
глобального конфига presenterm. `--config-file` заменяет этот конфиг целиком,
поэтому блок `fonts` нужно продублировать.
Лигатуры выключены: шрифт берётся из копии без `calt`, которую делает
`tools/nolig-fonts.py` (в `~/.local/share/presenterm/fonts`).

## Тема

`themes/latte-projector.yaml` — `catppuccin-latte` с цветами, усиленными для
бледного проектора, и подсветкой `Coldark-Cold`. Подключается в колоде через
`theme.path: ../themes/latte-projector.yaml`.

## Typst

У `compilation/`, `bitops-floats/` и `spare/` есть `presentation.typ`. Он
генерируется из `presentation.md`, руками не правится:

```sh
tools/build-typst.sh compilation/presentation.md bitops-floats/presentation.md spare/presentation.md
```
