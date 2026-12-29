msg "Waiting for services to stop..."
sv force-stop /etc/sinit/service/*
sv exit /etc/sinit/service/*
