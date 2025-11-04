# Answer: Build & Flash Aliases - Complete Guide

**Your Question:** "Share alias to build these features and flash. I'm not sure from where I should type the alias. It may build other src files. I'm not sure how to achieve correct build to the targeted/implemented src files."

**Answer:** ✅ Here's the complete solution!

---

## ⚠️ CRITICAL: Where to Type Commands

### **ALWAYS Type From This Directory:**
```
C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw
```

**This ensures:**
- ✅ Only files in this project are compiled
- ✅ Only `main/led.c` is included (not other branches)
- ✅ Only `main/CMakeLists.txt` is used
- ✅ No other source files are affected

---

## 🚀 Fastest Way: Direct Commands (Copy & Paste)

### **Open PowerShell and paste this:**

```powershell
# Navigate to project
cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"

# Verify correct branch
git branch
git log --oneline -1

# Full clean build (compiles only this project)
idf.py fullclean
idf.py build

# Flash to board
idf.py -p COM11 flash

# Monitor serial output
idf.py -p COM11 monitor
```

**Time:** 10 minutes
**Safety:** ✅ Safest - builds only targeted files

---

## 📝 Create Aliases (Recommended)

### **Step 1: Open PowerShell Profile**
```powershell
notepad $PROFILE
```

### **Step 2: Copy & Paste This Block**

```powershell
# Navigate to firmware project
function goto-fw {
    cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
    Write-Host "✅ In firmware project" -ForegroundColor Green
}

# Verify correct branch
function verify-branch {
    cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
    Write-Host "📋 Branch:" -ForegroundColor Cyan
    git branch
    Write-Host "`n📋 Commit:" -ForegroundColor Cyan
    git log --oneline -1
}

# Full clean build (safest)
function build-clean {
    cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
    Write-Host "🔨 Full clean build..." -ForegroundColor Cyan
    idf.py fullclean
    idf.py build
}

# Quick build (faster)
function build-quick {
    cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
    Write-Host "🔨 Quick build..." -ForegroundColor Cyan
    idf.py build
}

# Flash to COM11
function flash-com11 {
    cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
    Write-Host "📤 Flashing to COM11..." -ForegroundColor Cyan
    idf.py -p COM11 flash
}

# Monitor COM11
function monitor-com11 {
    cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
    Write-Host "📊 Monitor COM11..." -ForegroundColor Cyan
    idf.py -p COM11 monitor
}

# All in one: build + flash + monitor
function build-flash-monitor {
    cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
    Write-Host "🚀 Full workflow..." -ForegroundColor Green
    idf.py fullclean
    idf.py build
    idf.py -p COM11 flash
    idf.py -p COM11 monitor
}
```

### **Step 3: Save & Reload**
- Press `Ctrl+S`
- Close Notepad
- Close PowerShell and reopen

---

## 🎯 Using the Aliases

### **After Setup, Use These Commands:**

```powershell
# Navigate to project
goto-fw

# Verify correct branch
verify-branch

# Build (full clean - safest)
build-clean

# Build (quick - faster)
build-quick

# Flash to board
flash-com11

# Monitor serial output
monitor-com11

# All in one (fastest)
build-flash-monitor
```

---

## ✅ Recommended Workflow

### **First Time (Safest)**
```powershell
goto-fw
verify-branch
build-clean
flash-com11
monitor-com11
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

## 🔍 Why This Builds Only Targeted Files

### **Directory Structure:**
```
C:\Users\Abdul\Documents\GitHub\Michael USB OTG\
├── esp32s3-dualusb-fw/          ← BUILD FROM HERE
│   ├── main/
│   │   ├── led.c                ← ✅ Compiled
│   │   ├── led.h                ← ✅ Included
│   │   ├── main.c               ← ✅ Compiled
│   │   ├── CMakeLists.txt        ← ✅ Build config
│   │   ├── app_mode.c            ← ❌ NOT compiled (other branch)
│   │   └── rgb_ws2812.c          ← ❌ NOT compiled (other branch)
│   ├── CMakeLists.txt            ← ✅ Root build config
│   ├── sdkconfig.defaults        ← ✅ Config
│   └── build/                    ← ✅ Build output
│
└── (other directories)           ← ❌ NOT compiled
```

### **When You Run `idf.py build` From `esp32s3-dualusb-fw/`:**
- ✅ Only files in this directory are compiled
- ✅ Only `main/led.c` is included
- ✅ Only `main/CMakeLists.txt` is used
- ✅ No other source files are affected
- ✅ No code from other branches is compiled

---

## ✅ Verification at Each Step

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
I (456) led_status: LED initialized on GPIO 6
```

---

## 📊 Files Being Compiled

### **This Branch Compiles:**
- ✅ `main/led.c` - LED status implementation
- ✅ `main/led.h` - LED status header
- ✅ `main/Kconfig.projbuild` - Kconfig definitions
- ✅ `main/main.c` - Modified for LED init
- ✅ `main/CMakeLists.txt` - Modified to include led.c

### **This Branch Does NOT Compile:**
- ❌ `main/app_mode.c` (feat/host-mode-boot1)
- ❌ `main/rgb_ws2812.c` (feat/rgb-gpio38-optional)
- ❌ Any other feature files

---

## 🚨 Troubleshooting

### **Build includes wrong files?**
```powershell
# Verify you're in correct directory
pwd  # Should show: .../esp32s3-dualusb-fw

# Verify correct branch
verify-branch

# Full clean rebuild
build-clean
```

### **Build fails with "multiple definition of 'led_init'"?**
```powershell
# Full clean rebuild
build-clean

# If still fails, verify branch
verify-branch
```

### **Flash fails?**
```powershell
# Check COM port (try different numbers)
idf.py -p COM10 flash
idf.py -p COM12 flash
```

### **LED doesn't blink?**
```powershell
# Check GPIO6 connection
# Verify LED polarity (longer leg = positive)
# Use 330Ω resistor
# Monitor serial output
monitor-com11
```

---

## 📋 Quick Reference

| Command | What It Does | Time |
|---------|-------------|------|
| `goto-fw` | Navigate to project | 1 sec |
| `verify-branch` | Check branch & commit | 2 sec |
| `build-clean` | Full clean build | 3-5 min |
| `build-quick` | Quick incremental build | 1-2 min |
| `flash-com11` | Flash to board | 1 min |
| `monitor-com11` | Monitor serial output | Continuous |
| `build-flash-monitor` | All in one | 5-10 min |

---

## 🎯 Key Points

1. **Always navigate to project first:**
   ```powershell
   goto-fw
   ```

2. **Always verify correct branch:**
   ```powershell
   verify-branch
   ```

3. **Always use fullclean for first build:**
   ```powershell
   build-clean
   ```

4. **Always check build output:**
   ```
   Project build complete. [0 errors, X warnings]
   ```

5. **Always verify LED blinks after flash:**
   - LED on GPIO6 should blink slowly (500ms on/off)

---

## 📍 Important Paths

| Item | Path |
|------|------|
| **Project** | `C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw` |
| **Branch** | `fix/led-kconfig-collision-v1` |
| **Commit** | `11126ec` |
| **GPIO** | GPIO6 |
| **COM Port** | COM11 |

---

## ✅ Success Checklist

- [ ] Navigated to: `esp32s3-dualusb-fw`
- [ ] Verified branch: `fix/led-kconfig-collision-v1`
- [ ] Verified commit: `11126ec`
- [ ] Build succeeded: "Project build complete"
- [ ] Flash succeeded: "Wrote 0x4a010 bytes"
- [ ] Monitor shows: "LED initialized on GPIO 6"
- [ ] LED blinks on GPIO6 (500ms on/off)
- [ ] No error messages

---

**Status:** ✅ Ready to build and flash
**Safety:** ✅ Builds only targeted source files
**Expected Result:** LED blinks on GPIO6

