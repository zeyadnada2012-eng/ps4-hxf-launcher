# PS4 HaxeFlixel Launcher - Docker Build Environment
# Build with: docker build -t ps4-launcher-builder .
# Run with: docker run --rm -v $(pwd)/output:/output ps4-launcher-builder

FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive
ENV PS4_SDK_PATH=/opt/ps4sdk

# Install build dependencies
RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    ninja-build \
    pkg-config \
    libpng-dev \
    libjpeg-dev \
    libfreetype6-dev \
    python3 \
    python3-pip \
    git \
    wget \
    curl \
    ca-certificates \
    && rm -rf /var/lib/apt/lists/*

# Build OpenOrbis SDK
RUN git clone --recursive https://github.com/OpenOrbis/liborbis /tmp/liborbis && \
    cd /tmp/liborbis && \
    mkdir -p build && cd build && \
    cmake .. -DCMAKE_INSTALL_PREFIX=/opt/ps4sdk -DCMAKE_BUILD_TYPE=Release -G Ninja && \
    ninja -j$(nproc) && \
    ninja install && \
    rm -rf /tmp/liborbis

# Install fake_pkg_generator
RUN git clone https://github.com/ps4dev/fake_pkg_generator /tmp/fake_pkg_generator && \
    cd /tmp/fake_pkg_generator && \
    make -j$(nproc) && \
    make install && \
    rm -rf /tmp/fake_pkg_generator

# Set up working directory
WORKDIR /workspace

# Copy project files
COPY . .

# Build launcher
RUN cd ps4_launcher && \
    mkdir -p build && cd build && \
    cmake .. -DCMAKE_TOOLCHAIN_FILE=../toolchain.cmake -DPS4_SDK_PATH=/opt/ps4sdk -DCMAKE_BUILD_TYPE=Release -G Ninja && \
    ninja -j$(nproc)

# Create package structure
RUN cd ps4_launcher && \
    mkdir -p package/eboot package/assets && \
    cp build/bin/hxf_launcher package/eboot/eboot.bin && \
    cp assets/icon0.png package/icon0.png 2>/dev/null || true && \
    cat > package/param.sfo << 'EOF'
<?xml version="1.0" encoding="utf-8"?>
<paramsfo>
  <param key="TITLE_ID" value="HXFLAUNCHER" />
  <param key="TITLE" value="HaxeFlixel Launcher" />
  <param key="VERSION" value="01.00" />
  <param key="CATEGORY" value="HG" />
  <param key="PARENTAL_LEVEL" value="1" />
  <param key="RESOLUTION" value="1920x1080" />
</paramsfo>
EOF

# Build PKG
RUN cd ps4_launcher && \
    cat > /tmp/hxf_launcher.gp4 << 'EOF'
Content-ID = XX0999-HXFLAUNCHER_00-HAXEFLIXELLAUN00
Content-Type = Game
Title = HaxeFlixel Launcher
Version = 01.00
Category = HG
Parent-Level = 1
Resolution = 1920x1080
EOF
    fake_pkg_generator /tmp/hxf_launcher.gp4 package hxf_launcher.pkg

# Output directory for artifacts
RUN mkdir -p /output && cp ps4_launcher/hxf_launcher.pkg /output/

# Default command
CMD ["cp", "ps4_launcher/hxf_launcher.pkg", "/output/"]