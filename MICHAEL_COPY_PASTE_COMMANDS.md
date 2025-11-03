# Copy-Paste Commands for Michael

**Just copy and paste these commands. No thinking required!**

---

## 🪟 Windows Users (PowerShell)

### Step 1: Install Docker Desktop
1. Download: https://www.docker.com/products/docker-desktop
2. Run installer
3. Restart computer
4. Open PowerShell and verify:
```powershell
docker --version
```

### Step 2: Clone Repository
```powershell
git clone https://github.com/ansarirahim/esp32s3-dualusb-fw-clean.git
cd esp32s3-dualusb-fw-clean
```

### Step 3: Build Firmware (First time: ~10 min, Next times: ~2 min)
```powershell
.\build.ps1 build
```

### Step 4: Connect ESP32-S3 via USB Cable

### Step 5: Flash to Device
```powershell
.\build.ps1 flash
```

### Step 6: Monitor Serial Output (Optional)
```powershell
.\build.ps1 monitor
```

---

## 🪟 Windows Users (Command Prompt)

### Step 1: Install Docker Desktop
1. Download: https://www.docker.com/products/docker-desktop
2. Run installer
3. Restart computer
4. Open Command Prompt and verify:
```cmd
docker --version
```

### Step 2: Clone Repository
```cmd
git clone https://github.com/ansarirahim/esp32s3-dualusb-fw-clean.git
cd esp32s3-dualusb-fw-clean
```

### Step 3: Build Firmware
```cmd
build.bat build
```

### Step 4: Connect ESP32-S3 via USB Cable

### Step 5: Flash to Device
```cmd
build.bat flash
```

### Step 6: Monitor Serial Output (Optional)
```cmd
build.bat monitor
```

---

## 🐧 Linux Users

### Step 1: Install Docker
```bash
sudo apt-get update
sudo apt-get install docker.io docker-compose
sudo usermod -aG docker $USER
# Log out and log back in
```

### Step 2: Clone Repository
```bash
git clone https://github.com/ansarirahim/esp32s3-dualusb-fw-clean.git
cd esp32s3-dualusb-fw-clean
```

### Step 3: Make Script Executable
```bash
chmod +x build.sh
```

### Step 4: Build Firmware
```bash
./build.sh build
```

### Step 5: Connect ESP32-S3 via USB Cable

### Step 6: Flash to Device
```bash
./build.sh flash
```

### Step 7: Monitor Serial Output (Optional)
```bash
./build.sh monitor
```

---

## 🍎 Mac Users

### Step 1: Install Docker Desktop
1. Download: https://www.docker.com/products/docker-desktop
2. Open the .dmg file
3. Drag Docker to Applications
4. Open Docker from Applications
5. Open Terminal and verify:
```bash
docker --version
```

### Step 2: Clone Repository
```bash
git clone https://github.com/ansarirahim/esp32s3-dualusb-fw-clean.git
cd esp32s3-dualusb-fw-clean
```

### Step 3: Make Script Executable
```bash
chmod +x build.sh
```

### Step 4: Build Firmware
```bash
./build.sh build
```

### Step 5: Connect ESP32-S3 via USB Cable

### Step 6: Flash to Device
```bash
./build.sh flash
```

### Step 7: Monitor Serial Output (Optional)
```bash
./build.sh monitor
```

---

## ✅ Verify Success

### After Build
You should see:
```
[OK] Build successful
```

### After Flash
You should see:
```
[OK] Flash successful
```

Device should reboot and appear as USB drive.

---

## 🆘 If Something Goes Wrong

### Docker Not Found
```powershell
# Windows PowerShell
docker --version

# If not found, install Docker Desktop from:
# https://www.docker.com/products/docker-desktop
```

### Device Not Found During Flash
1. Check USB cable is connected
2. Check Device Manager (Windows) or `ls /dev/tty*` (Linux/Mac)
3. Try different USB port

### Build Fails
```powershell
# Windows PowerShell
docker system prune -a
.\build.ps1 build

# Linux/Mac
docker system prune -a
./build.sh build
```

### Permission Denied (Linux)
```bash
sudo usermod -aG docker $USER
# Log out and log back in
```

---

## 📚 Need Help?

Read these files in the repository:
1. **QUICK_START.md** - 5-minute overview
2. **SETUP_GUIDE.md** - Complete guide
3. **README.md** - Project overview

---

## 🎯 One-Command Build + Flash

### Windows PowerShell
```powershell
.\build.ps1 full
```

### Windows Command Prompt
```cmd
build.bat full
```

### Linux/Mac
```bash
./build.sh full
```

This builds AND flashes in one command!

---

## 📊 Build Times

- First build: ~10 minutes (downloads Docker image)
- Next builds: ~2 minutes
- Flash: ~1 minute

---

**That's all! Just copy and paste the commands above.** 🚀

---

**Questions?** Read SETUP_GUIDE.md in the repository.

