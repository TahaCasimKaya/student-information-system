
#!/usr/bin/env bash

set -euo pipefail

echo "Stopping Student Information System..."

# Stop application container if it exists
if docker container inspect sis-app >/dev/null 2>&1; then
    docker stop sis-app
else
    echo "Application container is not running."
fi

# Stop PostgreSQL container if it exists
if docker container inspect postgres >/dev/null 2>&1; then
    docker stop postgres
    echo "PostgreSQL container stopped."
else
    echo "PostgreSQL container does not exist."
fi

echo "All services stopped."
echo "Database data has been preserved."
