# TOra - Toolkit for Oracle
# Multi-stage Docker build for development and deployment
#
# Build: docker build -t tora .
# Run:   docker run -it --rm tora

# =============================================================================
# Stage 1: Build environment
# =============================================================================
FROM ubuntu:24.04 AS builder

ENV DEBIAN_FRONTEND=noninteractive

# Install build dependencies
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    cmake \
    git \
    qt6-base-dev \
    qt6-tools-dev \
    libqt6sql6-mysql \
    libqt6sql6-psql \
    libqscintilla2-qt6-dev \
    libboost-all-dev \
    libpq-dev \
    libloki-dev \
    ca-certificates \
    && rm -rf /var/lib/apt/lists/*

# Copy source
WORKDIR /build
COPY . .

# Build TOra
RUN mkdir -p build && cd build && \
    cmake \
        -DCMAKE_BUILD_TYPE=Release \
        -DCMAKE_INSTALL_PREFIX=/usr/local \
        -DWANT_INTERNAL_QSCINTILLA=ON \
        -DWANT_INTERNAL_LOKI=ON \
        -DENABLE_ORACLE=OFF \
        -DENABLE_PGSQL=ON \
        .. && \
    make -j$(nproc) && \
    make install

# =============================================================================
# Stage 2: Runtime environment
# =============================================================================
FROM ubuntu:24.04 AS runtime

ENV DEBIAN_FRONTEND=noninteractive

# Install runtime dependencies
RUN apt-get update && apt-get install -y --no-install-recommends \
    libqt6core6 \
    libqt6gui6 \
    libqt6widgets6 \
    libqt6network6 \
    libqt6sql6 \
    libqt6sql6-mysql \
    libqt6sql6-psql \
    libqt6xml6 \
    libqt6printsupport6 \
    libqscintilla2-qt6-15 \
    libboost-system1.83.0 \
    libpq5 \
    ca-certificates \
    && rm -rf /var/lib/apt/lists/*

# Copy built application
COPY --from=builder /usr/local /usr/local

# Create non-root user
RUN useradd -m -s /bin/bash tora
USER tora
WORKDIR /home/tora

# Set display for X11 forwarding
ENV DISPLAY=:0

ENTRYPOINT ["tora"]
