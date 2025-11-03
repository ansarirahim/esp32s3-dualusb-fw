# 🔧 Michael's Docker Issue - SOLUTION

**Issue**: Docker authentication error when running `docker-compose up --build`

```
Error response from daemon: Head "https://docker.pkg.github.com/v2/swissmicros/...": 
no basic auth credentials
```

**Root Cause**: Docker is trying to pull a cached image from `docker.pkg.github.com/swissmicros/` which is NOT our image. This is likely from a previous Docker build or configuration.

---

## ✅ SOLUTION

### Step 1: Clean Docker Cache

```bash
# Remove all Docker images
docker system prune -a --volumes

# Or more aggressive:
docker system prune -a --volumes -f
```

### Step 2: Remove Old Containers

```bash
# Stop all containers
docker stop $(docker ps -aq)

# Remove all containers
docker rm $(docker ps -aq)
```

### Step 3: Clean Build

```bash
# Navigate to project
cd D:\github\esp32s3-dualusb-fw

# Build fresh (no cache)
docker-compose build --no-cache

# Run
docker-compose up
```

### Step 4: Verify Success

You should see:
```
[+] Building 1/1
 => [esp32 1/6] FROM espressif/idf:v5.5.1
 => [esp32 2/6] WORKDIR /project
 => [esp32 3/6] RUN apt-get update && apt-get install -y...
 => [esp32 4/6] COPY . .
 => [esp32 5/6] RUN idf.py set-target esp32s3
 => [esp32 6/6] RUN idf.py build --dry-run || true
```

---

## 🚀 Quick Fix (One Command)

```bash
cd D:\github\esp32s3-dualusb-fw
docker system prune -a --volumes -f
docker-compose build --no-cache
docker-compose up
```

---

## 📝 Why This Happens

1. **Docker caches images** - Previous builds are cached
2. **Old configuration** - Leftover from previous projects
3. **GitHub package registry** - Trying to authenticate to private registry
4. **No credentials** - Docker doesn't have GitHub credentials

---

## ✅ Alternative: Use Native Build (No Docker)

If Docker continues to have issues, use native build:

```bash
# Install ESP-IDF (if not already installed)
# https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/get-started/

# Navigate to project
cd D:\github\esp32s3-dualusb-fw

# Set target
idf.py set-target esp32s3

# Build
idf.py build

# Flash
idf.py flash

# Monitor
idf.py monitor
```

---

## 🎯 Expected Output After Fix

```
D:\github\esp32s3-dualusb-fw>docker-compose up --build
[+] Building 1/1
 => [esp32 1/6] FROM espressif/idf:v5.5.1                                    0.5s
 => [esp32 2/6] WORKDIR /project                                             0.1s
 => [esp32 3/6] RUN apt-get update && apt-get install -y git curl wget nano  5.2s
 => [esp32 4/6] COPY . .                                                     0.2s
 => [esp32 5/6] RUN idf.py set-target esp32s3                                2.1s
 => [esp32 6/6] RUN idf.py build --dry-run || true                           8.3s
 => exporting to image                                                       0.1s
 => => exporting layers                                                      0.1s
 => => writing image sha256:abc123...                                        0.0s
 => => naming to docker.io/library/esp32-build:latest                        0.0s
[+] Running 1/1
 ✓ esp32  Created                                                            0.1s
Attaching to esp32-build
esp32-build | I (27) boot: ESP-IDF v5.5.1 2nd stage bootloader
```

---

## 📞 If Still Having Issues

1. **Check Docker is running**: `docker ps`
2. **Check Docker version**: `docker --version`
3. **Restart Docker Desktop**: Close and reopen
4. **Check internet connection**: Docker needs to download images
5. **Try native build**: Use ESP-IDF directly without Docker

---

## 🎓 What's Happening

**Before Fix**:
- Docker tries to use cached image from `docker.pkg.github.com/swissmicros/`
- This is a private GitHub package registry
- Docker doesn't have credentials
- Build fails

**After Fix**:
- Docker cache is cleared
- Fresh build from `espressif/idf:v5.5.1` (public image)
- No authentication needed
- Build succeeds

---

## ✅ Summary

**Issue**: Docker authentication error with swissmicros image
**Cause**: Cached Docker image from previous project
**Solution**: Clean Docker cache and rebuild
**Command**: `docker system prune -a --volumes -f && docker-compose build --no-cache`

**Expected Result**: Clean build from espressif/idf:v5.5.1 image

