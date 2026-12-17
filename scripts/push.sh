
#!/usr/bin/env bash

set -euo pipefail

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$PROJECT_ROOT"

DOCKERHUB_USERNAME="tahacasimkaya"
IMAGE_NAME="sis-project-app"
IMAGE_TAG="${1:-v1.0}"

if [[ "$DOCKERHUB_USERNAME" == "YOUR_DOCKERHUB_USERNAME" ]]; then
    echo "Please edit scripts/push.sh and enter your Docker Hub username."
    exit 1
fi

echo "Building Docker image..."

docker build -t "${IMAGE_NAME}:${IMAGE_TAG}" .

echo "Tagging image for Docker Hub..."

docker tag "${IMAGE_NAME}:${IMAGE_TAG}" \
    "${DOCKERHUB_USERNAME}/${IMAGE_NAME}:${IMAGE_TAG}"

echo "Pushing image to Docker Hub..."

docker push "${DOCKERHUB_USERNAME}/${IMAGE_NAME}:${IMAGE_TAG}"

echo "Image successfully pushed!"
echo "${DOCKERHUB_USERNAME}/${IMAGE_NAME}:${IMAGE_TAG}"
