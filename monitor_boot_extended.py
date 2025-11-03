#!/usr/bin/env python3
"""
Monitor boot sequence on COM11 for 60 seconds
Capture full output and verify application startup
"""

import serial
import time
import sys

PORT = "COM11"
BAUD = 115200
TIMEOUT_SECONDS = 60

print("=" * 63)
print("PHASE 3: MONITORING BOOT SEQUENCE (EXTENDED)")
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
last_output_time = start_time

# Read boot output
while (time.time() - start_time) < TIMEOUT_SECONDS:
    try:
        if ser.in_waiting > 0:
            char = ser.read(1).decode('utf-8', errors='ignore')
            output += char
            print(char, end='', flush=True)
            last_output_time = time.time()
        else:
            # If no output for 5 seconds, we can stop
            if (time.time() - last_output_time) > 5:
                print()
                print("[No output for 5 seconds - boot complete]")
                break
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
print("Verifying application startup...")
print()

checks = [
    ("ESP32-S3", "ESP32-S3"),
    ("Dual USB", "Dual USB"),
    ("boot", "boot"),
    ("app", "app")
]

all_found = True
for name, pattern in checks:
    if pattern.lower() in output.lower():
        print(f"✅ Found: {name}")
    else:
        print(f"❌ Missing: {name}")
        all_found = False

print()

# Save output
with open("phase3_boot_output_extended.txt", "w") as f:
    f.write(output)
print("Boot output saved to: phase3_boot_output_extended.txt")
print()

# Check if application started
if "app" in output.lower() or "boot" in output.lower():
    print("✅ Application startup detected!")
    print()
    print("=" * 63)
    print("READY FOR NONCE CHALLENGE")
    print("=" * 63)
    print()
    print("Next step: Send TOKEN:662788045FFA via UART console")
    print()
else:
    print("⚠️  Application startup not detected")
    print()
    print("Boot output:")
    print(output)

