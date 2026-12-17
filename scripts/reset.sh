
#!/usr/bin/env bash

set -euo pipefail

echo "WARNING: This will remove the Docker containers."
echo "Database volume and student records will be preserved."

read -r -p "Continue? (y/N): " answer

if [[ "$answer" != "y" && "$answer" != "Y" ]]; then
    echo "Reset cancelled."
    exit 0
fi

echo "Removing application container..."
if docker container inspect sis-app >/dev/null 2>&1; then
    docker rm -f sis-app
else
    echo "Application container does not exist."
fi

echo "Removing PostgreSQL container..."
if docker container inspect postgres >/dev/null 2>&1; then
    docker rm -f postgres
else
    echo "PostgreSQL container does not exist."
fi

echo "Removing Docker network..."
if docker network inspect sis-network >/dev/null 2>&1; then
    docker network rm sis-network
else
    echo "Docker network does not exist."
fi

echo "Reset completed."
echo "Database volume was preserved."
