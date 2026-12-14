# SM2 demos — карта

Короткие программы про публичный API `ext::SM2`
(`Create`, `state` / `event` / `transition`, `Data` / `Context`,
вложенность, `parallel` / `region`). Цель — глаз на API, не тур по
всей библиотеке.

| # | Файл | Что смотреть |
|---|------|--------------|
| 01 | `01-flat-door.cpp` | Плоская машина: Create, start / process / reset, Cout |
| 02 | `02-data.cpp` | `Data<>`, `Object::data<T>() const`, данные в действиях |
| 03 | `03-nested.cpp` | Составное состояние-ребёнок, `StateRef` |
| 04 | `04-parallel.cpp` | Таблица регионов, `region<i>()`, completion |
| 05 | `05-context.cpp` | `Context<>`, передача в start/process/reset; деструктор |

Сборка и запуск — в [README.md](README.md).

## Чего здесь ещё нет

- **Post / очереди (stage I)** — `Post<>`, `QueueCapacity`, drain;
  demos намеренно без Post. Когда I.1 стабилен — отдельный
  `experimental` / optional файл.
- **Any** — полиморфный фасад / стирание типа.
- **Полный тур до stage K** — логгеры кроме Cout, исключения,
  compile-fail контракты, бенчмарки.
- **Старая State Machine** (`Lists/SMFront.h` и т.п.) — не SM2.
- **Фабрики состояний / init(f) глубже**, anonymous edges как стиль,
  логирование `CoutFull`, несколько одинаковых регионов по типу.

Эти файлы — заготовки: автор наращивает numbered demos рядом.
