# 🔧 Michael - Docker Build Fix Instructions

## ❌ Your Error

```
ERROR [esp32 5/6] RUN idf.py set-target esp32s3:
0.585 /bin/sh: 1: idf.py: not found
```

## ✅ Quick Fix - Option 1 (Recommended)

Pull the latest fixed version from GitHub:

```bash
cd D:\github
rm -r esp32s3-dualusb-fw-clean
git clone https://github.com/ansarirahim/esp32s3-dualusb-fw-clean.git
cd esp32s3-dualusb-fw-clean
docker-compose build --no-cache
docker-compose run --rm esp32 idf.py flash
```

## ✅ Quick Fix - Option 2 (If You Want to Keep Your Copy)

Update your existing repository:

```bash
cd D:\github\esp32s3-dualusb-fw-clean\esp32s3-dualusb-fw
git pull origin master
docker-compose build --no-cache
```

## 🔍 What Was Wrong

Your Dockerfile was missing the ESP-IDF environment sourcing. The `idf.py` command is only available after sourcing the environment.

## 🔧 Manual Fix (If Needed)

If you want to manually fix your Dockerfile:

### Step 1: Edit Dockerfile

Open `D:\github\esp32s3-dualusb-fw-clean\esp32s3-dualusb-fw\Dockerfile`

**Find these lines**:
```dockerfile
# Set target
RUN idf.py set-target esp32s3

# Pre-download dependencies
RUN idf.py build --dry-run || true

# Default command
CMD ["/bin/bash"]
```

**Replace with**:
```dockerfile
# Source ESP-IDF environment and set target
RUN . $IDF_PATH/export.sh && idf.py set-target esp32s3

# Pre-download dependencies
RUN . $IDF_PATH/export.sh && idf.py build --dry-run || true

# Default command - source environment on entry
CMD ["/bin/bash", "-c", ". $IDF_PATH/export.sh && /bin/bash"]
```

### Step 2: Edit docker-compose.yml

Open `D:\github\esp32s3-dualusb-fw-clean\esp32s3-dualusb-fw\docker-compose.yml`

**Find this section**:
```yaml
    privileged: true
```

**Add this line after it**:
```yaml
    entrypoint: /bin/bash -c ". $IDF_PATH/export.sh && exec /bin/bash"
```

### Step 3: Rebuild

```bash
docker-compose build --no-cache
docker-compose run --rm esp32 idf.py flash
```

## 🚀 After the Fix

Once fixed, you can use these commands:

```bash
# Build
docker-compose run --rm esp32 idf.py build

# Flash
docker-compose run --rm esp32 idf.py flash

# Monitor
docker-compose run --rm esp32 idf.py monitor

# Test
docker-compose run --rm esp32 idf.py test
```

## 🐛 If You Still Have Issues

### Clean Docker Cache

```bash
docker system prune -a --volumes -f
docker-compose build --no-cache
```

### Rebuild Everything

```bash
docker-compose down
docker rmi esp32-build
docker-compose build --no-cache
```

### Check Docker is Running

```bash
docker --version
```

If Docker is not found, make sure Docker Desktop is running.

## 📞 Need Help?

1. **Try Option 1 first** - Pull latest from GitHub
2. **If that doesn't work** - Try Option 2 - Update your copy
3. **If still stuck** - Manually apply the fix from Step 1-3

---

## ✅ Recommended: Use Option 1

The cleanest solution is to clone the latest fixed version:

```bash
cd D:\github
rm -r esp32s3-dualusb-fw-clean
git clone https://github.com/ansarirahim/esp32s3-dualusb-fw-clean.git
cd esp32s3-dualusb-fw-clean
docker-compose build --no-cache
docker-compose run --rm esp32 idf.py flash
```

This ensures you have the latest fixed version with all updates.

---

**Repository**: https://github.com/ansarirahim/esp32s3-dualusb-fw-clean

**Latest Commit**: 7c61d9c - Fix: Source ESP-IDF environment in Dockerfile and docker-compose

**Status**: ✅ Fixed and Ready to Use

