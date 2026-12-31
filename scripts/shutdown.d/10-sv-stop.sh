msg "Waiting for services to stop..."
sv force-stop /etc/synit/service/*
sv exit /etc/synit/service/*
