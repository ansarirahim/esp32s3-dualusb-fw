# 🐳 Docker Setup & Command Guide

## ⚠️ Common Issues & Solutions

### Issue 1: `docker-compose: not found`

**Problem**:
```
docker-compose: The term 'docker-compose' is not recognized
```

**Solution**: Use `docker compose` (without hyphen) instead:
```powershell
# Wrong
docker-compose run --rm esp32 idf.py flash

# Correct
docker compose run --rm esp32 idf.py flash
```

---

### Issue 2: `docker: not found`

**Problem**:
```
docker: The term 'docker' is not recognized as a name of a cmdlet
```

**Solution**: Docker is not in your PATH. Try one of these:

#### Option A: Restart PowerShell
```powershell
# Close PowerShell completely
# Open a new PowerShell window
# Docker should now be available
```

#### Option B: Start Docker Desktop
```powershell
# Make sure Docker Desktop is running
# Check: Look for Docker icon in system tray
# If not running, open Docker Desktop application
```

#### Option C: Add Docker to PATH (Windows)
```powershell
# Find Docker installation
$env:Path += ";C:\Program Files\Docker\Docker\resources\bin"

# Test
docker --version
```

#### Option D: Use Full Path
```powershell
# Use full path to docker
"C:\Program Files\Docker\Docker\resources\bin\docker" compose run --rm esp32 idf.py flash
```

---

## ✅ Correct Commands (Windows PowerShell)

### Build
```powershell
docker compose run --rm esp32 idf.py build
```

### Flash
```powershell
docker compose run --rm esp32 idf.py flash
```

### Monitor
```powershell
docker compose run --rm esp32 idf.py monitor
```

### Test
```powershell
docker compose run --rm esp32 idf.py test
```

### Clean
```powershell
docker compose run --rm esp32 idf.py clean
```

### Erase Flash
```powershell
docker compose run --rm esp32 idf.py erase_flash
```

### Build Full
```powershell
docker compose up --build
```

### Down
```powershell
docker compose down
```

---

## ✅ Correct Commands (Linux Bash)

### Build
```bash
docker compose run --rm esp32 idf.py build
```

### Flash
```bash
docker compose run --rm esp32 idf.py flash
```

### Monitor
```bash
docker compose run --rm esp32 idf.py monitor
```

### Test
```bash
docker compose run --rm esp32 idf.py test
```

### Clean
```bash
docker compose run --rm esp32 idf.py clean
```

### Erase Flash
```bash
docker compose run --rm esp32 idf.py erase_flash
```

### Build Full
```bash
docker compose up --build
```

### Down
```bash
docker compose down
```

---

## 🔧 Troubleshooting

### Docker Desktop Not Running

**Windows**:
1. Open Start Menu
2. Search for "Docker Desktop"
3. Click to launch
4. Wait for it to start (check system tray)
5. Try command again

**Linux**:
```bash
sudo systemctl start docker
sudo systemctl status docker
```

### Docker Not in PATH

**Windows**:
```powershell
# Check if Docker is installed
Get-Command docker

# If not found, restart PowerShell
# If still not found, add to PATH:
$env:Path += ";C:\Program Files\Docker\Docker\resources\bin"
```

**Linux**:
```bash
# Check if Docker is installed
which docker

# If not found, install:
sudo apt-get install docker.io
```

### Permission Denied (Linux)

```bash
# Add user to docker group
sudo usermod -aG docker $USER

# Apply changes
newgrp docker

# Test
docker ps
```

---

## 📋 Quick Checklist

Before running commands, verify:

- [ ] Docker Desktop is running (Windows)
- [ ] Docker service is running (Linux)
- [ ] `docker --version` works
- [ ] `docker compose --version` works
- [ ] You're in the project directory
- [ ] `docker-compose.yml` exists in current directory

---

## 🚀 Complete Workflow

### Windows (PowerShell)
```powershell
# 1. Navigate to project
cd esp32s3-dualusb-fw-clean

# 2. Verify Docker is running
docker --version

# 3. Build
docker compose run --rm esp32 idf.py build

# 4. Flash
docker compose run --rm esp32 idf.py flash

# 5. Monitor (in new terminal)
docker compose run --rm esp32 idf.py monitor

# 6. Test (in another terminal)
docker compose run --rm esp32 idf.py test
```

### Linux (Bash)
```bash
# 1. Navigate to project
cd esp32s3-dualusb-fw-clean

# 2. Verify Docker is running
docker --version

# 3. Build
docker compose run --rm esp32 idf.py build

# 4. Flash
docker compose run --rm esp32 idf.py flash

# 5. Monitor (in new terminal)
docker compose run --rm esp32 idf.py monitor

# 6. Test (in another terminal)
docker compose run --rm esp32 idf.py test
```

---

## 🎯 Key Points

1. **Use `docker compose`** (no hyphen) - newer syntax
2. **Make sure Docker is running** - check system tray or service
3. **Restart PowerShell** if Docker not found - PATH updates need restart
4. **Use full path** if needed - `C:\Program Files\Docker\Docker\resources\bin\docker`

---

## ✅ Ready to Build!

Once Docker is working, you can build and flash:

```powershell
docker compose run --rm esp32 idf.py build
docker compose run --rm esp32 idf.py flash
```

**That's it! 🚀**

