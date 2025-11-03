# ⚡ Quick Commands Reference

## 🪟 Windows (PowerShell)

### Clone & Setup
```powershell
git clone https://github.com/ansarirahim/esp32s3-dualusb-fw-clean.git
cd esp32s3-dualusb-fw-clean
```

### Build
```powershell
docker-compose run --rm esp32 idf.py build
```

### Flash
```powershell
docker-compose run --rm esp32 idf.py flash
```

### Monitor Serial
```powershell
docker-compose run --rm esp32 idf.py monitor
```

### Run Tests
```powershell
docker-compose run --rm esp32 idf.py test
```

### Clean Build
```powershell
docker-compose run --rm esp32 idf.py clean
docker-compose run --rm esp32 idf.py build
```

### Erase Flash
```powershell
docker-compose run --rm esp32 idf.py erase_flash
```

### Find Serial Port
```powershell
Get-WmiObject Win32_SerialPort | Select-Object Name, Description
```

### Flash to Specific Port
```powershell
docker-compose run --rm esp32 idf.py -p COM3 flash
```

### Clean Docker Cache
```powershell
docker system prune -a --volumes -f
docker-compose build --no-cache
```

---

## 🐧 Linux (Bash)

### Clone & Setup
```bash
git clone https://github.com/ansarirahim/esp32s3-dualusb-fw-clean.git
cd esp32s3-dualusb-fw-clean
```

### Build
```bash
docker-compose run --rm esp32 idf.py build
```

### Flash
```bash
docker-compose run --rm esp32 idf.py flash
```

### Monitor Serial
```bash
docker-compose run --rm esp32 idf.py monitor
```

### Run Tests
```bash
docker-compose run --rm esp32 idf.py test
```

### Clean Build
```bash
docker-compose run --rm esp32 idf.py clean
docker-compose run --rm esp32 idf.py build
```

### Erase Flash
```bash
docker-compose run --rm esp32 idf.py erase_flash
```

### Find Serial Port
```bash
ls /dev/ttyUSB*
ls /dev/ttyACM*
```

### Flash to Specific Port
```bash
docker-compose run --rm esp32 idf.py -p /dev/ttyUSB0 flash
```

### Clean Docker Cache
```bash
docker system prune -a --volumes -f
docker-compose build --no-cache
```

### Fix Docker Permissions
```bash
sudo usermod -aG docker $USER
newgrp docker
```

---

## 🔄 Full Workflow

### Windows
```powershell
# 1. Clone
git clone https://github.com/ansarirahim/esp32s3-dualusb-fw-clean.git
cd esp32s3-dualusb-fw-clean

# 2. Build
docker-compose run --rm esp32 idf.py build

# 3. Flash
docker-compose run --rm esp32 idf.py flash

# 4. Monitor (in new terminal)
docker-compose run --rm esp32 idf.py monitor

# 5. Test (in another terminal)
docker-compose run --rm esp32 idf.py test
```

### Linux
```bash
# 1. Clone
git clone https://github.com/ansarirahim/esp32s3-dualusb-fw-clean.git
cd esp32s3-dualusb-fw-clean

# 2. Build
docker-compose run --rm esp32 idf.py build

# 3. Flash
docker-compose run --rm esp32 idf.py flash

# 4. Monitor (in new terminal)
docker-compose run --rm esp32 idf.py monitor

# 5. Test (in another terminal)
docker-compose run --rm esp32 idf.py test
```

---

## 🐛 Troubleshooting

### Docker Not Found
**Windows**:
```powershell
docker --version
# If not found, start Docker Desktop
```

**Linux**:
```bash
docker --version
sudo systemctl start docker
```

### Permission Denied (Linux)
```bash
sudo usermod -aG docker $USER
newgrp docker
```

### Port Not Found
**Windows**:
```powershell
Get-WmiObject Win32_SerialPort
docker-compose run --rm esp32 idf.py -p COM3 flash
```

**Linux**:
```bash
ls /dev/ttyUSB*
docker-compose run --rm esp32 idf.py -p /dev/ttyUSB0 flash
```

### Build Fails
```bash
# Both Windows and Linux
docker system prune -a --volumes -f
docker-compose build --no-cache
docker-compose run --rm esp32 idf.py build
```

### Flash Fails
```bash
# Both Windows and Linux
docker-compose run --rm esp32 idf.py erase_flash
docker-compose run --rm esp32 idf.py flash
```

---

## 📊 Command Comparison

| Task | Windows | Linux |
|------|---------|-------|
| Build | `docker-compose run --rm esp32 idf.py build` | `docker-compose run --rm esp32 idf.py build` |
| Flash | `docker-compose run --rm esp32 idf.py flash` | `docker-compose run --rm esp32 idf.py flash` |
| Monitor | `docker-compose run --rm esp32 idf.py monitor` | `docker-compose run --rm esp32 idf.py monitor` |
| Test | `docker-compose run --rm esp32 idf.py test` | `docker-compose run --rm esp32 idf.py test` |
| Clean | `docker-compose run --rm esp32 idf.py clean` | `docker-compose run --rm esp32 idf.py clean` |
| Erase | `docker-compose run --rm esp32 idf.py erase_flash` | `docker-compose run --rm esp32 idf.py erase_flash` |
| List Ports | `Get-WmiObject Win32_SerialPort` | `ls /dev/ttyUSB*` |
| Specific Port | `-p COM3` | `-p /dev/ttyUSB0` |

---

## 🎯 Key Differences

### Serial Port Names
- **Windows**: `COM1`, `COM2`, `COM3`, etc.
- **Linux**: `/dev/ttyUSB0`, `/dev/ttyUSB1`, `/dev/ttyACM0`, etc.

### Finding Ports
- **Windows**: Device Manager or PowerShell command
- **Linux**: `ls /dev/ttyUSB*` or `dmesg`

### Permissions
- **Windows**: Usually automatic
- **Linux**: May need to add user to `dialout` group

### Docker
- **Windows**: Docker Desktop (GUI)
- **Linux**: Docker service (CLI)

---

## ✅ All Commands Work the Same

**Important**: Once inside Docker, all `idf.py` commands work identically on Windows and Linux!

The only differences are:
1. Serial port names (COM3 vs /dev/ttyUSB0)
2. How you find the port
3. Docker permissions (Linux only)

---

**Ready to build and flash! 🚀**

