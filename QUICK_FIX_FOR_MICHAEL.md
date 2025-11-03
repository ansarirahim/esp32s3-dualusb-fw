# ⚡ QUICK FIX - Michael's Docker Issue

## 🔴 Problem
```
Error response from daemon: Head "https://docker.pkg.github.com/v2/swissmicros/...": 
no basic auth credentials
```

## ✅ Solution (Copy & Paste)

```bash
# Navigate to project
cd D:\github\esp32s3-dualusb-fw

# Clean Docker cache
docker system prune -a --volumes -f

# Build fresh
docker-compose build --no-cache

# Run
docker-compose up
```

## 🎯 Expected Result

Build should succeed with:
```
[+] Building 1/1
 => [esp32 1/6] FROM espressif/idf:v5.5.1
 => [esp32 2/6] WORKDIR /project
 => [esp32 3/6] RUN apt-get update && apt-get install -y...
 => [esp32 4/6] COPY . .
 => [esp32 5/6] RUN idf.py set-target esp32s3
 => [esp32 6/6] RUN idf.py build --dry-run || true
```

## 📝 What's Happening

- **Problem**: Docker cached old image from previous project
- **Solution**: Clear cache and rebuild fresh
- **Result**: Uses official `espressif/idf:v5.5.1` image (no auth needed)

## 🚀 Next Steps (After Build Succeeds)

```bash
# Flash firmware
docker-compose run --rm esp32 idf.py flash

# Monitor output
docker-compose run --rm esp32 idf.py monitor
```

## ❌ If Still Failing

Try native build (no Docker):
```bash
cd D:\github\esp32s3-dualusb-fw
idf.py set-target esp32s3
idf.py build
idf.py flash
idf.py monitor
```

---

**That's it! The fix is just 4 commands.**

