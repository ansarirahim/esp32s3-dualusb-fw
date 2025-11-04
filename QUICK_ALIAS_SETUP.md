# Quick Alias Setup - Copy & Paste Ready

**Status:** ✅ Ready to use

---

## 🚀 Fastest Way to Build & Flash

### **Option 1: No Aliases (Direct Commands)**

**Copy & paste these commands one by one:**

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

**Time:** 5-10 minutes  
**Difficulty:** Easy  
**Safety:** ✅ Safest option

---

## 📝 Option 2: Create PowerShell Aliases (Recommended)

### **Step 1: Open PowerShell Profile**

```powershell
notepad $PROFILE
```

### **Step 2: Copy & Paste This Entire Block**

```powershell
# ============================================
# ESP32-S3 Firmware Build & Flash Aliases
# ============================================

# Navigate to firmware project
function goto-fw {
    cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
    Write-Host "✅ Navigated to firmware project" -ForegroundColor Green
}

# Full clean build (safest)
function build-clean {
    cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
    Write-Host "🔨 Starting full clean build..." -ForegroundColor Cyan
    idf.py fullclean
    idf.py build
    Write-Host "✅ Build complete!" -ForegroundColor Green
}

# Quick build (faster, incremental)
function build-quick {
    cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
    Write-Host "🔨 Starting quick build..." -ForegroundColor Cyan
    idf.py build
    Write-Host "✅ Build complete!" -ForegroundColor Green
}

# Flash to COM11
function flash-com11 {
    cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
    Write-Host "📤 Flashing to COM11..." -ForegroundColor Cyan
    idf.py -p COM11 flash
    Write-Host "✅ Flash complete!" -ForegroundColor Green
}

# Monitor COM11
function monitor-com11 {
    cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
    Write-Host "📊 Starting serial monitor on COM11..." -ForegroundColor Cyan
    idf.py -p COM11 monitor
}

# All in one: clean build + flash + monitor
function build-flash-monitor {
    cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
    Write-Host "🚀 Starting full workflow..." -ForegroundColor Green
    Write-Host "Step 1: Full clean build" -ForegroundColor Cyan
    idf.py fullclean
    idf.py build
    Write-Host "✅ Build complete!" -ForegroundColor Green
    Write-Host "Step 2: Flashing to COM11" -ForegroundColor Cyan
    idf.py -p COM11 flash
    Write-Host "✅ Flash complete!" -ForegroundColor Green
    Write-Host "Step 3: Starting monitor" -ForegroundColor Cyan
    idf.py -p COM11 monitor
}

# Verify branch and commit
function verify-branch {
    cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
    Write-Host "📋 Current Branch:" -ForegroundColor Cyan
    git branch
    Write-Host "`n📋 Current Commit:" -ForegroundColor Cyan
    git log --oneline -1
    Write-Host "`n📋 Working Tree Status:" -ForegroundColor Cyan
    git status
}

# ============================================
# End of aliases
# ============================================
```

### **Step 3: Save and Close**
- Press `Ctrl+S` to save
- Close Notepad

### **Step 4: Reload PowerShell**
```powershell
# Close PowerShell and reopen, OR run:
. $PROFILE
```

---

## 🎯 Using the Aliases

### **After Setup, Use These Commands:**

```powershell
# Navigate to project
goto-fw

# Verify correct branch
verify-branch

# Full clean build (safest)
build-clean

# Quick build (faster)
build-quick

# Flash to board
flash-com11

# Monitor serial output
monitor-com11

# All in one: build + flash + monitor
build-flash-monitor
```

---

## 📊 Recommended Workflow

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

## ✅ Verification

### **After Each Step, Look For:**

**After `build-clean` or `build-quick`:**
```
Project build complete. [0 errors, 4 warnings]
```

**After `flash-com11`:**
```
Wrote 0x4a010 bytes (302608 compressed) to address 0x10000 in 5.2 seconds
```

**After `monitor-com11`:**
```
I (456) led_status: LED initialized on GPIO 6
```

---

## 🚨 Troubleshooting

### **Aliases not working?**

**Solution 1: Reload profile**
```powershell
. $PROFILE
```

**Solution 2: Check profile location**
```powershell
echo $PROFILE
```

**Solution 3: Verify aliases loaded**
```powershell
Get-Alias | grep build
```

### **Build fails?**

```powershell
# Full clean rebuild
build-clean

# If still fails, verify branch
verify-branch
```

### **Flash fails?**

```powershell
# Check COM port
# Try: idf.py -p COM10 flash (or COM12, etc.)

# Or modify alias:
# Change: idf.py -p COM11 flash
# To: idf.py -p COM10 flash (if COM10 is correct)
```

---

## 📝 Alias Reference

| Alias | What It Does | Time |
|-------|-------------|------|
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

## ✅ Quick Checklist

- [ ] Opened PowerShell profile: `notepad $PROFILE`
- [ ] Copied alias block into profile
- [ ] Saved profile
- [ ] Reloaded PowerShell: `. $PROFILE`
- [ ] Tested alias: `goto-fw`
- [ ] Verified branch: `verify-branch`
- [ ] Built: `build-clean`
- [ ] Flashed: `flash-com11`
- [ ] Monitored: `monitor-com11`
- [ ] LED blinks on GPIO6 ✅

---

**Status:** ✅ Ready to use  
**Setup Time:** 5 minutes  
**Build Time:** 3-5 minutes  
**Flash Time:** 1 minute  
**Total Time:** 10 minutes

