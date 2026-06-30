# Gunakan Ubuntu base image
FROM ubuntu:22.04

# Hindari prompt interaktif saat instalasi paket
ENV DEBIAN_FRONTEND=noninteractive

# Update sistem dan install dependensi untuk build C++ dan liboqs
RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    ninja-build \
    git \
    libssl-dev \
    python3 \
    wget \
    nano \
    && rm -rf /var/lib/apt/lists/*

# Set direktori kerja
WORKDIR /workspace

# Clone repository liboqs
RUN git clone -b main https://github.com/open-quantum-safe/liboqs.git

# Build liboqs dari source
WORKDIR /workspace/liboqs
RUN mkdir build && cd build && \
    cmake -GNinja -DOQS_USE_OPENSSL=ON -DBUILD_SHARED_LIBS=ON .. && \
    ninja && \
    ninja install

# Update linker cache agar liboqs.so dikenali oleh sistem
RUN ldconfig

# Set direktori kerja kembali untuk kode C++ kita nanti
WORKDIR /workspace/project

# Jalankan bash shell saat container menyala
CMD ["/bin/bash"]