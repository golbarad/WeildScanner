# WeildScanner в VS Code и на Jetson Orin Nano

Контейнер разработки использует Ubuntu 24.04, GCC, CMake, Ninja, OpenCV 4.6, Qt 5 и Qt 6.
На Jetson сборка выполняется заново под ARM64. По SSH передаются исходники, включая
несохранённые в Git изменения файлов на диске. Каталоги сборки, ключи и калибровки
остаются на своих машинах.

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
Тесты проверяют отрисовку двух кадров, запуск с синтетическим профилем и обмен UDP
с имитатором LS2D. Синтетический профиль в текущем коде моделирует V-разделку.

## Проверка Jetson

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

## Обновление по SSH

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

## Запуск на экране Jetson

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

Для обычного запуска уберите `--synthetic`. В меню **Источник** выберите LS2D.
Сейчас приложение обращается к `192.168.0.146:11681` по UDP (см. `apcamera/icamera.h`).
Для USB-камеры перед именем образа добавьте, например,
`--device=/dev/video0 --group-add "$(stat -c %g /dev/video0)"`.
Этот образ использует процессор и штатный OpenCV Ubuntu. CUDA и CSI через Argus не настроены.

## Откат

Из Dev Container после как минимум двух разных успешных поставок выполните

```bash
bash scripts/jetson.sh rollback "$JETSON"
```

Затем заново запустите контейнер на Jetson. Настройки и данные на диске сохраняются.
