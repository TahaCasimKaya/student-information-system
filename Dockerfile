
FROM ubuntu:22.04

# Install C++ compiler, CMake and PostgreSQL libraries
RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    pkg-config \
    libpq-dev \
    libpqxx-dev \
    libgtest-dev \
    && rm -rf /var/lib/apt/lists/*
    
# Set working directory
WORKDIR /app

# Copy project files
COPY CMakeLists.txt .
COPY include/ include/
COPY src/ src/
COPY tests/ tests/

# Build the application
RUN cmake -S . -B build && \
    cmake --build build

# Start the application
CMD ["./build/sis-app"]
