# Архитектурные решения

## 1. Контекст

Делаю пункты 1 и 2. Пункты 3, 4 и 5 не делаю.

| Модуль (файлы) | Ответственность | Зависит от |
| --- | --- | --- |
| include/func/function.hpp | объект функции: значение в точке, производная в точке, ToString | — |
| include/func/creator.hpp | интерфейс создателя и упаковка параметра | function.hpp |
| include/func/creators/ident.hpp | тождественная функция | creator.hpp |
| include/func/creators/constant.hpp | константа | creator.hpp |
| include/func/creators/power.hpp | степень | creator.hpp |
| include/func/creators/exponential.hpp | экспонента | creator.hpp |
| include/func/creators/polynomial.hpp | полином | creator.hpp |
| include/func/factory.hpp, src/factory.cpp | создание по имени и список встроенных видов | function.hpp, creator.hpp; cpp включает заголовки создателей |
| include/func/operators.hpp | операторы +, -, *, / | function.hpp |

Создатели друг друга не включают. Операторы не включают фабрику. function.hpp не включает ни один другой заголовок библиотеки, цикла нет.
