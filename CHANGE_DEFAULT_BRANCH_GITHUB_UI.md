# 🔧 CHANGE DEFAULT BRANCH - GITHUB WEB UI

**Date**: 2025-10-22
**Issue**: Default branch is `main` (old), should be `master` (clean)
**Status**: ⏳ Requires manual GitHub UI change

---

## 🔴 Current Problem

When Michael clones:
```bash
git clone https://github.com/ansarirahim/esp32s3-dualusb-fw.git
```

He gets the `main` branch (commit 153be41) which contains:
- ❌ BUILD_GUIDE.md
- ❌ BUILD_LOG_EXAMPLE.md
- ❌ CI_CD_AUTOMATED_PROCESS.md
- ❌ CI_CD_SETUP.md
- ❌ CI_CD_TEST.txt
- ❌ COMPILATION_TOOLS.md
- ❌ MICHAEL_BUILD_INSTRUCTIONS.md
- ❌ MILESTONE_1_COMPLETION.md
- ❌ pre-commit-hook.sh
- ❌ REMOVE_AI_FOOTPRINTS.sh
- ❌ SECURITY.md
- ❌ SETUP_INSTRUCTIONS.md
- ❌ setup-dependencies.bat
- ❌ setup-dependencies.sh
- ❌ validate-build.sh
- ❌ VERIFY_BUILD_SUCCESS.sh
- ❌ verify-integrity.sh

**All AI analysis documents!**

---

## ✅ Solution - Change Default Branch on GitHub

### Step 1: Go to Repository Settings

**URL**: https://github.com/ansarirahim/esp32s3-dualusb-fw/settings

Or:
1. Go to: https://github.com/ansarirahim/esp32s3-dualusb-fw
2. Click **Settings** (top right)

### Step 2: Click "Branches" in Left Sidebar

In the left sidebar under "Code and automation", click **Branches**

**URL**: https://github.com/ansarirahim/esp32s3-dualusb-fw/settings/branches

### Step 3: Find "Default branch" Section

Look for the section that says:
```
Default branch
The default branch is the base branch for pull requests and code commits.
```

### Step 4: Click the Dropdown Button

You should see a dropdown button showing the current default branch (currently `main`)

Click on the dropdown button to open the list of branches

### Step 5: Select "master"

From the dropdown list, select **`master`**

The option should show:
```
master
c6fc14f - Milestone 1-3 Complete: USB Device Mode, Host Mode, Dual-Mode Integration
```

### Step 6: Click "Update" Button

A button should appear to confirm the change

Click **Update** or **Change default branch**

### Step 7: Confirm the Change

GitHub will show a confirmation message:
```
Default branch changed to master
```

---

## ✅ Verification

After changing the default branch:

### Test 1: Check Repository Main Page

1. Go to: https://github.com/ansarirahim/esp32s3-dualusb-fw
2. Look at the branch indicator (top left, near "Code" button)
3. Should show: **`master`** (not `main`)

### Test 2: Clone in New Directory

```bash
# Remove old test clone
rm -rf test-clone-final

# Clone fresh
git clone https://github.com/ansarirahim/esp32s3-dualusb-fw.git test-clone-final
cd test-clone-final

# Check branch
git branch
# Should show: * master

# Check current commit
git log --oneline -1
# Should show: c6fc14f Milestone 1-3 Complete
```

### Test 3: Verify No AI Documents

```bash
# List markdown files
ls -la *.md

# Should only show:
# - README.md
# - AUTHOR (no .md extension)

# Should NOT show:
# - BUILD_GUIDE.md
# - CI_CD_*.md
# - MICHAEL_BUILD_INSTRUCTIONS.md
# - SECURITY.md
# - SETUP_INSTRUCTIONS.md
# - etc.
```

### Test 4: Verify Source Code Present

```bash
# Check main folder
ls -la main/
# Should show: 12 source files

# Check test folder
ls -la test/
# Should show: 6 test files

# Check components folder
ls -la components/
# Should show: esp_tinyusb component

# Check Docker files
ls -la Dockerfile docker-compose.yml
# Should show both files
```

---

## 📊 Before and After

### Before (Current)
```
Default branch: main (153be41)
├── ❌ BUILD_GUIDE.md
├── ❌ CI_CD_AUTOMATED_PROCESS.md
├── ❌ MICHAEL_BUILD_INSTRUCTIONS.md
├── ❌ SECURITY.md
├── ❌ SETUP_INSTRUCTIONS.md
├── ✅ main/ (source code)
├── ❌ test/ (missing)
├── ❌ Dockerfile (missing)
└── ❌ docker-compose.yml (missing)
```

### After (After Change)
```
Default branch: master (c6fc14f)
├── ✅ README.md
├── ✅ AUTHOR
├── ✅ main/ (12 source files)
├── ✅ test/ (6 test files)
├── ✅ components/ (esp_tinyusb)
├── ✅ Dockerfile
├── ✅ docker-compose.yml
├── ✅ build/ (artifacts)
└── ❌ NO AI DOCUMENTS
```

---

## 🎯 Result

After changing the default branch to `master`:

✅ Michael clones clean code
✅ No AI footprints
✅ All source code present
✅ All tests present
✅ Build artifacts present
✅ Docker setup present
✅ Production ready

---

## 📞 If You Can't Find the Option

If you can't find the "Default branch" dropdown:

1. Make sure you're on: https://github.com/ansarirahim/esp32s3-dualusb-fw/settings/branches
2. Look for a section with a dropdown showing branch names
3. The dropdown should be near the top of the page
4. Click it and select `master`

---

## ⏳ Status

| Item | Status |
|------|--------|
| **Repository Pushed** | ✅ Yes |
| **Master Branch** | ✅ Clean (c6fc14f) |
| **Main Branch** | ❌ Old (153be41) |
| **Default Branch** | ⏳ **NEEDS CHANGE** |
| **Action** | Change to `master` on GitHub UI |

---

**⏳ Waiting for you to change the default branch on GitHub!**

**Once done, Michael will get clean code! 🚀**

