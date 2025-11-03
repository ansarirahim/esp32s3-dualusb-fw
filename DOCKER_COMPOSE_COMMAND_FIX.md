# 🐳 Docker Compose Command Fix

## ❌ The Error

```
docker-compose: The term 'docker-compose' is not recognized as a name of a cmdlet, function, script file, or executable program.
```

## ✅ The Solution

Use `docker compose` (without hyphen) instead of `docker-compose`:

### Old Command (Doesn't Work)
```powershell
docker-compose run --rm esp32 idf.py flash
```

### New Command (Works)
```powershell
docker compose run --rm esp32 idf.py flash
```

---

## 🔄 All Commands - Updated

### Build
```powershell
# Old (doesn't work)
docker-compose run --rm esp32 idf.py build

# New (works)
docker compose run --rm esp32 idf.py build
```

### Flash
```powershell
# Old (doesn't work)
docker-compose run --rm esp32 idf.py flash

# New (works)
docker compose run --rm esp32 idf.py flash
```

### Monitor
```powershell
# Old (doesn't work)
docker-compose run --rm esp32 idf.py monitor

# New (works)
docker compose run --rm esp32 idf.py monitor
```

### Test
```powershell
# Old (doesn't work)
docker-compose run --rm esp32 idf.py test

# New (works)
docker compose run --rm esp32 idf.py test
```

### Build (Full)
```powershell
# Old (doesn't work)
docker-compose up --build

# New (works)
docker compose up --build
```

### Clean
```powershell
# Old (doesn't work)
docker-compose run --rm esp32 idf.py clean

# New (works)
docker compose run --rm esp32 idf.py clean
```

### Down
```powershell
# Old (doesn't work)
docker-compose down

# New (works)
docker compose down
```

---

## 🎯 Quick Reference

| Task | Command |
|------|---------|
| **Build** | `docker compose run --rm esp32 idf.py build` |
| **Flash** | `docker compose run --rm esp32 idf.py flash` |
| **Monitor** | `docker compose run --rm esp32 idf.py monitor` |
| **Test** | `docker compose run --rm esp32 idf.py test` |
| **Clean** | `docker compose run --rm esp32 idf.py clean` |
| **Erase** | `docker compose run --rm esp32 idf.py erase_flash` |
| **Build Full** | `docker compose up --build` |
| **Down** | `docker compose down` |

---

## 🔍 Why This Happens

**Docker Desktop v2.0+** changed the command:
- **Old**: `docker-compose` (standalone tool)
- **New**: `docker compose` (built-in Docker command)

The new version is faster and more integrated with Docker.

---

## ✅ Typical Workflow (Updated)

```powershell
# 1. Navigate to project
cd esp32s3-dualusb-fw-clean

# 2. Build
docker compose run --rm esp32 idf.py build

# 3. Flash
docker compose run --rm esp32 idf.py flash

# 4. Monitor (in new terminal)
docker compose run --rm esp32 idf.py monitor

# 5. Test (in another terminal)
docker compose run --rm esp32 idf.py test
```

---

## 🐧 Linux Users

On Linux, you might still need `docker-compose` (with hyphen):

```bash
# Linux - might still use hyphen
docker-compose run --rm esp32 idf.py flash

# Or try without hyphen
docker compose run --rm esp32 idf.py flash
```

If `docker-compose` doesn't work on Linux, install it:
```bash
sudo apt-get install docker-compose
```

Or use the new syntax:
```bash
docker compose run --rm esp32 idf.py flash
```

---

## 🪟 Windows Users

On Windows with Docker Desktop, always use:
```powershell
docker compose run --rm esp32 idf.py flash
```

(without hyphen)

---

## 📝 Summary

| Platform | Command |
|----------|---------|
| **Windows (Docker Desktop)** | `docker compose` (no hyphen) |
| **Linux (Docker Compose v2)** | `docker compose` (no hyphen) |
| **Linux (Docker Compose v1)** | `docker-compose` (with hyphen) |

---

## ✅ Ready to Use

Just replace all `docker-compose` commands with `docker compose` and you're good to go!

```powershell
docker compose run --rm esp32 idf.py flash
```

**That's it! 🚀**

---

## 🎯 BETTER SOLUTION: Use Build Scripts

Instead of typing docker commands manually, use the provided build scripts:

### Windows
```powershell
.\build.bat build      # Build firmware
.\build.bat flash      # Flash to device
.\build.bat monitor    # Monitor serial output
.\build.bat full       # Build and flash
```

### Linux/Mac
```bash
bash build.sh build    # Build firmware
bash build.sh flash    # Flash to device
bash build.sh monitor  # Monitor serial output
bash build.sh full     # Build and flash
```

The build scripts handle all the docker compose commands for you!

