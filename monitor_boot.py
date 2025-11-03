#!/usr/bin/env python3
"""
Monitor boot sequence on COM11 for 20 seconds
Capture output and verify banner
"""

import serial
import time
import sys

PORT = "COM11"
BAUD = 115200
TIMEOUT_SECONDS = 40

print("=" * 63)
print("PHASE 3: MONITORING BOOT SEQUENCE")
print("=" * 63)
print()
print(f"Port: {PORT}")
print(f"Baud: {BAUD}")
print(f"Timeout: {TIMEOUT_SECONDS} seconds")
print()

# Open serial port
try:
    ser = serial.Serial(PORT, BAUD, timeout=1)
    print(f"✅ Serial port opened: {PORT}")
except Exception as e:
    print(f"❌ Failed to open serial port: {e}")
    sys.exit(1)

print()
print("Monitoring boot sequence...")
print("-" * 63)
print()

output = ""
start_time = time.time()

# Read boot output
while (time.time() - start_time) < TIMEOUT_SECONDS:
    try:
        if ser.in_waiting > 0:
            char = ser.read(1).decode('utf-8', errors='ignore')
            output += char
            print(char, end='', flush=True)
    except Exception as e:
        pass
    time.sleep(0.01)

print()
print()
print("-" * 63)
print()

# Close port
ser.close()

# Verify banner
print("Verifying banner...")
print()

checks = [
    ("vPT-A4.2", "vPT-A4.2"),
    ("ESP32-S3", "ESP32-S3"),
    ("APP:", "APP:"),
    ("TinyUSB", "TinyUSB")
]

all_found = True
for name, pattern in checks:
    if pattern in output:
        print(f"✅ Found: {name}")
    else:
        print(f"❌ Missing: {name}")
        all_found = False

print()

# Save output
with open("phase3_boot_output.txt", "w") as f:
    f.write(output)
print("Boot output saved to: phase3_boot_output.txt")
print()

# Check if all required strings found
if all_found:
    print("✅ All banner checks passed!")
    print()
    print("=" * 63)
    print("READY FOR NONCE CHALLENGE")
    print("=" * 63)
    print()
    print("Next step: Send TOKEN:662788045FFA via UART console")
    print()
else:
    print("⚠️  Some banner checks failed")

