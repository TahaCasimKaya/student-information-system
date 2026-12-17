# Installation Guide

## 1. Requirements

The following tools are required:

- Ubuntu 22.04 or compatible Linux distribution
- C++17 compiler
- CMake
- PostgreSQL
- libpqxx
- Git
- Docker (for containerized execution)

## 2. Clone the Repository

```bash
git clone https://github.com/TahaCasimKaya/student-information-system.git
cd student-information-system
```

## 3. Install Dependencies

Run the following commands:

```bash
sudo apt update
sudo apt install build-essential cmake pkg-config libpq-dev libpqxx-dev libgtest-dev postgresql-client
```

## 4. Configure the Database

Create your local environment configuration using the provided `.env.example` file.

Set the database connection variables:

- DB_HOST
- DB_PORT
- DB_NAME
- DB_USER
- DB_PASSWORD

Use your own database credentials. Never upload your real `.env` file to GitHub.

Make sure PostgreSQL is running and the required database and tables are available.

## 5. Build the Application

Configure the project:

```bash
cmake -S . -B build
```

Build the application:

```bash
cmake --build build
```

## 6. Run Automated Tests

Run the tests with:

```bash
ctest --test-dir build --output-on-failure
```

Database integration tests require a correctly configured and running test database.

## 7. Docker Execution

Make sure Docker is installed and running.

Start the containers:

```bash
./scripts/start.sh
```

Check running containers:

```bash
docker ps
```

Stop the containers:

```bash
./scripts/stop.sh
```

## 8. Docker Hub Image

The published image is available at:

`tahacasimkaya/sis-project-app:v1.0`

## 9. Additional Documentation

See `MANUAL.md` for application usage and `DEMO.md` for demonstration steps.
