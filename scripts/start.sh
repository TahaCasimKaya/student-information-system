
#!/usr/bin/env bash

set -euo pipefail

# Move to project root directory
PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$PROJECT_DIR"

# Configuration
NETWORK_NAME="sis-network"
VOLUME_NAME="sis-postgres-data"
POSTGRES_CONTAINER="postgres"
APP_IMAGE="sis-project-app:v1.0"
APP_CONTAINER="sis-app"
ENV_FILE=".env.docker"

# Check environment file
if [[ ! -f "$ENV_FILE" ]]; then
    echo "Error: .env.docker file not found."
    exit 1
fi

# Load environment variables
set -a
source "$ENV_FILE"
set +a
# Validate required environment variables
: "${DB_USER:?DB_USER is required}"
: "${DB_NAME:?DB_NAME is required}"
: "${DB_PASSWORD:?DB_PASSWORD is required}"
: "${POSTGRES_DB:?POSTGRES_DB is required}"
: "${POSTGRES_USER:?POSTGRES_USER is required}"
: "${POSTGRES_PASSWORD:?POSTGRES_PASSWORD is required}"
# Create Docker network if it does not exist
if ! docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
    echo "Creating Docker network..."
    docker network create "$NETWORK_NAME"
else
    echo "Docker network already exists."
fi

# Create Docker volume if it does not exist
if ! docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1; then
    echo "Creating PostgreSQL volume..."
    docker volume create "$VOLUME_NAME"
else
    echo "PostgreSQL volume already exists."
fi

# Start or create PostgreSQL container
if docker container inspect "$POSTGRES_CONTAINER" >/dev/null 2>&1; then
    if [[ "$(docker inspect -f '{{.State.Running}}' "$POSTGRES_CONTAINER")" != "true" ]]; then
        docker start "$POSTGRES_CONTAINER"
    else
        echo "PostgreSQL is already running."
    fi
else
    docker run -d \
        --name "$POSTGRES_CONTAINER" \
        --network "$NETWORK_NAME" \
        --env-file "$ENV_FILE" \
        -v "$VOLUME_NAME:/var/lib/postgresql/data" \
        --restart unless-stopped \
        postgres:16
fi

# Wait for PostgreSQL
echo "Waiting for PostgreSQL..."

for attempt in {1..30}; do
    if docker exec "$POSTGRES_CONTAINER" \
        pg_isready -U "$DB_USER" -d "$DB_NAME" >/dev/null 2>&1; then
        echo "PostgreSQL is ready!"
        break
    fi

    if [[ "$attempt" -eq 30 ]]; then
        echo "Error: PostgreSQL did not become ready."
        exit 1
    fi

    sleep 2
done

# Build application image
echo "Building application..."
docker build -t "$APP_IMAGE" .

# Remove previous application container if it exists
if docker container inspect "$APP_CONTAINER" >/dev/null 2>&1; then
    docker rm -f "$APP_CONTAINER"
fi

# Run application
echo "Starting Student Information System..."

docker run --rm -it \
    --name "$APP_CONTAINER" \
    --network "$NETWORK_NAME" \
    --env-file "$ENV_FILE" \
    "$APP_IMAGE"

