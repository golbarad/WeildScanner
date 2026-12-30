# WeildScanner в VS Code и на Jetson

Контейнер разработки использует Ubuntu 24.04, GCC, CMake, Ninja, OpenCV 4.6, Qt 5 и Qt 6.
Для Jetson с Ubuntu 18.04 и L4T R32 предпочтительна сборка ARM64 на ПК и установка одного
исполняемого файла по SSH. В конце описан отдельный вариант со сборкой Docker-образа на плате.

## Разработка на Windows

1. Запустите Docker Desktop в режиме Linux-контейнеров. Откройте корень проекта в VS Code
   с расширением **Dev Containers**.
2. Нажмите **Ctrl+Shift+P → Dev Containers: Reopen in Container**. При подключении
   VS Code установит в контейнер расширения Qt Core, Qt C++, CMake Tools и C/C++.
3. В **CMake: Select Configure Preset** выберите `linux-qt6` или `linux-qt5`.
   Каждая версия использует отдельный каталог в `build/`. Выбор пресета управляет CMake Tools.
4. В **Tasks: Run Task** выберите **Linux: Qt 6 build + test** или **Linux: Qt 5 build + test**.
   У этих задач версия Qt фиксирована. **Ctrl+Shift+B** запускает задачу Qt 6.
5. Для отладки выберите соответствующий профиль **Linux • Qt … • Synthetic (VNC)** и нажмите **F5**.
   Подключите VNC-клиент к локальному порту из вкладки **Ports** (обычно `127.0.0.1:5900`).
   Qt показывает окно программы без отдельного X-сервера на Windows. Встроенный VNC
   работает без пароля. Используйте только локальную переадресацию VS Code, не публикуйте порт в сети.

В терминале контейнера можно выполнить те же проверки без монитора.

```bash
cmake --preset linux-qt6
cmake --build --preset linux-qt6
ctest --preset linux-qt6
```

Для Qt 5 замените `linux-qt6` на `linux-qt5` во всех трёх командах.
Тесты проверяют синхронизацию и отрисовку двух кадров, запуск с синтетическим профилем и обмен UDP
с имитатором LS2D. Синтетический профиль в текущем коде моделирует V-разделку.

## L4T R32.7.5 и Ubuntu 18.04 — сборка на ПК

Целевая конфигурация — AArch64, glibc 2.27, Qt 5 и OpenCV 4.14.0.
В [описании NVIDIA](https://developer.nvidia.com/embedded/linux-tegra-r3275) этот выпуск
соответствует JetPack 4.6.5. Точную модель платы показывает `cat /proc/device-tree/model`.

В PowerShell на ПК с Docker Desktop выполните команду из корня проекта. В терминале
Dev Container доступ к Docker хоста по умолчанию отсутствует.

```powershell
docker buildx build --platform linux/arm64 -f .devcontainer/Dockerfile.jetson --target binary --output type=local,dest=build/jetson-arm64 .
```

В локальном окне VS Code той же команде соответствует задача **Jetson: build ARM64 binary on host (Docker Desktop)**.
Первая сборка загружает пакеты Ubuntu и собирает необходимые модули OpenCV. Изменения
исходников WeildScanner используют уже собранные зависимости из кеша Docker.

Компилятор `aarch64-linux-gnu-g++` и средства генерации кода Qt запускаются на x86-64.
Заголовки и библиотеки Qt для целевой системы берутся из Ubuntu 18.04 ARM64.
После сборки Docker проверяет запуск под эмуляцией ARM64 с синтетическим источником
и экспортирует `build/jetson-arm64/WeildScanner`.

### Сборка и запуск с камерами по SSH

Войдите в графический сеанс на Jetson под пользователем `jetson`. Окно программы
появится на рабочем столе платы. Из локального окна VS Code на ПК запустите
**Tasks: Run Task → Jetson: build, deploy and run with cameras**. Задача последовательно
собирает ARM64-бинарник через Docker Desktop и выполняет `deploy`. В Windows для SSH
используется Git Bash из стандартного каталога Git for Windows.

Если бинарник уже установлен, выполните в терминале Dev Container или Git Bash на ПК

```bash
bash scripts/jetson-native.sh start jetson@jetson-desktop
```

Эта же команда доступна как **Jetson: start with cameras over SSH**. Она запускает
программу с камерами 0 и 1 без повторной сборки или передачи файлов. После выхода
из SSH окно остаётся открытым. Если программа уже работает, скрипт выводит её PID.
Чтобы запустить новую версию, закройте старое окно и выполните `start`.

Скрипт ищет локальный дисплей X11 и файл авторизации пользователя на Jetson.
Если появилось сообщение `No accessible X11 display`, проверьте, что вы вошли в
рабочий стол под тем же пользователем, что и в SSH. Затем повторите `start`.
Журнал запуска по умолчанию находится в `~/WorkProjects/LaserScan/Release/WeildScanner.log`
на плате. Сообщение о запущенном процессе не гарантирует получение кадров с камер.

### Установка бинарника без Docker на плате

В терминале Dev Container или Bash на ПК укажите доступное по SSH имя или IP-адрес.
При первом подключении сверьте отпечаток ключа SSH.

```bash
JETSON=jetson@jetson-desktop
bash scripts/jetson-native.sh check "$JETSON"
bash scripts/jetson-native.sh deploy "$JETSON"
```

Команда `deploy` устанавливает бинарник и запускает приложение с камерами. Она также
доступна через задачу **Jetson: deploy ARM64 binary over SSH** в Dev Container.
Для установки без запуска, например при отсутствии графического сеанса, используйте
`bash scripts/jetson-native.sh install "$JETSON"`. Если установка прошла, но окно открыть
не удалось, файл уже на плате и достаточно повторить `start`.
По умолчанию скрипт устанавливает программу в `~/WorkProjects/LaserScan/Release` на Jetson.
Для пользователя `jetson` с домашним каталогом `/home/jetson` полный путь к программе
будет `/home/jetson/WorkProjects/LaserScan/Release/WeildScanner`. Если в домашнем каталоге
есть только папка `WorkPrects`, скрипт использует её. Команда `check` печатает итоговый путь.
При установке он создаёт каталог, если у пользователя SSH есть права на запись.
Чтобы изменить место установки, укажите абсолютный или относительный путь третьим аргументом
для `check`, `deploy`, `install`, `start` и `rollback`. Файл помещается прямо в указанный каталог.
Передаётся только собранный файл. Скрипт сверяет SHA-256, печатает зависимости через
`ldd`, проверяет запуск без камер и монитора и только затем заменяет файл
`WeildScanner`. Работающее приложение продолжит использовать прежнюю версию
до перезапуска. Для отката после второй успешной установки другой версии выполните
`bash scripts/jetson-native.sh rollback "$JETSON"`.

На Jetson запустите из терминала графического сеанса

```bash
cd ~/WorkProjects/LaserScan/Release
./WeildScanner --synthetic
# Для работы с камерами 0 и 1
./WeildScanner
```

Приложение использует системные библиотеки платы. Для вывода окна нужен также плагин Qt xcb.
Если `qmake -v` ищет Qt 4, проверьте `QT_SELECT=qt5 qmake -v`. Для запуска готовой программы
сам `qmake` не нужен. Если `ldd` показывает `not found`, проверьте пакеты
`libqt5widgets5`, `libqt5network5` и доступность разделяемых библиотек OpenCV 4.14.0.
Проверка под эмуляцией использует отдельную сборку OpenCV для CPU. Возможности V4L2,
видеокодеков и CUDA при запуске на плате зависят от установленной там версии.

## Альтернативный вариант со сборкой Docker-образа на Jetson

Понадобятся SSH-доступ и работающий Docker Engine с правом запуска от имени пользователя SSH.
Для первой сборки на плате нужны доступ к Docker Hub и репозиториям Ubuntu, а также
несколько гигабайт свободного места. Qt, CMake и OpenCV на хосте устанавливать не требуется.

В терминале Dev Container задайте реальный логин и адрес платы вместо примера.

```bash
JETSON=operator@192.168.1.50
bash scripts/jetson.sh check "$JETSON"
```

Команда показывает версию ОС, строку L4T при наличии и архитектуру Docker.
Ожидается `linux/arm64`. При первом подключении сверьте отпечаток SSH-ключа хоста.
Можно использовать SSH-агент, доступный в VS Code, или интерактивную аутентификацию.
В образе нет приватных ключей.

Для Orin Nano NVIDIA указывает Ubuntu 20.04 в [JetPack 5.1.1](https://developer.nvidia.com/embedded/jetpack-sdk-511)
и Ubuntu 22.04 в [JetPack 6.0](https://developer.nvidia.com/embedded/jetpack-sdk-60).
Если на плате обнаружена Ubuntu 18.04, проверьте модель и версию L4T. Возможность запуска
образа Ubuntu 24.04 на такой системе зависит от ядра и версии Docker. Скрипт не меняет ОС платы.

### Обновление Docker-образа по SSH

В VS Code доступны задачи **Jetson: check SSH and Docker** и **Jetson: build and deploy over SSH**.
Их также можно запустить из терминала контейнера.

```bash
bash scripts/jetson.sh deploy "$JETSON" 6
```

Последний аргумент выбирает Qt (`5` или `6`, по умолчанию `6`). Сохраните изменения
в редакторе перед отправкой. Скрипт упаковывает файлы из списка в `scripts/jetson.sh`
и передаёт архив на вход `docker build`. При добавлении новых исходных каталогов
обновите этот список и `.dockerignore`.

Сборка Release идёт на Jetson в два потока. После CTest и проверки запуска в конечном
образе предыдущая версия получает тег `weildscanner:previous`, новая — `weildscanner:current`.
Ошибка сборки или запуска оставляет текущий тег без изменений. Уже открытое окно
продолжает работать. Чтобы применить обновление, закройте его и создайте новый контейнер.

### Запуск Docker-образа на экране Jetson

Выполните в терминале графического сеанса Jetson с X11 или XWayland. У пользователя
должен быть доступ к файлу авторизации X11. В этом примере данные и настройки хранятся
в каталоге `~/WeildScanner-data` на плате.

```bash
mkdir -p "$HOME/WeildScanner-data"
docker run --rm --name weildscanner --network host \
  --user "$(id -u):$(id -g)" --hostname "$(hostname)" \
  -e DISPLAY -e XAUTHORITY=/tmp/xauth -e QT_X11_NO_MITSHM=1 \
  -v /tmp/.X11-unix:/tmp/.X11-unix:ro \
  --mount "type=bind,src=${XAUTHORITY:-$HOME/.Xauthority},dst=/tmp/xauth,readonly" \
  -e HOME=/data -w /data -v "$HOME/WeildScanner-data:/data" \
  weildscanner:current --synthetic
```

Для запуска с парой камер замените последнюю строку команды (`weildscanner:current --synthetic`)
следующими строками. Проверьте, что оба узла V4L2 соответствуют разным камерам.

```bash
  --device=/dev/video0 --device=/dev/video1 \
  --group-add "$(stat -c %g /dev/video0)" \
  weildscanner:current
```

Если устройства принадлежат разным группам, добавьте также `--group-add "$(stat -c %g /dev/video1)"`.
Приложение запустит обе камеры автоматически. После остановки нажмите **Источник → Запустить обе камеры**.
Для работы с сетевым сканером выберите **Источник → LS2D**. Его адрес по умолчанию
`192.168.0.146:11681` по UDP (см. `apcamera/icamera.h`).
Этот образ использует процессор и штатный OpenCV Ubuntu. CUDA и CSI через Argus не настроены.

### Откат Docker-образа

Из Dev Container после как минимум двух разных успешных поставок выполните

```bash
bash scripts/jetson.sh rollback "$JETSON"
```

Затем заново запустите контейнер на Jetson. Настройки и данные на диске сохраняются.
