#!/usr/bin/env python3
"""
Send nonce token to firmware and monitor for echo response
"""

import serial
import time
import sys

PORT = "COM11"
BAUD = 115200
NONCE = "662788045FFA"
TOKEN_MESSAGE = f"TOKEN:{NONCE}"
TIMEOUT_SECONDS = 10

print("=" * 63)
print("PHASE 3: NONCE CHALLENGE - SEND TOKEN")
print("=" * 63)
print()
print(f"Port: {PORT}")
print(f"Baud: {BAUD}")
print(f"Nonce: {NONCE}")
print(f"Token Message: {TOKEN_MESSAGE}")
print()

# Open serial port
try:
    ser = serial.Serial(PORT, BAUD, timeout=1)
    print(f"✅ Serial port opened: {PORT}")
except Exception as e:
    print(f"❌ Failed to open serial port: {e}")
    sys.exit(1)

print()
print("Sending token...")
print()

# Send token
try:
    ser.write((TOKEN_MESSAGE + "\n").encode())
    print(f"✅ Sent: {TOKEN_MESSAGE}")
except Exception as e:
    print(f"❌ Failed to send token: {e}")
    ser.close()
    sys.exit(1)

print()
print("Monitoring for echo response...")
print("-" * 63)
print()

output = ""
start_time = time.time()

# Read response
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

# Verify echo
print("Verifying token echo...")
print()

if NONCE in output:
    print(f"✅ Token echo detected: {NONCE}")
    print()
    print("=" * 63)
    print("✅ NONCE CHALLENGE SUCCESSFUL")
    print("=" * 63)
    print()
else:
    print(f"❌ Token echo NOT detected")
    print()
    print("Response received:")
    print(output)
    print()

# Save output
with open("phase3_nonce_response.txt", "w") as f:
    f.write(output)
print("Response saved to: phase3_nonce_response.txt")

