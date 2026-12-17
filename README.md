# Student Information System

A C++ command-line application for managing student records using PostgreSQL and Docker.

## Features

- Add student records.
- Display student records.
- Update student information.
- Delete student records.
- Validate user input.
- Handle database operations using transactions.
- Run the application using Docker.

## Technologies

- C++17
- PostgreSQL
- libpqxx
- Docker
- CMake
- Google Test
- GitHub Actions

## Project Structure

```text
student-information-system/
├── include/
├── src/
├── tests/
├── scripts/
├── docs/
├── .github/
├── Dockerfile
├── CMakeLists.txt
├── README.md
├── INSTALL.md
├── MANUAL.md
└── DEMO.md
```

## Installation

See [INSTALL.md](INSTALL.md) for installation and configuration instructions.

## User Manual

See [MANUAL.md](MANUAL.md) for application usage instructions.

## Demo

See [DEMO.md](DEMO.md) for the demonstration steps.

## Docker Hub

Docker image:

`tahacasimkaya/sis-project-app:v1.0`

## Testing

Run the automated tests using:

```bash
ctest --test-dir build --output-on-failure
```

## License

This project is licensed under the MIT License.
