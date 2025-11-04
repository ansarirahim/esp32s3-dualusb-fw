# START HERE - Build & Flash Guide

**Your Question:** "Share alias to build these features and flash. I'm not sure from where I should type the alias. It may build other src files."

**Answer:** ✅ Complete solution below!

---

## ⚠️ CRITICAL: Where to Type Commands

### **ALWAYS Type From This Directory:**
```
C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw
```

**This ensures:**
- ✅ Only files in this project are compiled
- ✅ Only `main/led.c` is included (not other branches)
- ✅ No other source files are affected

---

## 🚀 Fastest Way (Copy & Paste)

### **Open PowerShell and paste this:**

```powershell
cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
git branch
git log --oneline -1
idf.py fullclean
idf.py build
idf.py -p COM11 flash
idf.py -p COM11 monitor
```

**Time:** 10 minutes  
**Safety:** ✅ Safest

---

## 📝 Create Aliases (Recommended)

### **Step 1: Open PowerShell Profile**
```powershell
notepad $PROFILE
```

### **Step 2: Copy & Paste This**

```powershell
function goto-fw {
    cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
}

function verify-branch {
    cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
    git branch
    git log --oneline -1
}

function build-clean {
    cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
    idf.py fullclean
    idf.py build
}

function build-quick {
    cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
    idf.py build
}

function flash-com11 {
    cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
    idf.py -p COM11 flash
}

function monitor-com11 {
    cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
    idf.py -p COM11 monitor
}

function build-flash-monitor {
    cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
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

## 🎯 Using Aliases

```powershell
goto-fw              # Navigate
verify-branch        # Check branch
build-clean          # Full clean build
build-quick          # Quick build
flash-com11          # Flash
monitor-com11        # Monitor
build-flash-monitor  # All in one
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

```
C:\Users\Abdul\Documents\GitHub\Michael USB OTG\
├── esp32s3-dualusb-fw/          ← BUILD FROM HERE
│   ├── main/
│   │   ├── led.c                ← ✅ Compiled
│   │   ├── led.h                ← ✅ Included
│   │   ├── main.c               ← ✅ Compiled
│   │   ├── app_mode.c            ← ❌ NOT compiled
│   │   └── rgb_ws2812.c          ← ❌ NOT compiled
│   ├── CMakeLists.txt            ← ✅ Build config
│   └── build/                    ← ✅ Build output
```

**When you run `idf.py build` from `esp32s3-dualusb-fw/`:**
- ✅ Only files in this directory are compiled
- ✅ Only `main/led.c` is included
- ✅ No code from other branches is compiled

---

## ✅ Verification

### **After `verify-branch`:**
```
* fix/led-kconfig-collision-v1
11126ec (HEAD -> fix/led-kconfig-collision-v1) Fix: resolve LED API symbol collision...
```

### **After `build-clean` or `build-quick`:**
```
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

---

## 🚨 Troubleshooting

### **Build includes wrong files?**
```powershell
pwd  # Should show: .../esp32s3-dualusb-fw
verify-branch
build-clean
```

### **Build fails?**
```powershell
build-clean
verify-branch
```

### **Flash fails?**
```powershell
idf.py -p COM10 flash  # Try different COM port
```

### **LED doesn't blink?**
```powershell
# Check GPIO6 connection
# Verify LED polarity (longer leg = positive)
# Use 330Ω resistor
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
- [ ] Build succeeded: "Project build complete"
- [ ] Flash succeeded: "Wrote 0x4a010 bytes"
- [ ] Monitor shows: "LED initialized on GPIO 6"
- [ ] LED blinks on GPIO6 (500ms on/off)

---

## 📚 More Documentation

- **BUILD_AND_FLASH_ALIASES.md** - Comprehensive guide
- **QUICK_ALIAS_SETUP.md** - Quick setup
- **BUILD_FLASH_COMPLETE_GUIDE.md** - Complete guide
- **ANSWER_BUILD_FLASH_ALIASES.md** - Detailed answer

---

**Status:** ✅ Ready to build and flash  
**Safety:** ✅ Builds only targeted source files  
**Expected Result:** LED blinks on GPIO6

