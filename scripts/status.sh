
#!/usr/bin/env bash

set -euo pipefail

echo "===================================="
echo " Student Information System Status"
echo "===================================="

echo ""
echo "Docker containers:"
docker ps -a --filter "name=postgres" --filter "name=sis-app"

echo ""
echo "Docker network:"
if docker network inspect sis-network >/dev/null 2>&1; then
    docker network inspect sis-network --format 'Network: {{.Name}} | Driver: {{.Driver}}'
else
    echo "sis-network does not exist."
fi

echo ""
echo "Docker volume:"
if docker volume inspect sis-postgres-data >/dev/null 2>&1; then
    docker volume inspect sis-postgres-data --format 'Volume: {{.Name}}'
else
    echo "sis-postgres-data does not exist."
fi

echo ""
echo "Status check completed."
