# =================================
# Build and test environment for CI
# =================================

FROM ubuntu:26.04 as cpp-docker-common

ARG DEBIAN_FRONTEND=noninteractive
ARG CLANG_COMPILER_VERSION=19
ARG CMAKE_VERSION=4.4.3
ARG VCPKG_BASELINE=5363acb796e576328288fae60c25304e227e9839
ENV VCPKG_ROOT=/opt/vcpkg
ENV PATH="${PATH}:/cmake-${CMAKE_VERSION}-linux-x86_64/bin/:"

RUN apt-get update && apt-get -y dist-upgrade && apt-get -y install --fix-missing \
  binutils \
  build-essential \
  bzip2 \
  cppcheck \
  ccache \
  curl \
  doxygen \
  graphviz \
  git \
  libgl1-mesa-dev \
  libxcursor-dev \
  libxext-dev \
  libxi-dev \
  libxinerama-dev \
  libxrandr-dev \
  lsb-release \
  ninja-build \
  pipx \
  python3 \
  python3-pip \
  python3-setuptools \
  python3-venv \
  shellcheck \
  ssh \
  software-properties-common \
  sudo \
  tar \
  unzip \
  valgrind \
  wget \
  zip

RUN wget https://github.com/Kitware/CMake/releases/download/v${CMAKE_VERSION}/cmake-${CMAKE_VERSION}-linux-x86_64.sh  \
    && chmod +x cmake-${CMAKE_VERSION}-linux-x86_64.sh  \
    && ./cmake-${CMAKE_VERSION}-linux-x86_64.sh --include-subdir --skip-license \
    && rm cmake-${CMAKE_VERSION}-linux-x86_64.sh

  RUN git clone --filter=blob:none --no-checkout https://github.com/microsoft/vcpkg.git ${VCPKG_ROOT} \
    && git -C ${VCPKG_ROOT} fetch --depth 1 origin ${VCPKG_BASELINE} \
    && git -C ${VCPKG_ROOT} checkout --detach FETCH_HEAD \
    && ${VCPKG_ROOT}/bootstrap-vcpkg.sh -disableMetrics

RUN bash -c "$(wget -O - https://apt.llvm.org/llvm.sh)"

RUN apt-get -y install --fix-missing clang-format clang-tidy clang-${CLANG_COMPILER_VERSION} llvm-${CLANG_COMPILER_VERSION} llvm-${CLANG_COMPILER_VERSION}-dev libclang-${CLANG_COMPILER_VERSION}-dev \
    && apt-get autoremove -y && apt-get clean

RUN mkdir iwyu && cd iwyu \
    && git clone --branch clang_${CLANG_COMPILER_VERSION} https://github.com/include-what-you-use/include-what-you-use.git \
    && mkdir build && cd build \
    && cmake -G "Ninja" -DCMAKE_PREFIX_PATH=/usr/lib/llvm-${CLANG_COMPILER_VERSION} ../include-what-you-use \
    && sudo ninja install \
    && cd ../.. \
    && rm -rf iwyu

# =================================
# DEV environment for local machine
# =================================

FROM cpp-docker-common as cpp-docker-dev

ARG DEV_USER=dev
ENV PATH="${PATH}:/home/${DEV_USER}/.local/bin/"

RUN apt-get -y install --fix-missing vim \
    && apt-get autoremove -y && apt-get clean

# Dev user for inside the container
RUN groupadd -f -g 1000 ${DEV_USER} && \
  useradd --non-unique -m -u 1000 -g 1000 -d /home/${DEV_USER} -s /bin/bash ${DEV_USER} && \
  usermod -a -G adm,cdrom,sudo,dip,plugdev ${DEV_USER} && \
  echo "${DEV_USER}:${DEV_USER}" | chpasswd && \
  echo "${DEV_USER}   ALL=(ALL:ALL) ALL" >> /etc/sudoers

COPY ccache.conf /etc/.

USER ${DEV_USER}
WORKDIR /home/${DEV_USER}

RUN sed -i 's/\\h/docker/;s/01;32m/01;33m/' /home/${DEV_USER}/.bashrc \
  && mkdir /home/${DEV_USER}/git

RUN pipx install conan


FROM cpp-docker-common as cpp-docker-ci

ARG CI_USER=ci
ENV PATH="${PATH}:/home/${CI_USER}/.local/bin/"

# Dev user for inside the container
RUN groupadd -f -g 1000 ${CI_USER} && \
  useradd --non-unique -m -u 1000 -g 1000 -d /home/${CI_USER} -s /bin/bash ${CI_USER} && \
  usermod -a -G adm,cdrom,sudo,dip,plugdev ${CI_USER} && \
  echo "${CI_USER}:${CI_USER}" | chpasswd && \
  echo "${CI_USER}   ALL=(ALL:ALL) ALL" >> /etc/sudoers

COPY ccache.conf /etc/.
USER ${CI_USER}
RUN pipx install conan
WORKDIR /home/${CI_USER}


# =================================
# VS Code devcontainer environment
# =================================

FROM cpp-docker-common as cpp-docker-devcontainer

ARG GCC_VER=14
ENV PATH="${PATH}:/root/.local/bin/:/opt/arm-gnu-toolchain-16.2.rel1-x86_64-arm-none-eabi/bin/"

RUN add-apt-repository -y ppa:ubuntu-toolchain-r/test \
  && apt-get update \
  && apt-get -y install --no-install-recommends \
    gcc-${GCC_VER} g++-${GCC_VER} gdb lldb-${CLANG_COMPILER_VERSION} lld-${CLANG_COMPILER_VERSION} \
    clangd-${CLANG_COMPILER_VERSION} openssh-client gpg-agent socat rsync make zip \
    neovim emacs nano xz-utils \
  && update-alternatives --install /usr/bin/gcc gcc "$(command -v gcc-${GCC_VER})" 100 \
  && update-alternatives --install /usr/bin/g++ g++ "$(command -v g++-${GCC_VER})" 100 \
  && apt-get autoremove -y \
  && apt-get clean \
  && rm -rf /var/lib/apt/lists/*

RUN wget -O archive.tar.xz "https://gitlab.arm.com/api/v4/projects/tooling%2Fgnu-toolchains-for-arm/packages/generic/gnu-toolchain/16.2.rel1/arm-gnu-toolchain-16.2.rel1-x86_64-arm-none-eabi.tar.xz" \
  && echo 1d5335acd8f4174f7bade99840a136b6996e5c6156147d41356939dc4d13c2d2 archive.tar.xz | sha256sum -c - \
  && tar xf archive.tar.xz -C /opt \
  && rm archive.tar.xz

RUN pipx install conan

CMD ["/bin/bash"]
