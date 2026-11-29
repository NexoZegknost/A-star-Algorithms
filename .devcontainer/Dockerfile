FROM ubuntu:22.04

RUN apt-get update  && apt install -y figlet && \
    apt-get install -y g++-11 gcc-11 gdb wget && \
    update-alternatives --install /usr/bin/g++ g++ /usr/bin/g++-11 100 && \
    update-alternatives --install /usr/bin/gcc gcc /usr/bin/gcc-11 100

WORKDIR /workspace

RUN apt-get clean && rm -rf /var/lib/apt/lists/*