# Student Information System – Demo Script

## 1. Project Introduction
- Introduce the Student Information System.
- Explain that the application is developed using C++ and PostgreSQL.
- Briefly introduce Docker and the project architecture.

## 2. Start the Application
- Show the project directory.
- Start the Docker containers using `./scripts/start.sh`.
- Show the running containers using `docker ps`.

## 3. Demonstrate Student Operations
- Run the application.
- Add a new student record.
- List all student records.
- Update an existing student's information.
- Delete a student record.
- Show the results of each operation.

## 4. Input Validation
- Try entering invalid student information.
- Demonstrate how the application handles invalid input.

## 5. Database and Docker
- Explain how the application connects to PostgreSQL.
- Show that the database runs in a separate Docker container.
- Explain that the named volume preserves database data.

## 6. Automated Testing
- Run the automated tests using `ctest --test-dir build --output-on-failure`.
- Show the test results.

## 7. Stop the Containers
- Stop the containers using `./scripts/stop.sh`.

## 8. Conclusion
- Summarize the main features and technologies.
- Show the GitHub repository and Docker Hub image.
