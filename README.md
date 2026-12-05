# PickUrFont 0.2.6 for Windows x64

[한국어 사용 설명서](README.ko.md)

PickUrFont lets you preview installed fonts, apply a font to classic Windows controls, and restore your settings. The desktop app is written in C. A separate Chrome extension changes the default web fonts of a single browser profile.

## Interface preview

![PickUrFont 0.2.6 Windows font picker and Chrome extension layout in Korean](docs/preview/PickUrFont_0.2.6_Layout.png)

[Download the complete project ZIP](https://github.com/sukbu/PickUrFont/archive/refs/heads/main.zip)

After extraction, open [the interactive guide](docs/preview/PickUrFont_0.2.6_Layout.html) in a browser to explore the Windows window, Chrome options, and font samples in English or Korean. The guide uses example settings. To try the Windows app, double-click `BUILD_AND_RUN.cmd` in the project folder.

## Build and run

1. Extract the entire ZIP into a writable folder.
2. Double-click **BUILD_AND_RUN.cmd**. It compiles the app locally and opens **PickUrFont.exe**. The build runs with ordinary user privileges.
3. For later launches, open **PickUrFont.exe**. Keep the **fonts** and **chrome-profile** folders beside it. To compile without launching, run `BUILD_AND_RUN.cmd --build-only`.

The launcher detects Visual Studio's x64 MSVC toolchain and Windows SDK (the **Desktop development with C++** workload includes the C compiler). Otherwise it looks for a previously cached TinyCC compiler. If needed, it downloads TinyCC from GNU Savannah and checks the archive's SHA-256. Build logs are in the **build** folder. Close the running app before rebuilding into the same folder.

## Choose a language

Use **Language / 언어** at the top of the window to switch between **English** and **한국어**. The first launch follows the Windows display language, with English as the fallback. PickUrFont remembers your choice for this Windows account. Switching language preserves the current font selection and an active download. Windows Font Viewer, Settings and UAC use Windows' own language preferences.

The Chrome extension has its own **Language / 언어** selector on the options page. Its first launch follows the browser UI language, with English as the fallback. Chrome remembers the selection in the current profile. The extension's name on the extensions management page follows Chrome's display language.

## Preview, apply and restore

- Under **Installed fonts**, choose a family and preview the Korean and Latin samples. The top panel shows live Win32 settings, GDI font mapping and saved registry values.
- **Apply to my account** changes the current user's classic Win32 font families for titles, menus, messages, status text and icon labels. **Sync saved fonts** reapplies the saved settings to the current session.
- **Save PC substitutions…** sets the machine-wide substitutes for Segoe UI and Segoe UI Variable. Choose a font installed for all users. Windows requests elevation, then you select the font and action in the administrator window.
- **Restore account backup** and **Restore PC backup…** restore the values saved before the first change in their respective scopes. **Reset to Windows default fonts…** previews the theme's default families and can also clear the two PC substitutions. The original backup is retained. Font size and weight are preserved.
- Reopen an app if it still shows the previous font. Windows components, browsers and websites can select their own typefaces.

## Get fonts

Choose a family under **Get fonts**, then click **Download and install…**. The app verifies the downloaded Regular font by file size and SHA-256 before opening Windows Font Viewer. Click **Install**, then **Refresh** in PickUrFont. For PC substitutions, right-click the downloaded file and choose **Install for all users**. Verified files are cached in `%LOCALAPPDATA%\PickUrFont\Downloads`.

The catalog offers Pretendard, Spoqa Han Sans Neo, Noto Sans CJK KR and Noto Serif CJK KR. Both Noto families are included for offline use. For Malgun Gothic and the Segoe UI families, the button opens Windows font settings.

## Chrome and Start

Click **Chrome extension folder**, open `chrome://extensions` in the desired profile, turn on **Developer mode**, choose **Load unpacked**, and select the **chrome-profile** folder. In its options, **Apply web fonts** changes standard, serif and sans serif for Common, Hangul and Latin scripts. **Clear extension settings** restores the underlying profile preferences. The sample page lets you compare the results. Tab titles and the profile menu use Chrome's own fonts.

**Start menu rules for Windhawk** shows the two rules for the selected font and Windows 11 Start Menu Styler. Copy them from the dialog into the mod's **Settings → Control styles** and save. Remove those two rules to undo the change.

The app license is in **LICENSE.txt**. The bundled fonts and TinyCC header include their own licenses under **fonts** and **tools/tinycc**.
