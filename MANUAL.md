# Student Information System – User Manual

## 1. Introduction

The Student Information System is a C++ command-line application that allows users to manage student records using a PostgreSQL database.

The application supports adding, listing, updating, and deleting student information.

## 2. Starting the Application

Before starting the application, make sure that PostgreSQL is running and the required database environment variables are configured.

The application requires these environment variables:

- `DB_HOST`
- `DB_PORT`
- `DB_NAME`
- `DB_USER`
- `DB_PASSWORD`

For Docker execution, start the containers using:

```bash
./scripts/start.sh
```

## 3. Main Menu

After a successful database connection, the application displays the following menu:

```text
====================================
   STUDENT INFORMATION SYSTEM
====================================
1. Add Student
2. List All Students
3. Update Student
4. Delete Student
5. Exit
Choose an option:
```

Enter a number to select an operation.

## 4. Add Student

1. Select option `1`.
2. Enter the student's name.
3. Enter the student's surname.
4. Enter the department.
5. Enter the email address.

All fields must contain information, and the email must have a valid format.

If the information is valid, the student is added to the database.

## 5. List All Students

1. Select option `2`.
2. The application retrieves all student records.
3. Student ID, name, surname, department, and email are displayed.

If the database contains no students, the application displays a message indicating that no records were found.

## 6. Update Student

1. Select option `3`.
2. Enter the student ID.
3. Enter the new name.
4. Enter the new surname.
5. Enter the new department.
6. Enter the new email address.

The application updates the selected student's information if the student exists and the new information is valid.

## 7. Delete Student

1. Select option `4`.
2. Enter the student ID.
3. The application deletes the selected student if the record exists.

## 8. Exit

Select option `5` to exit the application.

The application displays a goodbye message before closing.

## 9. Input Validation and Error Handling

The application checks user input to prevent invalid data.

- Empty fields are not accepted.
- Email addresses must have a valid format.
- Student IDs must be positive numbers.
- Menu selections must be valid numbers.
- Invalid menu options are rejected.
- Database operation errors are displayed to the user.

## 10. Automated Tests

The project includes automated tests for input validation and database operations.

Run the tests with:

```bash
ctest --test-dir build --output-on-failure
```

## 11. Stopping Docker Containers

To stop the Docker containers, run:

```bash
./scripts/stop.sh
```

## 12. Additional Information

For installation instructions, see `INSTALL.md`.

For project information, see `README.md`.

For demonstration steps, see `DEMO.md`.

