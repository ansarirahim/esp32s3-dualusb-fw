# 🔨 Build and Flash Guide - Linux & Windows

## 📋 Prerequisites

### All Platforms
- **Git** installed
- **Docker** installed and running
- **ESP32-S3** microcontroller
- **USB-C cable** for flashing

### Windows Only
- **Docker Desktop** for Windows
- **WSL 2** (Windows Subsystem for Linux) - recommended
- **PowerShell** or **Command Prompt**

### Linux Only
- **Docker** service running
- **sudo** access (or user in docker group)

---

## 🚀 Quick Start (Both Platforms)

### Step 1: Clone Repository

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

### Step 2: Build

**Windows (PowerShell)**:
```powershell
docker-compose up --build
```

**Linux (Bash)**:
```bash
docker-compose up --build
```

### Step 3: Flash

**Windows (PowerShell)**:
```powershell
docker-compose run --rm esp32 idf.py flash
```

**Linux (Bash)**:
```bash
docker-compose run --rm esp32 idf.py flash
```

---

## 🔧 Detailed Commands

### Windows (PowerShell)

#### Build
```powershell
# Navigate to project
cd esp32s3-dualusb-fw-clean

# Build with Docker
docker-compose up --build

# Or just build without running
docker-compose run --rm esp32 idf.py build
```

#### Flash
```powershell
# Flash to ESP32-S3
docker-compose run --rm esp32 idf.py flash

# Flash with specific port (if multiple devices)
docker-compose run --rm esp32 idf.py -p COM3 flash

# Flash with baud rate
docker-compose run --rm esp32 idf.py -b 921600 flash
```

#### Monitor Serial Output
```powershell
# Monitor serial output
docker-compose run --rm esp32 idf.py monitor

# Monitor specific port
docker-compose run --rm esp32 idf.py -p COM3 monitor

# Monitor with specific baud rate
docker-compose run --rm esp32 idf.py -b 115200 monitor
```

#### Run Tests
```powershell
# Run all tests
docker-compose run --rm esp32 idf.py test

# Run specific test
docker-compose run --rm esp32 idf.py test test_usb_device
```

#### Clean Build
```powershell
# Clean build artifacts
docker-compose run --rm esp32 idf.py clean

# Full rebuild
docker-compose run --rm esp32 idf.py clean
docker-compose run --rm esp32 idf.py build
```

---

### Linux (Bash)

#### Build
```bash
# Navigate to project
cd esp32s3-dualusb-fw-clean

# Build with Docker
docker-compose up --build

# Or just build without running
docker-compose run --rm esp32 idf.py build
```

#### Flash
```bash
# Flash to ESP32-S3
docker-compose run --rm esp32 idf.py flash

# Flash with specific port (if multiple devices)
docker-compose run --rm esp32 idf.py -p /dev/ttyUSB0 flash

# Flash with baud rate
docker-compose run --rm esp32 idf.py -b 921600 flash
```

#### Monitor Serial Output
```bash
# Monitor serial output
docker-compose run --rm esp32 idf.py monitor

# Monitor specific port
docker-compose run --rm esp32 idf.py -p /dev/ttyUSB0 monitor

# Monitor with specific baud rate
docker-compose run --rm esp32 idf.py -b 115200 monitor
```

#### Run Tests
```bash
# Run all tests
docker-compose run --rm esp32 idf.py test

# Run specific test
docker-compose run --rm esp32 idf.py test test_usb_device
```

#### Clean Build
```bash
# Clean build artifacts
docker-compose run --rm esp32 idf.py clean

# Full rebuild
docker-compose run --rm esp32 idf.py clean
docker-compose run --rm esp32 idf.py build
```

---

## 🔍 Finding Your Serial Port

### Windows (PowerShell)
```powershell
# List all COM ports
Get-WmiObject Win32_SerialPort | Select-Object Name, Description

# Or use Device Manager
# Settings > Device Manager > Ports (COM & LPT)
```

### Linux (Bash)
```bash
# List all serial ports
ls /dev/ttyUSB*
ls /dev/ttyACM*

# Or check dmesg
dmesg | grep tty
```

---

## 🐛 Troubleshooting

### Docker Issues

**Windows - Docker not found**:
```powershell
# Check if Docker is running
docker --version

# Start Docker Desktop if not running
# (Open Docker Desktop application)
```

**Linux - Docker permission denied**:
```bash
# Add user to docker group
sudo usermod -aG docker $USER

# Apply group changes
newgrp docker

# Or use sudo
sudo docker-compose up --build
```

### Serial Port Issues

**Windows - Port not found**:
```powershell
# Check available ports
Get-WmiObject Win32_SerialPort

# Try different port
docker-compose run --rm esp32 idf.py -p COM3 flash
```

**Linux - Port not found**:
```bash
# Check available ports
ls /dev/ttyUSB*

# Check permissions
ls -la /dev/ttyUSB0

# Add user to dialout group
sudo usermod -aG dialout $USER
```

### Build Issues

**Windows - Build fails**:
```powershell
# Clean Docker cache
docker system prune -a --volumes -f

# Rebuild without cache
docker-compose build --no-cache
docker-compose run --rm esp32 idf.py build
```

**Linux - Build fails**:
```bash
# Clean Docker cache
docker system prune -a --volumes -f

# Rebuild without cache
docker-compose build --no-cache
docker-compose run --rm esp32 idf.py build
```

### Flash Issues

**Windows - Flash fails**:
```powershell
# Check port
Get-WmiObject Win32_SerialPort

# Try manual flash
docker-compose run --rm esp32 idf.py -p COM3 -b 921600 flash

# Or erase and flash
docker-compose run --rm esp32 idf.py -p COM3 erase_flash
docker-compose run --rm esp32 idf.py -p COM3 flash
```

**Linux - Flash fails**:
```bash
# Check port
ls /dev/ttyUSB*

# Try manual flash
docker-compose run --rm esp32 idf.py -p /dev/ttyUSB0 -b 921600 flash

# Or erase and flash
docker-compose run --rm esp32 idf.py -p /dev/ttyUSB0 erase_flash
docker-compose run --rm esp32 idf.py -p /dev/ttyUSB0 flash
```

---

## 📊 Common Commands Reference

| Task | Windows | Linux |
|------|---------|-------|
| **Build** | `docker-compose run --rm esp32 idf.py build` | `docker-compose run --rm esp32 idf.py build` |
| **Flash** | `docker-compose run --rm esp32 idf.py flash` | `docker-compose run --rm esp32 idf.py flash` |
| **Monitor** | `docker-compose run --rm esp32 idf.py monitor` | `docker-compose run --rm esp32 idf.py monitor` |
| **Test** | `docker-compose run --rm esp32 idf.py test` | `docker-compose run --rm esp32 idf.py test` |
| **Clean** | `docker-compose run --rm esp32 idf.py clean` | `docker-compose run --rm esp32 idf.py clean` |
| **Erase** | `docker-compose run --rm esp32 idf.py erase_flash` | `docker-compose run --rm esp32 idf.py erase_flash` |

---

## ✅ Typical Workflow

### Windows (PowerShell)
```powershell
# 1. Clone
git clone https://github.com/ansarirahim/esp32s3-dualusb-fw-clean.git
cd esp32s3-dualusb-fw-clean

# 2. Build
docker-compose run --rm esp32 idf.py build

# 3. Flash
docker-compose run --rm esp32 idf.py flash

# 4. Monitor
docker-compose run --rm esp32 idf.py monitor

# 5. Test (in another terminal)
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

# 4. Monitor
docker-compose run --rm esp32 idf.py monitor

# 5. Test (in another terminal)
docker-compose run --rm esp32 idf.py test
```

---

## 🎯 Testing the Firmware

### Device Mode Test
1. Flash firmware to ESP32-S3
2. Connect ESP32-S3 to computer via USB-C
3. Device should appear as USB drive
4. Copy files to/from the drive

### Host Mode Test
1. Flash firmware to ESP32-S3
2. Connect USB drive to ESP32-S3
3. Monitor serial output to see files detected
4. Firmware reads files from USB drive

### Dual-Mode Test
1. Flash firmware to ESP32-S3
2. Connect to computer → Device mode active
3. Disconnect from computer
4. Connect USB drive → Host mode active
5. Automatic switching works!

---

## 📞 Need Help?

1. Check **README.md** for detailed documentation
2. Check **docs/wiring.md** for hardware setup
3. Check **docs/test-notes.md** for testing guide
4. Review source code in **main/** for implementation details
5. Check **test/** for usage examples

---

**Ready to build and flash! 🚀**

