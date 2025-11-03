# 🪟 Windows vs 🐧 Linux - Build & Flash Guide

## 🎯 The Good News

**99% of commands are identical!** The only differences are:
1. **Serial port names** (COM3 vs /dev/ttyUSB0)
2. **How you find the port**
3. **Docker permissions** (Linux only)

---

## 📋 Side-by-Side Comparison

### Clone Repository

**Windows (PowerShell)**:
```powershell
git clone https://github.com/ansarirahim/esp32s3-dualusb-fw-clean.git
cd esp32s3-dualusb-fw-clean
```

**Linux (Bash)**:
```bash
git clone https://github.com/ansarirahim/esp32s3-dualusb-fw-clean.git
cd esp32s3-dualusb-fw-clean
```

✅ **IDENTICAL**

---

### Build Firmware

**Windows (PowerShell)**:
```powershell
docker-compose run --rm esp32 idf.py build
```

**Linux (Bash)**:
```bash
docker-compose run --rm esp32 idf.py build
```

✅ **IDENTICAL**

---

### Flash to Device

**Windows (PowerShell)**:
```powershell
docker-compose run --rm esp32 idf.py flash
```

**Linux (Bash)**:
```bash
docker-compose run --rm esp32 idf.py flash
```

✅ **IDENTICAL** (auto-detects port)

---

### Flash to Specific Port

**Windows (PowerShell)**:
```powershell
docker-compose run --rm esp32 idf.py -p COM3 flash
```

**Linux (Bash)**:
```bash
docker-compose run --rm esp32 idf.py -p /dev/ttyUSB0 flash
```

⚠️ **DIFFERENT** - Port names only

---

### Monitor Serial Output

**Windows (PowerShell)**:
```powershell
docker-compose run --rm esp32 idf.py monitor
```

**Linux (Bash)**:
```bash
docker-compose run --rm esp32 idf.py monitor
```

✅ **IDENTICAL**

---

### Run Tests

**Windows (PowerShell)**:
```powershell
docker-compose run --rm esp32 idf.py test
```

**Linux (Bash)**:
```bash
docker-compose run --rm esp32 idf.py test
```

✅ **IDENTICAL**

---

### Clean Build

**Windows (PowerShell)**:
```powershell
docker-compose run --rm esp32 idf.py clean
docker-compose run --rm esp32 idf.py build
```

**Linux (Bash)**:
```bash
docker-compose run --rm esp32 idf.py clean
docker-compose run --rm esp32 idf.py build
```

✅ **IDENTICAL**

---

### Erase Flash

**Windows (PowerShell)**:
```powershell
docker-compose run --rm esp32 idf.py erase_flash
```

**Linux (Bash)**:
```bash
docker-compose run --rm esp32 idf.py erase_flash
```

✅ **IDENTICAL**

---

## 🔍 Finding Serial Ports

### Windows (PowerShell)

**Method 1: PowerShell Command**
```powershell
Get-WmiObject Win32_SerialPort | Select-Object Name, Description
```

**Method 2: Device Manager**
- Settings > Device Manager > Ports (COM & LPT)
- Look for "USB Serial Device" or similar

**Common Ports**: COM1, COM2, COM3, COM4, etc.

---

### Linux (Bash)

**Method 1: List Devices**
```bash
ls /dev/ttyUSB*
ls /dev/ttyACM*
```

**Method 2: Check dmesg**
```bash
dmesg | grep tty
```

**Method 3: Check lsusb**
```bash
lsusb
```

**Common Ports**: /dev/ttyUSB0, /dev/ttyUSB1, /dev/ttyACM0, etc.

---

## 🐛 Troubleshooting

### Docker Not Running

**Windows**:
```powershell
# Check if Docker is running
docker --version

# If not, open Docker Desktop application
```

**Linux**:
```bash
# Check if Docker is running
docker --version

# Start Docker service
sudo systemctl start docker

# Or check status
sudo systemctl status docker
```

---

### Permission Denied (Linux Only)

**Problem**: `permission denied while trying to connect to Docker daemon`

**Solution**:
```bash
# Add user to docker group
sudo usermod -aG docker $USER

# Apply changes
newgrp docker

# Verify
docker ps
```

---

### Serial Port Not Found

**Windows**:
```powershell
# List all ports
Get-WmiObject Win32_SerialPort

# Try different port
docker-compose run --rm esp32 idf.py -p COM3 flash
```

**Linux**:
```bash
# List all ports
ls /dev/ttyUSB*

# Check permissions
ls -la /dev/ttyUSB0

# Add user to dialout group if needed
sudo usermod -aG dialout $USER
```

---

### Build Fails

**Both Windows and Linux**:
```bash
# Clean Docker cache
docker system prune -a --volumes -f

# Rebuild without cache
docker-compose build --no-cache

# Try building again
docker-compose run --rm esp32 idf.py build
```

---

### Flash Fails

**Both Windows and Linux**:
```bash
# Erase flash first
docker-compose run --rm esp32 idf.py erase_flash

# Then flash
docker-compose run --rm esp32 idf.py flash
```

---

## 📊 Key Differences Summary

| Aspect | Windows | Linux |
|--------|---------|-------|
| **Shell** | PowerShell / CMD | Bash / Zsh |
| **Serial Port** | COM3 | /dev/ttyUSB0 |
| **Find Port** | Device Manager | `ls /dev/ttyUSB*` |
| **Docker** | Docker Desktop | Docker service |
| **Permissions** | Usually automatic | May need `usermod` |
| **Path Separator** | `\` | `/` |
| **Commands** | Same | Same |

---

## ✅ Complete Workflow

### Windows (PowerShell)
```powershell
# 1. Clone
git clone https://github.com/ansarirahim/esp32s3-dualusb-fw-clean.git
cd esp32s3-dualusb-fw-clean

# 2. Build
docker-compose run --rm esp32 idf.py build

# 3. Flash
docker-compose run --rm esp32 idf.py flash

# 4. Monitor (new terminal)
docker-compose run --rm esp32 idf.py monitor

# 5. Test (another terminal)
docker-compose run --rm esp32 idf.py test
```

### Linux (Bash)
```bash
# 1. Clone
git clone https://github.com/ansarirahim/esp32s3-dualusb-fw-clean.git
cd esp32s3-dualusb-fw-clean

# 2. Build
docker-compose run --rm esp32 idf.py build

# 3. Flash
docker-compose run --rm esp32 idf.py flash

# 4. Monitor (new terminal)
docker-compose run --rm esp32 idf.py monitor

# 5. Test (another terminal)
docker-compose run --rm esp32 idf.py test
```

---

## 🎯 Quick Reference

### Most Common Commands

**Both Windows and Linux**:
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

**Only difference**: Serial port name when needed
- Windows: `-p COM3`
- Linux: `-p /dev/ttyUSB0`

---

## 🚀 Ready to Build!

**The process is the same on both platforms!**

Just remember:
1. ✅ Clone the repository
2. ✅ Run `docker-compose run --rm esp32 idf.py build`
3. ✅ Run `docker-compose run --rm esp32 idf.py flash`
4. ✅ Run `docker-compose run --rm esp32 idf.py monitor`
5. ✅ Test your device!

**Windows and Linux users can follow the exact same steps!** 🎉

