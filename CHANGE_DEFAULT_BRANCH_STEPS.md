# 🔧 CHANGE DEFAULT BRANCH - STEP BY STEP

**URL**: https://github.com/ansarirahim/esp32s3-dualusb-fw/settings/branches

---

## 📋 Steps to Change Default Branch

### Step 1: Open Settings/Branches Page
✅ Already opened in browser
- URL: https://github.com/ansarirahim/esp32s3-dualusb-fw/settings/branches

### Step 2: Find "Default branch" Section
Look for the section that says:
```
Default branch
The default branch is the base branch for pull requests and code commits.
```

### Step 3: Click the Dropdown
- You should see a dropdown showing the current default branch (probably `main`)
- Click on the dropdown button

### Step 4: Select "master"
- From the dropdown list, select **`master`**
- The option should show: `master` (c6fc14f - Milestone 1-3 Complete)

### Step 5: Click "Update"
- A button should appear to confirm the change
- Click **Update** or **Change default branch**

### Step 6: Confirm
- GitHub will show a confirmation message
- The default branch is now `master` ✅

---

## ✅ Verification

After changing, verify:

1. **Go to repository main page**
   - URL: https://github.com/ansarirahim/esp32s3-dualusb-fw

2. **Check branch indicator**
   - Should show: `master` (not `main`)

3. **Test clone**
   ```bash
   git clone https://github.com/ansarirahim/esp32s3-dualusb-fw.git test-final
   cd test-final
   git branch
   # Should show: * master
   ```

4. **Verify no AI documents**
   ```bash
   ls -la *.md
   # Should only show: README.md, AUTHOR.md
   # Should NOT show: BUILD_GUIDE.md, CI_CD_*.md, etc.
   ```

---

## 📊 What Changes

### Before (Current)
- Default branch: `main` (old, has AI docs)
- Michael clones: Gets `main` branch ❌
- Result: AI documents in his clone ❌

### After (After Change)
- Default branch: `master` (clean, no AI docs)
- Michael clones: Gets `master` branch ✅
- Result: Clean code, no AI documents ✅

---

## 🎯 Result

After this change:
- ✅ Michael clones clean code
- ✅ No AI footprints
- ✅ All source code present
- ✅ All tests present
- ✅ Build artifacts present
- ✅ Production ready

---

## 📞 If You Need Help

If you can't find the dropdown:
1. Look for "Default branch" heading
2. Below it should be a button/dropdown showing current branch
3. Click it and select `master`
4. Click Update

---

**Status**: ⏳ Waiting for you to change the default branch on GitHub

**After you change it, let me know and I'll verify the clone works correctly! 🚀**

