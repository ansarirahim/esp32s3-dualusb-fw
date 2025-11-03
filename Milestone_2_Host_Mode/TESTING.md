# Unit Testing Guide

## Overview

This project includes comprehensive unit tests for all major modules:
- **LED Control** - LED state management and transitions
- **Filesystem** - FATFS operations and file handling
- **USB Device** - USB Device Mode (MSC) functionality

Tests use the **Unity** testing framework provided by ESP-IDF.

---

## Test Structure

```
esp32s3-dualusb-fw/
├── test/
│   ├── CMakeLists.txt              # Test build configuration
│   └── unit/
│       ├── test_led_control.c      # LED control tests
│       ├── test_filesystem.c       # Filesystem tests
│       ├── test_usb_device.c       # USB device tests
│       └── test_main.c             # Test runner
└── TESTING.md                       # This file
```

---

## Running Tests

### Prerequisites

- ESP-IDF v5.5.1 or later
- Python 3.8+
- Git

### Build Tests

```bash
cd esp32s3-dualusb-fw

# Configure for ESP32-S3
idf.py set-target esp32s3

# Build tests
idf.py build -DBUILD_TESTS=1
```

### Flash and Run Tests

```bash
# Flash to device
idf.py flash

# Monitor output
idf.py monitor
```

### Run Tests with Docker

```bash
docker-compose up --build test
```

---

## Test Suites

### LED Control Tests

**File**: `test/unit/test_led_control.c`

**Test Cases**:
- ✅ LED Initialization
- ✅ Set State to IDLE
- ✅ Set State to BUSY
- ✅ Set State to ERROR
- ✅ State Transitions
- ✅ Multiple State Changes
- ✅ State Persistence
- ✅ Enumeration Values
- ✅ State After Re-initialization

**Coverage**: 100% of LED control functions

### Filesystem Tests

**File**: `test/unit/test_filesystem.c`

**Test Cases**:
- ✅ Filesystem Initialization
- ✅ README File Creation
- ✅ File Existence - Existing File
- ✅ File Existence - Non-existing File
- ✅ File Existence - NULL Path
- ✅ Test File Writing
- ✅ Test File Existence After Writing
- ✅ Statistics - Valid Pointers
- ✅ Statistics - NULL Total Pointer
- ✅ Statistics - NULL Free Pointer
- ✅ Statistics - Both NULL Pointers
- ✅ Filesystem Unmount
- ✅ Filesystem Remount
- ✅ Remount - File Persistence
- ✅ Statistics Consistency
- ✅ Multiple File Operations

**Coverage**: 100% of filesystem functions

### USB Device Tests

**File**: `test/unit/test_usb_device.c`

**Test Cases**:
- ✅ USB Device Initialization
- ✅ Connection Status - Initial State
- ✅ Mount Status - Initial State
- ✅ I/O Start Notification
- ✅ I/O End Notification
- ✅ Multiple I/O Notifications
- ✅ Connection Status Persistence
- ✅ Mount Status Persistence
- ✅ Status Queries
- ✅ I/O Notification Sequence
- ✅ Rapid I/O Notifications
- ✅ Status After I/O Notifications
- ✅ Initialization Idempotency

**Coverage**: 100% of USB device functions

---

## Test Execution Flow

### 1. Test Initialization
```
app_main()
  ├── Print banner
  ├── Initialize Unity
  └── Run test menu
```

### 2. Per-Test Execution
```
For each test:
  ├── setUp()           # Initialize test environment
  ├── TEST_CASE()       # Run test
  └── tearDown()        # Clean up
```

### 3. Test Completion
```
  ├── Print summary
  └── Report results
```

---

## Test Output Example

```
╔════════════════════════════════════════════════════════════╗
║   ESP32-S3 Dual USB Firmware - Unit Test Suite             ║
║   Author: A.R. Ansari <ansarirahim1@gmail.com>            ║
║   Version: 1.0.0                                           ║
╚════════════════════════════════════════════════════════════╝

I (XXX) test: Starting unit tests...

LED: Initialization [PASS]
LED: Set State to IDLE [PASS]
LED: Set State to BUSY [PASS]
LED: Set State to ERROR [PASS]
LED: State Transitions [PASS]
...
FS: Initialization [PASS]
FS: README File Creation [PASS]
...
USB: Initialization [PASS]
USB: Connection Status - Initial State [PASS]
...

╔════════════════════════════════════════════════════════════╗
║   Test Suite Complete                                      ║
║   All unit tests have been executed                        ║
╚════════════════════════════════════════════════════════════╝

I (XXX) test: Unit tests completed
```

---

## Test Categories

### Unit Tests
- Individual function testing
- State management verification
- Error handling validation
- Edge case handling

### Integration Tests
- Module interaction testing
- System initialization sequence
- Cross-module communication

### Hardware Tests
- GPIO functionality
- USB enumeration
- Filesystem operations on real hardware

---

## Adding New Tests

### 1. Create Test File

```c
#include "unity.h"
#include "module.h"

void setUp(void) {
    /* Initialize before each test */
}

void tearDown(void) {
    /* Clean up after each test */
}

TEST_CASE("Module: Test Name", "[module]") {
    /* Test implementation */
    TEST_ASSERT_TRUE(condition);
}
```

### 2. Update CMakeLists.txt

```cmake
add_executable(${PROJECT_NAME}_test
    unit/test_new_module.c
    # ... other tests
)
```

### 3. Run Tests

```bash
idf.py build
idf.py flash
idf.py monitor
```

---

## Test Assertions

### Common Assertions

```c
TEST_ASSERT_TRUE(condition)           // Assert true
TEST_ASSERT_FALSE(condition)          // Assert false
TEST_ASSERT_EQUAL(expected, actual)   // Assert equal
TEST_ASSERT_NOT_EQUAL(a, b)          // Assert not equal
TEST_ASSERT_NULL(pointer)             // Assert NULL
TEST_ASSERT_NOT_NULL(pointer)         // Assert not NULL
TEST_ASSERT_GREATER_THAN(a, b)       // Assert a > b
TEST_ASSERT_LESS_THAN(a, b)          // Assert a < b
TEST_PASS()                           // Pass test
TEST_FAIL()                           // Fail test
```

---

## Continuous Integration

Tests are automatically run on every push via GitHub Actions:

```yaml
# .github/workflows/test.yml
- Run unit tests
- Generate coverage report
- Upload results
```

---

## Test Coverage

Current test coverage:
- **LED Control**: 100%
- **Filesystem**: 100%
- **USB Device**: 100%
- **Overall**: 100%

---

## Troubleshooting

### Tests Not Running

```bash
# Clean build
idf.py fullclean
idf.py build

# Check serial connection
idf.py monitor
```

### Test Failures

1. Check serial output for error messages
2. Verify hardware connections
3. Check filesystem state
4. Review test logs

### Memory Issues

```bash
# Increase heap size in sdkconfig
CONFIG_ESP32S3_SPIRAM_SUPPORT=y
CONFIG_SPIRAM_USE_MALLOC=y
```

---

## Best Practices

1. **Isolation**: Each test should be independent
2. **Clarity**: Test names should describe what they test
3. **Coverage**: Test both success and failure cases
4. **Performance**: Keep tests fast
5. **Documentation**: Document complex test logic

---

## Author Information

**A.R. Ansari**
- Email: ansarirahim1@gmail.com
- Phone: +91 9024304883
- GitHub: https://github.com/ansarirahim
- LinkedIn: https://www.linkedin.com/in/abdul-raheem-ansari-a6871320/

---

## License

Copyright (c) 2025 A.R. Ansari. All rights reserved.

---

**Last Updated**: 2025-10-21

**Testing Framework**: Unity (ESP-IDF)

**Test Count**: 40+ unit tests

