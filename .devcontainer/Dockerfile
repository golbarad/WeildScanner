ARG QT_MAJOR=6
FROM ubuntu:24.04 AS dev

RUN apt-get -o Acquire::Retries=3 update \
    && DEBIAN_FRONTEND=noninteractive apt-get -o Acquire::Retries=3 install -y --no-install-recommends \
       build-essential ca-certificates cmake gdb git ninja-build pkg-config \
       libopencv-dev qtbase5-dev qttools5-dev-tools qt6-base-dev qt6-tools-dev-tools \
       fonts-dejavu-core openssh-client xauth \
    && rm -rf /var/lib/apt/lists/*

ENV LANG=C.UTF-8
USER ubuntu
WORKDIR /workspaces/WeildScanner

FROM dev AS build
COPY --chown=ubuntu:ubuntu . .
ARG QT_MAJOR
ARG JOBS=2
RUN cmake -S . -B /tmp/build -G Ninja -DCMAKE_BUILD_TYPE=Release \
        -DWEILD_QT_MAJOR="${QT_MAJOR}" -DBUILD_OVERLAY_TESTS=ON -DBUILD_LS2_TESTS=ON \
    && cmake --build /tmp/build --parallel "${JOBS}" \
    && ctest --test-dir /tmp/build --output-on-failure \
    && cmake --install /tmp/build --prefix /tmp/install

FROM ubuntu:24.04 AS runtime
ARG QT_MAJOR
RUN case "${QT_MAJOR}" in \
        5) qt="libqt5widgets5t64 libqt5network5t64" ;; \
        6) qt="libqt6widgets6t64 libqt6network6t64 qt6-qpa-plugins" ;; \
        *) exit 2 ;; \
    esac \
    && apt-get -o Acquire::Retries=3 update \
    && DEBIAN_FRONTEND=noninteractive apt-get -o Acquire::Retries=3 install -y --no-install-recommends \
        $qt libxcb-cursor0 libopencv-calib3d406t64 libopencv-videoio406t64 fonts-dejavu-core \
    && rm -rf /var/lib/apt/lists/*
COPY --from=build /tmp/install/bin/WeildScanner /usr/local/bin/
ENV LANG=C.UTF-8
USER ubuntu
WORKDIR /home/ubuntu
RUN timeout 20s WeildScanner -platform offscreen --smoke --synthetic --quit-after-ms=1000
ENTRYPOINT ["/usr/local/bin/WeildScanner"]
