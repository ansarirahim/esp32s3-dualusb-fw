# 🔧 Complete Build Troubleshooting Guide

## 🎯 Quick Fixes by Error

### Error 1: `docker-compose: not found`

```
docker-compose: The term 'docker-compose' is not recognized
```

**Fix**: Use `docker compose` (no hyphen)
```powershell
docker compose run --rm esp32 idf.py flash
```

---

### Error 2: `docker: not found`

```
docker: The term 'docker' is not recognized as a name of a cmdlet
```

**Fix**: Try these in order:

1. **Restart PowerShell**
   - Close PowerShell completely
   - Open new PowerShell window
   - Try again

2. **Start Docker Desktop**
   - Open Docker Desktop application
   - Wait for it to start
   - Try again

3. **Add Docker to PATH**
   ```powershell
   $env:Path += ";C:\Program Files\Docker\Docker\resources\bin"
   docker --version
   ```

---

### Error 3: `idf.py: not found`

```
ERROR [esp32 5/6] RUN idf.py set-target esp32s3:
0.585 /bin/sh: 1: idf.py: not found
```

**Fix**: Pull latest from GitHub (has the fix)
```powershell
cd D:\github
rm -r esp32s3-dualusb-fw-clean
git clone https://github.com/ansarirahim/esp32s3-dualusb-fw-clean.git
cd esp32s3-dualusb-fw-clean
docker compose build --no-cache
```

Or update existing:
```powershell
git pull origin master
docker compose build --no-cache
```

---

### Error 4: Docker build fails

```
failed to solve: process "/bin/sh -c ..." did not complete successfully
```

**Fix**: Clean Docker cache
```powershell
docker system prune -a --volumes -f
docker compose build --no-cache
```

---

### Error 5: Port not found

```
Failed to open port /dev/ttyUSB0
```

**Fix**: Check available ports

**Windows**:
```powershell
Get-WmiObject Win32_SerialPort | Select-Object Name, Description
docker compose run --rm esp32 idf.py -p COM3 flash
```

**Linux**:
```bash
ls /dev/ttyUSB*
docker compose run --rm esp32 idf.py -p /dev/ttyUSB0 flash
```

---

## ✅ Correct Commands

### Windows (PowerShell)
```powershell
# Build
docker compose run --rm esp32 idf.py build

# Flash
docker compose run --rm esp32 idf.py flash

# Monitor
docker compose run --rm esp32 idf.py monitor

# Test
docker compose run --rm esp32 idf.py test

# Clean
docker compose run --rm esp32 idf.py clean

# Erase
docker compose run --rm esp32 idf.py erase_flash
```

### Linux (Bash)
```bash
# Build
docker compose run --rm esp32 idf.py build

# Flash
docker compose run --rm esp32 idf.py flash

# Monitor
docker compose run --rm esp32 idf.py monitor

# Test
docker compose run --rm esp32 idf.py test

# Clean
docker compose run --rm esp32 idf.py clean

# Erase
docker compose run --rm esp32 idf.py erase_flash
```

---

## 🔍 Verification Steps

### Step 1: Check Docker is Installed
```powershell
docker --version
```

Expected output:
```
Docker version 24.0.0, build abcdef
```

### Step 2: Check Docker is Running
```powershell
docker ps
```

Expected output:
```
CONTAINER ID   IMAGE     COMMAND   CREATED   STATUS    PORTS     NAMES
```

### Step 3: Check Docker Compose
```powershell
docker compose --version
```

Expected output:
```
Docker Compose version v2.20.0
```

### Step 4: Check Project Files
```powershell
cd esp32s3-dualusb-fw-clean
ls
```

Expected files:
- Dockerfile
- docker-compose.yml
- CMakeLists.txt
- main/
- test/
- components/

### Step 5: Build
```powershell
docker compose run --rm esp32 idf.py build
```

Expected: Build completes successfully

### Step 6: Flash
```powershell
docker compose run --rm esp32 idf.py flash
```

Expected: Firmware flashes to device

---

## 🚀 Complete Workflow

```powershell
# 1. Clone
git clone https://github.com/ansarirahim/esp32s3-dualusb-fw-clean.git
cd esp32s3-dualusb-fw-clean

# 2. Verify Docker
docker --version
docker ps

# 3. Build
docker compose run --rm esp32 idf.py build

# 4. Flash
docker compose run --rm esp32 idf.py flash

# 5. Monitor (new terminal)
docker compose run --rm esp32 idf.py monitor

# 6. Test (another terminal)
docker compose run --rm esp32 idf.py test
```

---

## 📊 Troubleshooting Checklist

- [ ] Docker Desktop is running
- [ ] `docker --version` works
- [ ] `docker compose --version` works
- [ ] You're in the project directory
- [ ] `docker-compose.yml` exists
- [ ] `Dockerfile` exists
- [ ] Repository is up to date (`git pull`)
- [ ] Docker cache is clean (`docker system prune -a`)

---

## 📞 Still Having Issues?

1. **Check Docker is running** - Look for Docker icon in system tray
2. **Restart PowerShell** - Close and reopen
3. **Update repository** - `git pull origin master`
4. **Clean Docker** - `docker system prune -a --volumes -f`
5. **Rebuild** - `docker compose build --no-cache`

---

## ✅ Key Points

1. Use `docker compose` (no hyphen)
2. Make sure Docker Desktop is running
3. Restart PowerShell if Docker not found
4. Pull latest from GitHub for fixes
5. Clean Docker cache if build fails

---

**Ready to build! 🚀**

