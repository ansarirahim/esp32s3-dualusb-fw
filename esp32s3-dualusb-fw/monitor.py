#!/usr/bin/env python3
"""Simple serial monitor for ESP32-S3"""

import serial
import sys
import time

def main():
    port = sys.argv[1] if len(sys.argv) > 1 else "COM11"
    baudrate = 115200
    
    try:
        ser = serial.Serial(port, baudrate, timeout=1)
        print(f"Connected to {port} at {baudrate} baud")
        print("Press Ctrl+C to exit\n")
        
        # Reset the device
        ser.dtr = False
        ser.rts = False
        time.sleep(0.1)
        ser.dtr = True
        time.sleep(0.5)
        
        # Read output
        while True:
            if ser.in_waiting:
                data = ser.read(ser.in_waiting)
                sys.stdout.buffer.write(data)
                sys.stdout.flush()
            time.sleep(0.01)
    except KeyboardInterrupt:
        print("\n\nMonitor stopped")
    except Exception as e:
        print(f"Error: {e}")
    finally:
        if 'ser' in locals():
            ser.close()

if __name__ == "__main__":
    main()

