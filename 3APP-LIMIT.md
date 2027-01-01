# 3-App Limit — jinsb me add (port from Cyanide)

Ye jinsb ka fork hai jisme **3-App Limit** tool add kiya gaya hai (Cyanide ke `lara_sideloaded_apps` +
`pm_local_root_remove_app_xattr` ka port, jinsb ke apne Terminus pe).

## Kya add hua

| File | Change |
|---|---|
| `jinsb/Kernel.m` | `threeapp_scan()`, `threeapp_clear_marked()`, `threeapp_hook()` — xattr `com.apple.installd.validatedByFreeProfile` scan + remove (bundle window → per-path sandbox token → APFS inode owner borrow, sab fallbacks ke saath) |
| `jinsb/ViewController.m` | Settings me naya section **3-App Limit** → row **"Remove the 3-App marks"** |
| `.github/workflows/build-ipa.yml` | GitHub Actions (macOS) pe unsigned IPA build |

## IPA kaise banega (Windows se, Mac ki zaroorat nahi)

Bilkul waise hi jaise AB Travel ka iOS build hota hai (`ShintoKosei/apple-cross-action`, `ubuntu-24.04`):

1. GitHub pe naya repo banao, ye folder push karo:
   ```bash
   cd jinsb
   git remote add origin https://github.com/<tum>/jinsb.git
   git push -u origin 3app-limit
   ```
2. GitHub → repo → **Actions** tab → *Build unsigned IPA (jinsb + 3-App Limit)* → **Run workflow**.
3. ~5-10 min baad **Artifacts** me `jinsb-unsigned-ipa` download karo → `jinsb-unsigned.ipa`.
4. Windows pe **Sideloadly** (ya AltStore/SideStore) se sign karo — free Apple ID chalega —
   aur iPhone pe install karo.

Notes:
- `.github/workflows/build-ipa.yml` = apple-cross-action (zero Mac, ubuntu-24.04, AB Travel jaisa).
- `.github/workflows/build-ipa-macos.yml` = macOS runner fallback (sirf manual dispatch).
- `jinsb.xcodeproj` me `ARCHS = arm64e` pin kiya gaya hai (build.sh bhi yahi pass karta hai), kyunki
  apple-cross-action ke inputs me ARCHS nahi hota.
- Build me fail ho to log ka error line bhej do — workflow tweak kar denge.

## App me kaise use karna

1. jinsb kholo → gear (top-left) → neeche naya section **3-App Limit** → **Remove the 3-App marks**.
2. Phone ke xattr marks hat jayenge (log me `[3APP] cleared <app>` aayega).
3. Ab 4th app install karo (Sideloadly/AltStore se).
4. Respring ki zaroorat nahi. Notice: agle install ke baad naya app phir mark ho sakta hai — phir tap karo.

## Agar kuch fail ho

Log (`jinsb_log.txt`) me dekho:

- `[3APP] bundle window: ...` — `krw_bundle_window` guard (`krw_ext_clean_exact_write`) ne refuse kiya →
  phir code per-path sandbox token aur APFS owner borrow khud try karta hai.
- `[3APP] FAILED <app> errno=...` — us app pe dono fallbacks fail hue.

## Credit / licence

- jinsb — 34306, GPL-3.0 (Terminus included)
- 3-App Limit ka original logic — kolbicz/Cyanide-terminus (AGPL-3.0), `lara_tools.m` / `SettingsViewController.m`

## Note

Ye patch device pe test nahi hua (Windows pe iOS build nahi hota). Pehli baar chala ke
`jinsb_log.txt` bhej dena — `[3APP]` lines se pata chalega kaunsa fallback chala.
