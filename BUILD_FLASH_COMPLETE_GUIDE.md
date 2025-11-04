# Complete Build & Flash Guide - Step by Step

**Branch:** `fix/led-kconfig-collision-v1`  
**Status:** ✅ Ready to build and flash

---

## ⚠️ CRITICAL: Where to Type Commands

### **ALWAYS Type From This Directory:**
```
C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw
```

**NOT from:**
- ❌ `C:\Users\Abdul\Documents\GitHub\Michael USB OTG` (parent)
- ❌ `C:\` (root)
- ❌ Any other directory

**Why?** The build system must be in the project root to compile only the targeted source files.

---

## 🚀 Method 1: Direct Commands (No Aliases)

### **Fastest Way - Copy & Paste**

**Open PowerShell and paste these commands:**

```powershell
# Navigate to project
cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"

# Verify correct branch
git branch
git log --oneline -1

# Full clean build
idf.py fullclean
idf.py build

# Flash to board
idf.py -p COM11 flash

# Monitor serial output
idf.py -p COM11 monitor
```

**Time:** 10 minutes  
**Difficulty:** Easy  
**Safety:** ✅ Safest

---

## 🎯 Method 2: Create Aliases (Recommended)

### **Step 1: Open PowerShell Profile**

```powershell
notepad $PROFILE
```

### **Step 2: Paste This Block**

```powershell
# Navigate to firmware project
function goto-fw {
    cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
}

# Full clean build
function build-clean {
    cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
    idf.py fullclean
    idf.py build
}

# Quick build
function build-quick {
    cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
    idf.py build
}

# Flash to COM11
function flash-com11 {
    cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
    idf.py -p COM11 flash
}

# Monitor COM11
function monitor-com11 {
    cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
    idf.py -p COM11 monitor
}

# All in one
function build-flash-monitor {
    cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
    idf.py fullclean
    idf.py build
    idf.py -p COM11 flash
    idf.py -p COM11 monitor
}

# Verify branch
function verify-branch {
    cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
    git branch
    git log --oneline -1
}
```

### **Step 3: Save & Reload**
- Press `Ctrl+S`
- Close Notepad
- Close PowerShell and reopen

---

## 📋 Using Aliases

### **After Setup, Use These:**

```powershell
# Navigate
goto-fw

# Verify branch
verify-branch

# Build (full clean)
build-clean

# Build (quick)
build-quick

# Flash
flash-com11

# Monitor
monitor-com11

# All in one
build-flash-monitor
```

---

## ✅ Step-by-Step Workflow

### **First Time (Safest)**

```powershell
# 1. Navigate
goto-fw

# 2. Verify correct branch
verify-branch
# Expected: fix/led-kconfig-collision-v1
# Expected: 11126ec

# 3. Full clean build
build-clean
# Expected: Project build complete. [0 errors, 4 warnings]

# 4. Flash
flash-com11
# Expected: Wrote 0x4a010 bytes...

# 5. Monitor
monitor-com11
# Expected: LED initialized on GPIO 6
```

### **Subsequent Builds (Faster)**

```powershell
goto-fw
build-quick
flash-com11
monitor-com11
```

### **One Command (Fastest)**

```powershell
build-flash-monitor
```

---

## 🔍 Verification at Each Step

### **After `verify-branch`:**
```
* fix/led-kconfig-collision-v1
  clean-master
  feat/host-mode-boot1
  ...

11126ec (HEAD -> fix/led-kconfig-collision-v1) Fix: resolve LED API symbol collision...
```

### **After `build-clean` or `build-quick`:**
```
[100%] Linking CXX executable esp32s3_dualusb_fw.elf
[100%] Built target esp32s3_dualusb_fw.elf
Project build complete. [0 errors, 4 warnings]
```

### **After `flash-com11`:**
```
Wrote 0x4a010 bytes (302608 compressed) to address 0x10000 in 5.2 seconds
```

### **After `monitor-com11`:**
```
I (123) app: ESP32-S3 Dual USB FW boot - vPT-A4.2
I (456) led_status: LED initialized on GPIO 6
I (789) app: Application mode: DEVICE
```

---

## 🚨 Troubleshooting

### **Build Error: "multiple definition of 'led_init'"**

```powershell
# Full clean rebuild
build-clean

# If still fails, verify branch
verify-branch
```

### **Build Error: "undefined reference to CONFIG_APP_LED_GPIO"**

```powershell
# Check Kconfig.projbuild exists
dir main\Kconfig.projbuild

# Full clean rebuild
build-clean
```

### **Flash Error: "Failed to connect"**

```powershell
# Check COM port (try different numbers)
idf.py -p COM10 flash
idf.py -p COM12 flash

# Or modify alias to use correct COM port
```

### **Monitor Shows No Output**

```powershell
# Try different baud rate
idf.py -p COM11 monitor --baud 115200
```

### **LED Doesn't Blink**

```powershell
# Check GPIO6 connection
# Verify LED polarity (longer leg = positive)
# Use 330Ω resistor

# Check serial output for errors
monitor-com11
```

---

## 📊 Build System Explanation

### **Why Commands Must Be From Project Directory**

```
C:\Users\Abdul\Documents\GitHub\Michael USB OTG\
├── esp32s3-dualusb-fw/          ← BUILD FROM HERE
│   ├── main/
│   │   ├── led.c                ← Compiled
│   │   ├── led.h                ← Included
│   │   ├── main.c               ← Compiled
│   │   └── CMakeLists.txt        ← Build config
│   ├── CMakeLists.txt            ← Root build config
│   ├── sdkconfig.defaults        ← Config
│   └── build/                    ← Build output
│
└── (other directories)           ← NOT compiled
```

**When you run `idf.py build` from `esp32s3-dualusb-fw/`:**
- ✅ Only files in this directory are compiled
- ✅ Only `main/led.c` is included
- ✅ Only `main/CMakeLists.txt` is used
- ✅ No other source files are affected

---

## 📝 Files Being Compiled

### **New Files (Created for this branch):**
- ✅ `main/led.c` - LED status implementation
- ✅ `main/led.h` - LED status header
- ✅ `main/Kconfig.projbuild` - Kconfig definitions

### **Modified Files:**
- ✅ `main/main.c` - Added LED initialization
- ✅ `main/CMakeLists.txt` - Added led.c to build
- ✅ `sdkconfig.defaults` - Added CONFIG_* values

### **NOT Compiled (Other branches):**
- ❌ `main/app_mode.c` (feat/host-mode-boot1)
- ❌ `main/rgb_ws2812.c` (feat/rgb-gpio38-optional)
- ❌ Other feature files

---

## ✅ Success Checklist

- [ ] Navigated to: `esp32s3-dualusb-fw`
- [ ] Verified branch: `fix/led-kconfig-collision-v1`
- [ ] Verified commit: `11126ec`
- [ ] Build succeeded: "Project build complete"
- [ ] Flash succeeded: "Wrote 0x4a010 bytes"
- [ ] Monitor shows: "LED initialized on GPIO 6"
- [ ] LED blinks on GPIO6 (500ms on/off)
- [ ] No error messages in serial output

---

## 📍 Key Information

| Item | Value |
|------|-------|
| **Project Directory** | `C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw` |
| **Branch** | `fix/led-kconfig-collision-v1` |
| **Commit** | `11126ec` |
| **GPIO** | GPIO6 |
| **COM Port** | COM11 |
| **Build Time** | 3-5 minutes |
| **Flash Time** | 1 minute |
| **Total Time** | 10 minutes |

---

## 🎯 Quick Reference

```powershell
# Navigate
cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"

# Build
idf.py fullclean
idf.py build

# Flash
idf.py -p COM11 flash

# Monitor
idf.py -p COM11 monitor
```

---

**Status:** ✅ Ready to build and flash  
**Safety:** ✅ Builds only targeted source files  
**Expected Result:** LED blinks on GPIO6

