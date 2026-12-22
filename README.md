# ЛР5. Построение отчётов

Вариант 10, C++ и паттерн «Строитель». Из корня репозитория выполните

```bash
g++ -std=c++20 -O2 main.cpp -o builder
./builder examples/programming.txt examples/programming.html
./builder examples/informatics.txt examples/informatics.html
./builder examples/methods.txt examples/methods.html
```

Откройте готовые страницы [Программирование](examples/programming.html), [Информатика](examples/informatics.html) и [Технологии и методы программирования](examples/methods.html). Рисунок должен лежать по пути из шестой строки относительно HTML.

Первые семь строк TXT задают дисциплину, заголовок, цель, задание, листинг в одну строку, файл рисунка и вывод. Затем указываются строки вида `Метка|42`. Нужна хотя бы одна строка с неотрицательным целым. Кодировка UTF-8.
