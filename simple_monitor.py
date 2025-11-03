#!/usr/bin/env python3
import serial
import sys
import time

port = "COM11"
baud = 115200
timeout = 30

try:
    ser = serial.Serial(port, baud, timeout=1)
    print(f"✅ Connected to {port} at {baud} baud")
    print("=" * 60)
    print("Monitoring boot output (30 seconds)...")
    print("=" * 60)
    
    start_time = time.time()
    while time.time() - start_time < timeout:
        try:
            line = ser.readline()
            if line:
                print(line.decode('utf-8', errors='ignore'), end='')
        except Exception as e:
            pass
    
    print("\n" + "=" * 60)
    print("Monitor timeout reached")
    ser.close()
    
except Exception as e:
    print(f"❌ Error: {e}")
    sys.exit(1)

