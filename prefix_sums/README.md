# Префиксные суммы. HW8

```
├── bracket_balance.hpp                 # проверка корректности скобочных выражений
├── CMakeLists.txt                      # сборка проекта
├── main.cpp                            # main
├── max_len.hpp                         # поиск подмассивов с наибольшей длиной
├── max_sum.hpp                         # поиск подмассивов с фиксированной суммой
├── pivot_index.hpp                     # индекс поворота массива
├── README.md
└── unit_tests.cpp                      # тесты
```

## Сборка проекта

для сборки проекта необходимо перейти в папку ```VkAlgorithms/prefix_sums```

Команды для сборки и запуска:

```bash
cmake -S . -B Build
```

```bash
cmake --build Build
```

**Запуск google тестов:**
```bash
Build/unit_tests
```
