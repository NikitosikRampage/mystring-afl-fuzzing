# MyString AFL++ Fuzzing

Фаззинг собственной реализации строки на C++17. Проверял операции над строками на обычных и граничных входах: пустые строки, отрицательные позиции, добавление строки к самой себе и отказ выделения памяти.

## Как работает проверка

[Тестовая обвязка](fuzz/harness.cpp) читает входной файл как последовательность команд. Байты определяют операцию, индекс, число или короткую строку. Один файл может выполнить несколько операций над двумя объектами `MyString`. После каждой операции обвязка сравнивает логический размер с длиной C-строки и проверяет согласованность размера, ёмкости и признака пустой строки.

AFL++ меняет байты входных файлов и сохраняет варианты, которые приводят к выполнению новых участков программы. ASan и UBSan помогают обнаруживать ошибки памяти и некоторые случаи неопределённого поведения. Для старта используется [корпус из 275 входов](corpus/).

Покрытие измеряется отдельно. [Скрипт покрытия](scripts/coverage.sh) собирает класс с GCC, прогоняет начальный корпус и получает число выполненных строк через gcov. Это покрытие строк исходника, поэтому его нельзя напрямую сравнивать с процентом покрытия, который показывает AFL++.

## Запуск в Docker

Нужны Docker с Linux-контейнерами и PowerShell. Команды выполняются из корня репозитория.

```powershell
git clone https://github.com/NikitosikRampage/mystring-afl-fuzzing.git
cd mystring-afl-fuzzing
$root = (Get-Location).Path
$image = 'aflplusplus/aflplusplus@sha256:9b168a35bf0d5a270ed96b5017d7012805a8cedb37e40d9fea8f4e8c57200d24'
docker pull $image
```

Короткий прогон AFL++ длится 12 секунд. `@@` заменяется путём к очередному входу. Статистика печатается в терминале, а временные файлы удаляются вместе с контейнером.

```powershell
docker run --rm --network none --mount "type=bind,source=$root,target=/repo,readonly" $image bash -ec '
  cd /tmp
  afl-clang-fast++ -std=c++17 -g -fsanitize=address,undefined -I/repo/src /repo/fuzz/harness.cpp /repo/src/MyString.cpp -o harness
  AFL_SKIP_CPUFREQ=1 AFL_NO_UI=1 afl-fuzz -i /repo/corpus -o /tmp/findings -V 12 -m none -- ./harness @@
  grep -E "execs_done|saved_crashes|saved_hangs" /tmp/findings/default/fuzzer_stats
'
```

Измерение покрытия начального корпуса запускается отдельной командой.

```powershell
docker run --rm --network none --mount "type=bind,source=$root,target=/repo,readonly" $image bash /repo/scripts/coverage.sh
```

## Результаты контрольного запуска

| Проверка | Результат |
| --- | --- |
| AFL++, 12 секунд | 4 244 запуска, падений и зависаний в этом прогоне не зарегистрировано. |
| gcov, начальный корпус | Выполнено 412 из 412 учитываемых строк `MyString.cpp` и 6 из 6 строк `MyString.h`. |

Число запусков AFL++ зависит от скорости машины. Результат gcov выше относится к указанному корпусу и сборке.

## Файлы

- [Реализация класса](src/MyString.cpp) и [его интерфейс](src/MyString.h)
- [Тестовая обвязка AFL++](fuzz/harness.cpp)
- [Начальный корпус](corpus/)
- [Скрипт измерения покрытия](scripts/coverage.sh)
