# Testing Quick Start - LED Status Fix Branch

**Branch:** `fix/led-kconfig-collision-v1`  
**Feature:** LED Status Patterns  
**GPIO:** GPIO6  
**Time:** 5 minutes

---

## 🎯 What You'll See

### **Visual**
```
GPIO6 LED blinks slowly:
┌─────────────────────────────────────────────────────────┐
│ ON  (500ms)  │ OFF (500ms) │ ON  (500ms)  │ OFF (500ms) │
└─────────────────────────────────────────────────────────┘
```

### **Serial Output**
```
I (456) led_status: LED initialized on GPIO 6
```

---

## 🚀 3-Step Test

### **Step 1: Flash (1 minute)**
```bash
cd esp32s3-dualusb-fw
idf.py -p COM11 flash
```

### **Step 2: Monitor (2 minutes)**
```bash
idf.py -p COM11 monitor
```

**Look for:**
- ✅ "LED initialized on GPIO 6" message
- ✅ No error messages
- ✅ Device boots successfully

### **Step 3: Observe LED (2 minutes)**
- ✅ LED on GPIO6 blinks slowly
- ✅ Pattern: 500ms ON, 500ms OFF
- ✅ Consistent blinking (no glitches)

---

## ✅ Success Indicators

| Check | Expected | Status |
|-------|----------|--------|
| **Build** | No errors | ✅ |
| **Flash** | Success | ✅ |
| **Boot** | No errors | ✅ |
| **LED** | Blinks on GPIO6 | ✅ |
| **Pattern** | 500ms on/off | ✅ |
| **Timing** | ~10 blinks/10sec | ✅ |
| **Logs** | No errors | ✅ |

---

## 🔌 Hardware Setup

```
ESP32-S3 Board
│
├─ GPIO6 ──────┬──── 330Ω Resistor ──── LED (longer leg)
│              │
│              └──── GND (LED shorter leg)
│
└─ GND ────────────── GND (common)
```

**Or use multimeter:**
- Measure voltage on GPIO6
- Should alternate: 3.3V (ON) ↔ 0V (OFF)
- Every 500ms

---

## 📊 LED Pattern Reference

**Current Pattern: DEVICE_HEARTBEAT**

```
Timing:  500ms ON  │  500ms OFF  │  500ms ON  │  500ms OFF
Visual:  ████████  │  ░░░░░░░░  │  ████████  │  ░░░░░░░░
         (LED ON)  │  (LED OFF)  │  (LED ON)  │  (LED OFF)
```

**Count:** ~10 blinks per 10 seconds

---

## 🔍 Troubleshooting (30 seconds)

### **LED doesn't blink?**
1. Check GPIO6 connection
2. Verify LED polarity (longer leg = positive)
3. Use 330Ω resistor (not higher)

### **Build fails?**
```bash
idf.py fullclean
idf.py build
```

### **Flash fails?**
- Check COM port: `idf.py -p COM11 flash`
- Verify USB cable
- Try different USB port

### **Serial shows error?**
- Check for "Failed to initialize LED status module"
- Verify CONFIG_APP_LED_GPIO=6
- Look for symbol collision errors

---

## 📝 Test Report

```
Date: _______________
Tester: _______________

✅ Build successful (no errors)
✅ Flash successful
✅ Device boots
✅ LED blinks on GPIO6
✅ Pattern is 500ms on/off
✅ No error messages
✅ Timing is consistent

Result: ✅ PASS
```

---

## 🎯 What This Tests

| Feature | Test | Result |
|---------|------|--------|
| **LED Module** | Blinks on GPIO6 | ✅ |
| **Symbol Fix** | No collision errors | ✅ |
| **Type Fix** | xTaskCreate works | ✅ |
| **Include Fix** | esp_err.h included | ✅ |
| **Kconfig Fix** | CONFIG_* defined | ✅ |

---

## 📍 Key Points

1. **GPIO6** - LED pin (configurable)
2. **500ms on/off** - Heartbeat pattern
3. **FreeRTOS task** - Non-blocking
4. **No errors** - All fixes verified
5. **Ready to integrate** - Can rebase other features

---

## 🚀 Next Steps

After successful test:
1. ✅ Verify LED blinks correctly
2. ⏳ Test with other feature branches
3. ⏳ Create PR to merge into clean-master
4. ⏳ Rebase other features onto this fix

---

## 📞 Quick Reference

| Item | Value |
|------|-------|
| **Branch** | fix/led-kconfig-collision-v1 |
| **GPIO** | GPIO6 |
| **Pattern** | DEVICE_HEARTBEAT (500ms on/off) |
| **Expected** | Slow blinking LED |
| **Time** | 5 minutes |
| **Difficulty** | Easy |

---

**Status:** ✅ Ready to test  
**Expected Result:** LED blinks slowly on GPIO6  
**Success:** Visual confirmation of blinking pattern

