# MyString AFL++ Fuzzing

Фаззинг собственной реализации строки на C++17. Тестовая программа преобразует входные байты в операции над двумя строками и проверяет их размер, ёмкость и завершающий нулевой байт. В начальном корпусе 275 входов для обычных и граничных случаев.

| Путь | Содержимое |
| --- | --- |
| `src/` | Исходники MyString. |
| `fuzz/harness.cpp` | Тестовая обвязка для AFL++. |
| `corpus/` | Начальный корпус входов. |
| `scripts/coverage.sh` | Повторный запуск корпуса и подсчёт покрытия строк. |

## Запуск в Docker

Команды ниже рассчитаны на PowerShell. В первой команде результаты короткого прогона записываются во временную папку контейнера.

```powershell
$root = (Get-Location).Path
$image = 'aflplusplus/aflplusplus@sha256:9b168a35bf0d5a270ed96b5017d7012805a8cedb37e40d9fea8f4e8c57200d24'
docker pull $image
docker run --rm --network none --mount "type=bind,source=$root,target=/repo,readonly" $image bash -lc 'cd /tmp && afl-clang-fast++ -std=c++17 -g -fsanitize=address,undefined -I/repo/src /repo/fuzz/harness.cpp /repo/src/MyString.cpp -o harness && AFL_SKIP_CPUFREQ=1 AFL_NO_UI=1 afl-fuzz -i /repo/corpus -o /tmp/findings -V 12 -m none -- ./harness @@'
docker run --rm --network none --mount "type=bind,source=$root,target=/repo,readonly" $image bash /repo/scripts/coverage.sh
```

AFL++ повторно запускает программу на изменённых входах. ASan и UBSan проверяют ошибки памяти и неопределённое поведение во время выполнения. Скрипт покрытия отдельно собирает класс с GCC и считает покрытые строки с помощью gcov. Его проценты относятся к строкам исходника в начальном корпусе.

## Контрольный запуск

AFL++ за 12 секунд выполнил 4 244 запуска. Падений и зависаний в этом прогоне не зарегистрировано. Начальный корпус покрыл 412 из 412 учитываемых строк `MyString.cpp` и 6 из 6 строк `MyString.h` по gcov.
