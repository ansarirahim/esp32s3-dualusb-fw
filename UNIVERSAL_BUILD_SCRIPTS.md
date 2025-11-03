# 🚀 Universal Build Scripts - Machine/User/Path Independent

## ✨ What Are These?

Two universal build scripts that work **anywhere**, on **any machine**, for **any user**:

- **build.bat** - Windows (PowerShell, CMD)
- **build.sh** - Linux/Mac (Bash)

## 🎯 Key Features

✅ **Machine-independent** - Works on any Windows/Linux/Mac machine
✅ **User-independent** - Works for any user account
✅ **Path-independent** - Works from any directory
✅ **No Docker PATH issues** - Handles Docker automatically
✅ **Error handling** - Catches and reports errors
✅ **Colored output** - Easy to read
✅ **Simple commands** - Just run `build.bat build` or `./build.sh build`

---

## 🪟 Windows Usage

### Setup (One-time)

1. Copy `build.bat` to your project root
2. Done! No PATH configuration needed

### Usage

```powershell
# Navigate to project
cd C:\path\to\esp32s3-dualusb-fw-clean

# Build
.\build.bat build

# Flash
.\build.bat flash

# Monitor
.\build.bat monitor

# Test
.\build.bat test

# Clean
.\build.bat clean

# Erase
.\build.bat erase

# Build and Flash
.\build.bat full

# Help
.\build.bat help
```

### Examples

```powershell
# From any directory
cd D:\github\esp32s3-dualusb-fw-clean
.\build.bat build

# Or from C:\
cd C:\Users\Michael\Desktop\esp32s3-dualusb-fw-clean
.\build.bat flash

# Works anywhere!
```

---

## 🐧 Linux/Mac Usage

### Setup (One-time)

1. Copy `build.sh` to your project root
2. Make it executable:
   ```bash
   chmod +x build.sh
   ```
3. Done!

### Usage

```bash
# Navigate to project
cd /home/user/esp32s3-dualusb-fw-clean

# Build
./build.sh build

# Flash
./build.sh flash

# Monitor
./build.sh monitor

# Test
./build.sh test

# Clean
./build.sh clean

# Erase
./build.sh erase

# Build and Flash
./build.sh full

# Help
./build.sh help
```

### Examples

```bash
# From any directory
cd ~/projects/esp32s3-dualusb-fw-clean
./build.sh build

# Or from /opt/
cd /opt/esp32s3-dualusb-fw-clean
./build.sh flash

# Works anywhere!
```

---

## 📋 Available Commands

| Command | Description |
|---------|-------------|
| `build` | Build firmware |
| `flash` | Flash to device |
| `monitor` | Monitor serial output |
| `test` | Run unit tests |
| `clean` | Clean build artifacts |
| `erase` | Erase flash memory |
| `full` | Build and flash |
| `help` | Show help |

---

## ✅ Complete Workflow

### Windows
```powershell
# 1. Clone
git clone https://github.com/ansarirahim/esp32s3-dualusb-fw-clean.git
cd esp32s3-dualusb-fw-clean

# 2. Build
.\build.bat build

# 3. Flash
.\build.bat flash

# 4. Monitor (new terminal)
.\build.bat monitor

# 5. Test (another terminal)
.\build.bat test
```

### Linux/Mac
```bash
# 1. Clone
git clone https://github.com/ansarirahim/esp32s3-dualusb-fw-clean.git
cd esp32s3-dualusb-fw-clean

# 2. Make executable
chmod +x build.sh

# 3. Build
./build.sh build

# 4. Flash
./build.sh flash

# 5. Monitor (new terminal)
./build.sh monitor

# 6. Test (another terminal)
./build.sh test
```

---

## 🔍 How It Works

### Windows (build.bat)

1. **Finds script location** - Works from any directory
2. **Checks Docker** - Verifies Docker is installed
3. **Checks docker-compose.yml** - Verifies project files
4. **Runs command** - Executes the requested command
5. **Reports status** - Shows success/failure with colors

### Linux/Mac (build.sh)

1. **Finds script location** - Works from any directory
2. **Checks Docker** - Verifies Docker is installed
3. **Checks docker-compose.yml** - Verifies project files
4. **Runs command** - Executes the requested command
5. **Reports status** - Shows success/failure with colors

---

## 🎯 Why This Is Better

### Before (Manual Commands)
```powershell
# Need to know exact Docker command
docker compose run --rm esp32 idf.py build

# Docker PATH issues
docker: not found

# Need to remember all commands
docker compose run --rm esp32 idf.py flash
docker compose run --rm esp32 idf.py monitor
docker compose run --rm esp32 idf.py test
```

### After (Using Scripts)
```powershell
# Simple, memorable commands
.\build.bat build
.\build.bat flash
.\build.bat monitor
.\build.bat test

# No PATH issues - script handles it
# Works on any machine
# Works for any user
```

---

## 🚀 Distribution

### For Michael

Just include these files in the repository:
- `build.bat` - For Windows users
- `build.sh` - For Linux/Mac users

Michael can then use:
```powershell
# Windows
.\build.bat build
.\build.bat flash

# Or Linux/Mac
./build.sh build
./build.sh flash
```

### For GitHub

Add to repository:
```
esp32s3-dualusb-fw-clean/
├── build.bat          ← Windows script
├── build.sh           ← Linux/Mac script
├── docker-compose.yml
├── Dockerfile
├── main/
├── test/
└── ...
```

---

## ✅ Advantages

1. **No PATH configuration** - Works out of the box
2. **No Docker knowledge needed** - Just run `build.bat build`
3. **Works anywhere** - Any directory, any machine
4. **Error handling** - Catches and reports problems
5. **Colored output** - Easy to read
6. **Simple commands** - Easy to remember
7. **Cross-platform** - Windows, Linux, Mac
8. **User-friendly** - No technical knowledge needed

---

## 🔧 Troubleshooting

### Windows: "build.bat is not recognized"

```powershell
# Make sure you're in the project directory
cd C:\path\to\esp32s3-dualusb-fw-clean

# Use .\ prefix
.\build.bat build
```

### Linux/Mac: "Permission denied"

```bash
# Make script executable
chmod +x build.sh

# Then run
./build.sh build
```

### Docker not found

The script will tell you:
```
ERROR: Docker is not installed or not in PATH
Please install Docker Desktop from: https://www.docker.com/products/docker-desktop
```

---

## 📞 For Michael

Just tell him:

> Use the build scripts instead of typing Docker commands:
>
> **Windows**:
> ```powershell
> .\build.bat build
> .\build.bat flash
> .\build.bat monitor
> ```
>
> **Linux/Mac**:
> ```bash
> ./build.sh build
> ./build.sh flash
> ./build.sh monitor
> ```
>
> Much simpler! No need to remember Docker commands.

---

**Ready to use! 🚀**

