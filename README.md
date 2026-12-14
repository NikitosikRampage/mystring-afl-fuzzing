# MyString AFL++ Fuzzing

[![Проверка MyString](https://github.com/NikitosikRampage/mystring-afl-fuzzing/actions/workflows/coverage.yml/badge.svg?branch=main&event=push)](https://github.com/NikitosikRampage/mystring-afl-fuzzing/actions/workflows/coverage.yml)

AFL++ автоматически подбирает входные данные для проверки класса строк `MyString` на C++17. Среди проверок есть пустые строки, отрицательные позиции, добавление строки к самой себе и ситуации, когда не удаётся выделить память.

## Как работает проверка

[Программа проверки](fuzz/harness.cpp) читает входной файл. По его байтам она выбирает, что сделать со строкой, например вставить текст или удалить несколько символов. После каждой операции программа проверяет, совпадает ли длина, которую сообщает `MyString`, с фактической длиной текста и хватает ли выделенной памяти.

AFL++ меняет байты входных файлов и сохраняет варианты, которые приводят к выполнению новых участков программы. ASan и UBSan помогают обнаруживать ошибки памяти и некоторые случаи неопределённого поведения. Проверка начинается с [275 готовых входных файлов](corpus/).

[Скрипт проверки покрытия](scripts/coverage.sh) собирает программу с GCC и запускает её на тех же 275 файлах. По результатам gcov показывает, какие строки исходного кода выполнились хотя бы один раз. AFL++ считает покрытие по другим данным.

## Запуск в Docker

Нужны Docker с Linux-контейнерами и PowerShell. Команды выполняются из корня репозитория.

```powershell
git clone https://github.com/NikitosikRampage/mystring-afl-fuzzing.git
cd mystring-afl-fuzzing
$root = (Get-Location).Path
$image = 'aflplusplus/aflplusplus@sha256:9b168a35bf0d5a270ed96b5017d7012805a8cedb37e40d9fea8f4e8c57200d24'
docker pull $image
```

Короткий прогон AFL++ длится 12 секунд. `@@` заменяется путём к очередному входному файлу. Статистика печатается в терминале, а временные файлы удаляются вместе с контейнером.

```powershell
docker run --rm --network none --mount "type=bind,source=$root,target=/repo,readonly" $image bash -ec '
  cd /tmp
  afl-clang-fast++ -std=c++17 -g -fsanitize=address,undefined -I/repo/src /repo/fuzz/harness.cpp /repo/src/MyString.cpp -o harness
  AFL_SKIP_CPUFREQ=1 AFL_NO_UI=1 afl-fuzz -i /repo/corpus -o /tmp/findings -V 12 -m none -- ./harness @@
  grep -E "execs_done|saved_crashes|saved_hangs" /tmp/findings/default/fuzzer_stats
'
```

Для подсчёта выполненных строк кода запустите отдельную команду.

```powershell
docker run --rm --network none --mount "type=bind,source=$root,target=/repo,readonly" $image bash /repo/scripts/coverage.sh
```

## Результаты контрольного запуска

| Проверка | Результат |
| --- | --- |
| AFL++, 12 секунд | 4 244 запуска, падений и зависаний в этом прогоне не зарегистрировано. |
| gcov, 275 входных файлов | Выполнено 412 из 412 учитываемых строк `MyString.cpp` и 6 из 6 строк `MyString.h`. |

Число запусков AFL++ зависит от скорости машины. Результат gcov относится к этой сборке и этому набору файлов.

При изменениях в main или pull request GitHub Actions повторяет замер в Docker и сохраняет вывод gcov в артефакт mystring-coverage.

[Подробный разбор входных данных и результаты длинного прогона](docs/testing.md)

## Файлы

- [Реализация класса](src/MyString.cpp) и [его интерфейс](src/MyString.h)
- [Программа проверки](fuzz/harness.cpp)
- [Входные файлы](corpus/)
- [Скрипт измерения покрытия](scripts/coverage.sh)
