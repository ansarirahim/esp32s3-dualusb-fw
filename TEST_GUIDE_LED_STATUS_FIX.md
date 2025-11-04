# LED Status Patterns - Testing Guide

**Branch:** `fix/led-kconfig-collision-v1`  
**Binary:** `esp32s3_dualusb_fw.bin`  
**GPIO:** GPIO6 (LED pin)  
**Status:** ✅ Ready to flash and test

---

## 🎯 What This Branch Covers

### **Feature: LED Status Patterns Module**

This branch implements a **FreeRTOS-based LED status indicator system** that displays different patterns based on the device state:

- ✅ **LED Pattern Control** - 6 different LED patterns
- ✅ **FreeRTOS Task** - Non-blocking LED control
- ✅ **GPIO6 Support** - Configurable GPIO pin
- ✅ **Symbol Collision Fix** - Renamed API to avoid conflicts
- ✅ **Kconfig Integration** - Proper configuration system

---

## 📊 LED Patterns

| Pattern | Timing | Meaning | Use Case |
|---------|--------|---------|----------|
| **OFF** | Solid off | LED disabled | Initialization |
| **DEVICE_HEARTBEAT** | 500ms on, 500ms off | Device mode active | USB Device Mode |
| **HOST_IDLE** | 200ms on, 200ms off | Host mode idle | USB Host Mode (waiting) |
| **HOST_COPY** | 100ms on, 50ms off | Data transfer | USB Host Mode (copying) |
| **OK** | Solid on | Success | Operation complete |
| **ERROR** | 100ms on, 100ms off | Error state | Error condition |

---

## 🔧 How to Flash

### **Step 1: Build the Firmware**
```bash
cd esp32s3-dualusb-fw
idf.py build
```

### **Step 2: Flash to ESP32-S3**
```bash
idf.py -p COM11 flash
```

Or use the wrapper:
```bash
..\idf.ps1 -- -p COM11 flash
```

### **Step 3: Monitor Serial Output**
```bash
idf.py -p COM11 monitor
```

---

## ✅ Testing Procedure

### **Test 1: Boot and Initialization**

**Expected Behavior:**
1. Device boots
2. Serial output shows: `led_status: LED initialized on GPIO 6`
3. LED on GPIO6 starts **slow heartbeat** (500ms on, 500ms off)

**What to Look For:**
- ✅ LED blinks slowly (0.5 second on, 0.5 second off)
- ✅ No build errors or symbol collisions
- ✅ Serial log shows successful initialization

**Serial Output Example:**
```
I (123) app: ESP32-S3 Dual USB FW boot - vPT-A4.2
I (456) led_status: LED initialized on GPIO 6
I (789) app: Application mode: DEVICE
```

---

### **Test 2: LED Pattern Verification**

**Current Pattern (on this branch):**
- Device boots in **DEVICE mode** by default
- LED shows **DEVICE_HEARTBEAT** pattern (500ms on/off)

**What to Observe:**
1. **Visual:** LED blinks at regular 1-second intervals (0.5s on + 0.5s off)
2. **Timing:** Use a stopwatch or phone camera to verify timing
3. **Consistency:** Pattern should be consistent and not flicker

**Timing Verification:**
```
Count LED blinks for 10 seconds:
- Expected: ~10 blinks (1 blink = 1 second)
- Acceptable range: 9-11 blinks
```

---

### **Test 3: No Symbol Collisions**

**Verification:**
1. Check build output for errors:
   ```
   ✅ No "multiple definition of 'led_init'" error
   ✅ No "undefined reference to CONFIG_APP_LED_GPIO" error
   ✅ No implicit declaration warnings
   ```

2. Check serial output for initialization:
   ```
   ✅ "LED initialized on GPIO 6" message appears
   ✅ No error messages about LED initialization
   ```

---

### **Test 4: GPIO6 Functionality**

**Hardware Setup:**
- Connect an LED (with 330Ω resistor) to GPIO6 and GND
- Or use a multimeter to measure voltage on GPIO6

**Expected Voltage:**
- **LED ON:** ~3.3V
- **LED OFF:** ~0V

**Measurement Points:**
1. At boot: LED should start blinking
2. Pattern: 500ms high, 500ms low
3. Consistency: No glitches or unexpected behavior

---

### **Test 5: Serial Monitor Output**

**Expected Log Output:**
```
I (123) app: ESP32-S3 Dual USB FW boot - vPT-A4.2
I (456) led_status: LED initialized on GPIO 6
I (789) app: Application mode: DEVICE
I (1000) app: LED GPIO fixed to 6
I (1234) app: LED control initialized
I (1500) app: Filesystem initialized
I (2000) app: USB Device Mode initialized
```

**No Errors Should Appear:**
- ❌ No "Failed to initialize LED status module"
- ❌ No "undefined reference to CONFIG_APP_LED_GPIO"
- ❌ No "multiple definition of 'led_init'"

---

## 🔍 Troubleshooting

### **Issue: LED doesn't blink**

**Possible Causes:**
1. GPIO6 not connected properly
2. LED polarity reversed
3. Resistor value too high

**Solution:**
- Check GPIO6 voltage with multimeter
- Verify LED polarity (longer leg = positive)
- Use 330Ω resistor (not higher)

### **Issue: LED blinks too fast or too slow**

**Possible Causes:**
1. FreeRTOS tick rate misconfigured
2. Timing values changed

**Solution:**
- Check `sdkconfig.defaults`: `CONFIG_FREERTOS_HZ=1000`
- Verify timing in `led.c`: `[LED_PATTERN_DEVICE_HEARTBEAT] = {500, 500}`

### **Issue: Build fails with symbol collision**

**Possible Causes:**
1. Old build artifacts
2. Incomplete rebase

**Solution:**
```bash
idf.py fullclean
idf.py build
```

### **Issue: Serial output shows errors**

**Check for:**
1. "Failed to initialize LED status module" → GPIO conflict
2. "undefined reference to CONFIG_APP_LED_GPIO" → Kconfig issue
3. "multiple definition of 'led_init'" → Symbol collision

---

## 📋 Test Checklist

- [ ] **Build succeeds** - No errors or symbol collisions
- [ ] **Flash succeeds** - Binary flashed to ESP32-S3
- [ ] **Boot successful** - Device boots without errors
- [ ] **LED initializes** - Serial log shows "LED initialized on GPIO 6"
- [ ] **LED blinks** - Visual confirmation of blinking on GPIO6
- [ ] **Pattern correct** - 500ms on, 500ms off (heartbeat)
- [ ] **Timing accurate** - ~10 blinks per 10 seconds
- [ ] **No errors** - No error messages in serial output
- [ ] **Voltage correct** - GPIO6 shows 3.3V when on, 0V when off
- [ ] **Consistent** - Pattern doesn't flicker or glitch

---

## 🎯 Success Criteria

✅ **All of the following must be true:**

1. **Build:** No errors, no symbol collisions
2. **Flash:** Binary flashes successfully
3. **Boot:** Device boots without errors
4. **LED:** Blinks at GPIO6 with correct timing
5. **Pattern:** 500ms on, 500ms off (heartbeat)
6. **Logs:** No error messages in serial output
7. **Voltage:** GPIO6 shows correct voltage levels

---

## 📝 Test Report Template

```
Test Date: _______________
Tester: ___________________
Branch: fix/led-kconfig-collision-v1
Binary: esp32s3_dualusb_fw.bin

Build Status: ✅ / ❌
Flash Status: ✅ / ❌
Boot Status: ✅ / ❌
LED Blinks: ✅ / ❌
Pattern Correct: ✅ / ❌
Timing Accurate: ✅ / ❌
No Errors: ✅ / ❌

Overall Result: ✅ PASS / ❌ FAIL

Notes:
_________________________________
_________________________________
```

---

## 🚀 Next Steps After Testing

1. ✅ Verify LED status patterns work correctly
2. ⏳ Test with other feature branches (host-mode, RGB)
3. ⏳ Create PR to merge into clean-master
4. ⏳ Rebase feature branches onto this fix

---

**Status:** ✅ Ready for testing  
**GPIO:** GPIO6 (LED pin)  
**Pattern:** DEVICE_HEARTBEAT (500ms on/off)  
**Expected Result:** Slow blinking LED

