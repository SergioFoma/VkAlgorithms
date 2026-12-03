# Графы. HW7

```
├── README.md
├── CMakeLists.txt          # сборка проекта
├── check_bipartite.hpp     # проверка на двудольность
├── check_on_tree.hpp       # является ли граф деревом
├── daystra_algorithm.hpp   # алгоритм Дейкстры
├── find_cycle.hpp          # поиск цикла
├── graph_def.hpp           # вариации графов
├── main.cpp                # main
└── unit_tests.cpp          # unit тесты
```

## Сборка проекта

для сборки проекта необходимо перейти в папку ```VkAlgorithms/graphs```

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
