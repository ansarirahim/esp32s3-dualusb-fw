# Build & Flash Aliases - Safe Commands for Feature Branches

**Branch:** `fix/led-kconfig-collision-v1`  
**Status:** ✅ Ready to build and flash

---

## ⚠️ IMPORTANT: Where to Type Commands

### **ALWAYS Type Commands From Here:**
```
C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw
```

**NOT from:**
- ❌ `C:\Users\Abdul\Documents\GitHub\Michael USB OTG` (parent directory)
- ❌ Any other directory

**Why?** The build system must be in the project root directory to compile only the targeted source files.

---

## 🚀 Quick Build & Flash (Recommended)

### **Option 1: Full Clean Build + Flash (Safest)**

```bash
# Step 1: Navigate to project
cd C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw

# Step 2: Full clean build
idf.py fullclean
idf.py build

# Step 3: Flash
idf.py -p COM11 flash

# Step 4: Monitor
idf.py -p COM11 monitor
```

**Why this is safe:**
- ✅ Removes all old build artifacts
- ✅ Rebuilds only files in this project
- ✅ Ensures no stale code from other branches
- ✅ Compiles only the targeted source files

---

### **Option 2: Quick Rebuild (Faster)**

```bash
# Step 1: Navigate to project
cd C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw

# Step 2: Quick build (incremental)
idf.py build

# Step 3: Flash
idf.py -p COM11 flash

# Step 4: Monitor
idf.py -p COM11 monitor
```

**When to use:**
- ✅ After small code changes
- ✅ When you know build is clean
- ✅ For faster iteration

**When NOT to use:**
- ❌ First time building a branch
- ❌ After switching branches
- ❌ If you see build errors

---

## 📝 PowerShell Aliases (Optional)

### **Create Aliases in PowerShell Profile**

**Step 1: Open PowerShell Profile**
```powershell
# Open your PowerShell profile
notepad $PROFILE
```

**Step 2: Add These Aliases**
```powershell
# Navigate to project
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

# Full workflow: clean build + flash + monitor
function build-flash-monitor {
    cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
    Write-Host "🔨 Starting full clean build..." -ForegroundColor Green
    idf.py fullclean
    idf.py build
    Write-Host "✅ Build complete. Flashing..." -ForegroundColor Green
    idf.py -p COM11 flash
    Write-Host "✅ Flash complete. Starting monitor..." -ForegroundColor Green
    idf.py -p COM11 monitor
}
```

**Step 3: Save and Reload**
```powershell
# Close and reopen PowerShell, or reload profile:
. $PROFILE
```

---

## 🎯 Using the Aliases

### **After Creating Aliases, Use Them Like This:**

```powershell
# Navigate to project
goto-fw

# Full clean build
build-clean

# Quick build
build-quick

# Flash
flash-com11

# Monitor
monitor-com11

# All in one: build + flash + monitor
build-flash-monitor
```

---

## ✅ Verify You're Building the Right Files

### **Check Current Branch**
```bash
cd C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw
git branch
```

**Expected Output:**
```
* fix/led-kconfig-collision-v1
  clean-master
  feat/host-mode-boot1
  feat/led-status-patterns
  feat/rgb-gpio38-optional
```

### **Check Current Commit**
```bash
git log --oneline -1
```

**Expected Output:**
```
11126ec (HEAD -> fix/led-kconfig-collision-v1) Fix: resolve LED API symbol collision...
```

### **Check Modified Files**
```bash
git status
```

**Expected Output:**
```
On branch fix/led-kconfig-collision-v1
nothing to commit, working tree clean
```

---

## 🔍 Verify Build Includes Correct Files

### **After Build, Check Build Log**
```bash
# View build output
cat build/build.ninja | grep "led.c"
```

**Expected Output:**
```
build obj/main/led.c.o: CXX_MODULE_OBJECT main/led.c
```

### **Check Compiled Objects**
```bash
# List compiled object files
dir build\obj\main\
```

**Expected Files:**
- ✅ `led.c.o` (LED status module)
- ✅ `main.c.o` (Main application)
- ✅ `CMakeLists.txt` (Build config)

---

## 📊 Build Output Verification

### **Successful Build Output Should Show:**

```
[100%] Linking CXX executable esp32s3_dualusb_fw.elf
[100%] Built target esp32s3_dualusb_fw.elf
Project build complete. [0 errors, 4 warnings]
```

### **Check for These Errors (Should NOT appear):**

- ❌ "multiple definition of 'led_init'"
- ❌ "undefined reference to CONFIG_APP_LED_GPIO"
- ❌ "implicit declaration of function"
- ❌ "error: conflicting types"

---

## 🚨 Troubleshooting Build Issues

### **Issue: Build includes files from other branches**

**Solution:**
```bash
# Full clean build
idf.py fullclean
idf.py build
```

### **Issue: "multiple definition of 'led_init'"**

**Solution:**
```bash
# Clean and rebuild
idf.py fullclean
idf.py build

# If still fails, check branch
git branch
git log --oneline -1
```

### **Issue: Build fails with "undefined reference"**

**Solution:**
```bash
# Verify you're in correct directory
pwd  # Should show: .../esp32s3-dualusb-fw

# Check CMakeLists.txt includes led.c
cat main/CMakeLists.txt | grep "led.c"

# Rebuild
idf.py fullclean
idf.py build
```

### **Issue: Flash fails**

**Solution:**
```bash
# Check COM port
idf.py -p COM11 flash

# If COM11 is wrong, find correct port
# On Windows, check Device Manager or:
# idf.py -p COM? flash  (try different COM numbers)
```

---

## 📋 Complete Workflow

### **Step-by-Step (Safest Method)**

```bash
# 1. Navigate to project
cd C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw

# 2. Verify correct branch
git branch
git log --oneline -1

# 3. Full clean build
idf.py fullclean
idf.py build

# 4. Verify build succeeded
# Look for: "Project build complete. [0 errors, X warnings]"

# 5. Flash to board
idf.py -p COM11 flash

# 6. Monitor serial output
idf.py -p COM11 monitor

# 7. Verify LED blinks on GPIO6
# Expected: "LED initialized on GPIO 6"
```

---

## 🎯 Key Points to Remember

1. **Always navigate to project directory first:**
   ```bash
   cd C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw
   ```

2. **Always verify correct branch:**
   ```bash
   git branch
   ```

3. **Always use fullclean for first build:**
   ```bash
   idf.py fullclean
   idf.py build
   ```

4. **Always check build output:**
   ```
   Project build complete. [0 errors, X warnings]
   ```

5. **Always verify LED blinks after flash:**
   - LED on GPIO6 should blink slowly (500ms on/off)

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

**If you run from parent directory:**
- ❌ Build system gets confused
- ❌ May compile wrong files
- ❌ May include old code from other branches

---

## ✅ Verification Checklist

- [ ] Navigated to: `esp32s3-dualusb-fw`
- [ ] Verified branch: `fix/led-kconfig-collision-v1`
- [ ] Verified commit: `11126ec`
- [ ] Ran: `idf.py fullclean`
- [ ] Ran: `idf.py build`
- [ ] Build succeeded: "Project build complete"
- [ ] Ran: `idf.py -p COM11 flash`
- [ ] Flash succeeded
- [ ] Ran: `idf.py -p COM11 monitor`
- [ ] LED blinks on GPIO6
- [ ] Serial shows: "LED initialized on GPIO 6"

---

**Status:** ✅ Ready to build and flash  
**Safe Location:** `C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw`  
**Branch:** `fix/led-kconfig-collision-v1`  
**Expected Result:** LED blinks on GPIO6

