/* PickUrFont user-interface strings. The two columns are English and Korean. */
typedef struct { const WCHAR *en, *ko; } UiText;
static BOOL koreanUi;
static const WCHAR *ui(const UiText *text) { return koreanUi ? text->ko : text->en; }

static const UiText uiCaption = {
    L"Title",
    L"제목"
};
static const UiText uiSmallCaption = {
    L"Small title",
    L"작은 제목"
};
static const UiText uiMenu = {
    L"Menu",
    L"메뉴"
};
static const UiText uiStatusMetric = {
    L"Status",
    L"상태"
};
static const UiText uiMessageMetric = {
    L"Message",
    L"메시지"
};
static const UiText uiIconMetric = {
    L"Icon",
    L"아이콘"
};
static const UiText uiSessionChanged = {
    L"Applied to this session. The Win32 font names match the saved settings.",
    L"현재 세션에 반영했고 Win32 글꼴 이름을 다시 읽어 일치를 확인했습니다."
};
static const UiText uiSessionMatch = {
    L"Win32 fonts already match the saved settings. Check Start and web pages separately.",
    L"현재 세션의 Win32 글꼴이 이미 저장값과 일치합니다. 시작 메뉴와 웹 본문은 별도로 확인하세요."
};
static const UiText uiSessionMissing = {
    L"No saved font names to apply. After restoring, sign out and back in to check.",
    L"세션에 반영할 저장 글꼴 이름이 없습니다. 복원 후에는 다시 로그인해 확인하세요."
};
static const UiText uiSessionPartial = {
    L"Some session settings could not be rolled back. Check the settings, save your work, then sign out and back in.",
    L"일부 세션 값의 원복을 확인하지 못했습니다. 설정을 다시 확인하고 작업 저장 후 다시 로그인하세요."
};
static const UiText uiSessionFailed = {
    L"Could not verify the session changes. Check the settings or save your work and sign out and back in.",
    L"세션 반영을 확인하지 못했습니다. 설정을 다시 확인하거나 작업 저장 후 다시 로그인하세요."
};
static const UiText uiLiveHeading = {
    L"Current session (Win32)  ",
    L"현재 세션 (Win32)  "
};
static const UiText uiReadError = {
    L"(read error)",
    L"(읽기 오류)"
};
static const UiText uiGdiHeading = {
    L"\r\nGDI font mapping  ",
    L"\r\nGDI 글꼴 선택 시험  "
};
static const UiText uiUnavailable = {
    L"(unavailable)",
    L"(측정 불가)"
};
static const UiText uiMachineHeading = {
    L"\r\nSaved PC substitutions  ",
    L"\r\n저장된 PC 대체 규칙  "
};
static const UiText uiUserHeading = {
    L"\r\nSaved account fonts  ",
    L"\r\n저장된 내 계정  "
};
static const UiText uiUnset = {
    L"(not set)",
    L"(미설정)"
};
static const UiText uiWindowsError = {
    L"\r\nWindows error ",
    L"\r\nWindows 오류 "
};
static const UiText uiExePathError = {
    L"Could not read the application path.",
    L"실행 파일 경로를 읽을 수 없습니다."
};
static const UiText uiExtractZip = {
    L"Extract the entire ZIP and open the app again.",
    L"ZIP 전체를 압축 해제한 뒤 다시 실행하세요."
};
static const UiText uiInstallHint = {
    L"After installing, click Refresh. For PC substitutions, choose “Install for all users” when installing the font.",
    L"설치 후 ‘설정 다시 확인’을 누르세요. PC 대체 규칙에는 ‘모든 사용자용으로 설치’한 글꼴을 사용하세요."
};
static const UiText uiChromeHelp = {
    L"Open chrome://extensions in the Chrome profile you want to change.\r\nTurn on Developer mode, click Load unpacked, and select the chrome-profile folder that just opened.\r\n\r\nIn the extension options, choose a default font for web pages. Chrome controls its own tab titles and profile menu.",
    L"Chrome에서 적용할 프로필을 선택하고 chrome://extensions 를 여세요.\r\n개발자 모드 → 압축해제된 확장 프로그램을 로드 → 방금 연 chrome-profile 폴더를 선택하세요.\r\n\r\n확장의 옵션에서 웹페이지 기본 글꼴을 선택하세요. Chrome의 탭 제목과 프로필 메뉴는 브라우저 자체 UI입니다."
};
static const UiText uiChromeHelpTitle = {
    L"Web fonts for this Chrome profile",
    L"Chrome 프로필의 웹 글꼴"
};
static const UiText uiChooseInstalled = {
    L"Select an installed font first.",
    L"먼저 설치된 글꼴을 선택하세요."
};
static const UiText uiWindhawkFirst = {
    L"In Windhawk, install Windows 11 Start Menu Styler. Under Settings → Control styles, add these two rules in order and save.\r\n\r\n1. Target  TextBlock\r\n    Style  FontFamily=",
    L"Windhawk에서 Windows 11 Start Menu Styler를 설치한 뒤 Settings → Control styles에 아래 두 규칙을 순서대로 추가하고 저장하세요.\r\n\r\n1. Target  TextBlock\r\n    Style  FontFamily="
};
static const UiText uiWindhawkSecond = {
    L"\r\n\r\n2. Target  FontIcon > Grid > TextBlock\r\n    Style  FontFamily=Segoe Fluent Icons\r\n\r\nThe second rule preserves icon glyphs. Remove both rules to undo the change. Press Ctrl+C in this dialog to copy the instructions.",
    L"\r\n\r\n2. Target  FontIcon > Grid > TextBlock\r\n    Style  FontFamily=Segoe Fluent Icons\r\n\r\n두 번째 규칙은 글자로 그린 아이콘의 글꼴을 유지합니다. 되돌릴 때는 추가한 두 규칙을 제거하세요. 이 창에서 Ctrl+C를 누르면 내용을 복사합니다."
};
static const UiText uiWindhawkTitle = {
    L"Windows Start menu fonts · Windhawk settings",
    L"Windows 시작 메뉴 글꼴 · Windhawk 설정"
};
static const UiText uiAdminPrompt = {
    L"PC substitutions require administrator privileges. Open the administrator window, then select the font and action again. Account settings can be changed in this window.",
    L"PC 전체 설정은 관리자 권한이 필요합니다. 관리자 창을 연 뒤 같은 글꼴과 작업을 다시 선택하세요. 내 계정 설정은 현재 창에서 변경할 수 있습니다."
};
static const UiText uiAdminTitle = {
    L"Open administrator window",
    L"관리자 창 열기"
};
static const UiText uiAdminNotOpened = {
    L"The administrator window did not open.",
    L"관리자 창을 열지 않았습니다."
};
static const UiText uiAllUsersRequired = {
    L"Could not find a system-wide file for this font. Right-click the font file and choose “Install for all users”, then click Refresh. You can also choose “Apply to my account”.",
    L"선택한 이름의 PC 공용 글꼴 파일을 확인할 수 없습니다. 글꼴 파일을 우클릭해 ‘모든 사용자용으로 설치’한 뒤 목록을 갱신하거나 ‘내 계정에 지금 적용’을 사용하세요."
};
static const UiText uiAllUsersTitle = {
    L"Check system-wide font installation",
    L"PC 공용 글꼴 확인"
};
static const UiText uiTargetPC = {
    L"Change Segoe UI and Segoe UI Variable substitutions for this PC.\r\n",
    L"대상: 이 PC의 Segoe UI / Segoe UI Variable 대체 규칙\r\n"
};
static const UiText uiTargetUser = {
    L"Change classic Windows UI fonts for this account.\r\n",
    L"대상: 현재 Windows 계정의 기존 UI 글꼴\r\n"
};
static const UiText uiRestorePrompt = {
    L"Restore the values saved before the first change in this scope?",
    L"이 범위에서 처음 변경하기 직전에 보관한 값을 복원할까요?"
};
static const UiText uiSelectedFont = {
    L"Selected font: ",
    L"선택한 글꼴: "
};
static const UiText uiApplyPrompt = {
    L"\r\nPickUrFont saves the original settings before the first change. Apply this font?",
    L"\r\n처음 변경하기 전의 값을 보관합니다. 적용할까요?"
};
static const UiText uiChangeError = {
    L"Could not complete the change.",
    L"변경을 완료하지 못했습니다."
};
static const UiText uiUserRestored = {
    L"Account settings restored. ",
    L"계정 저장값 복원 완료. "
};
static const UiText uiUserSaved = {
    L"Saved account settings verified. ",
    L"계정 저장값 확인 완료. "
};
static const UiText uiMachineSaved = {
    L"PC substitutions saved. Check a newly opened app. Start and web pages can choose their own fonts.",
    L"PC 규칙을 저장했습니다. 새로 연 앱에서 확인하세요. 시작 메뉴와 웹 본문은 각자 글꼴을 선택할 수 있습니다."
};
static const UiText uiMachineMatch = {
    L"The PC substitutions already match. Check the GDI mapping and current session above.",
    L"PC 규칙이 이미 같습니다. 위의 GDI 시험 결과와 현재 세션 값을 확인하세요."
};
static const UiText uiFontSettings = {
    L"Windows font settings",
    L"Windows 글꼴 설정"
};
static const UiText uiDownload = {
    L"Download and install…",
    L"다운로드 · 설치 창"
};
static const UiText uiCancelling = {
    L"Cancelling the download…",
    L"다운로드를 취소하는 중입니다."
};
static const UiText uiFontSettingsError = {
    L"Could not open Windows font settings.",
    L"Windows 글꼴 설정을 열 수 없습니다."
};
static const UiText uiWindowsFontHint = {
    L"Windows supplies this font. Check whether it is installed, then click Refresh.",
    L"Windows에서 제공하는 글꼴입니다. 설치 여부를 확인한 뒤 ‘설정 다시 확인’을 누르세요."
};
static const UiText uiDownloadStartError = {
    L"Could not start the download.",
    L"다운로드를 시작할 수 없습니다."
};
static const UiText uiCancelDownload = {
    L"Cancel download",
    L"다운로드 취소"
};
static const UiText uiCheckingDownload = {
    L"Checking the cached file. The app will contact the official source if needed.",
    L"저장된 파일을 확인하고 필요한 경우 공식 배포처에 연결합니다."
};
static const UiText uiCancelled = {
    L"Download cancelled.",
    L"다운로드를 취소했습니다."
};
static const UiText uiHashError = {
    L"The file size or SHA-256 digest did not match the official font.",
    L"공식 파일의 크기 또는 SHA-256 검증에 실패했습니다."
};
static const UiText uiPrepareError = {
    L"Could not prepare the font file.",
    L"글꼴 파일을 준비하지 못했습니다."
};
static const UiText uiViewerError = {
    L"Could not find Windows Font Viewer.",
    L"글꼴 뷰어의 경로를 확인할 수 없습니다."
};
static const UiText uiFileSaved = {
    L"File saved. Open it at this location to install the font.\r\n",
    L"파일을 저장했습니다. 다음 경로에서 글꼴을 열어 설치하세요.\r\n"
};
static const UiText uiFontDownloadTitle = {
    L"Font download",
    L"글꼴 다운로드"
};
static const UiText uiInstallVerified = {
    L"File verified. Click Install in the font viewer, then click Refresh here to select the font.",
    L"파일 확인 완료. 글꼴 창에서 ‘설치’를 누르세요. 설치 후 ‘설정 다시 확인’으로 선택할 수 있습니다."
};
static const UiText uiInstalledChooseScope = {
    L"Installed font selected. Choose where to apply it below.",
    L"설치된 글꼴을 선택했습니다. 아래에서 적용 범위를 선택하세요."
};
static const UiText uiReadRulesError = {
    L"Could not read the PC font substitutions.",
    L"PC의 글꼴 대체 규칙을 확인할 수 없습니다."
};
static const UiText uiReadDefaultsError = {
    L"Could not read the default Windows fonts.",
    L"Windows의 기본 글꼴 정보를 읽지 못했습니다."
};
static const UiText uiResetPrompt = {
    L"Reset Win32 fonts for this account to the following families?\r\n",
    L"내 계정의 Win32 글꼴 이름을 다음 값으로 초기화할까요?\r\n"
};
static const UiText uiResetFallback = {
    L"Where the theme supplies no default, the suggested font follows your Windows display language.\r\n",
    L"테마가 제공하지 않는 항목에는 표시 언어에 따른 기본 서체를 제안합니다.\r\n"
};
static const UiText uiResetMachineNote = {
    L"\r\n\r\nThis also clears the PC substitutions for Segoe UI and Segoe UI Variable. Windows will ask for administrator privileges.",
    L"\r\n\r\nPC의 Segoe UI 및 Segoe UI Variable 대체값도 지웁니다. 관리자 권한이 필요합니다."
};
static const UiText uiResetBackupNote = {
    L"\r\n\r\nYour original backup is kept. Undo Chrome or Windhawk changes in their respective tools.",
    L"\r\n\r\n기존 최초 백업을 유지합니다. Chrome 프로필과 Windhawk 규칙은 각각 해당 도구에서 해제할 수 있습니다."
};
static const UiText uiResetTitle = {
    L"Reset to Windows default fonts",
    L"Windows 기본 글꼴로 초기화"
};
static const UiText uiResetCancelled = {
    L"Reset stopped because administrator approval was cancelled.",
    L"관리자 승인이 취소되어 초기화를 중단했습니다."
};
static const UiText uiResetMachineError = {
    L"Could not clear the PC substitutions. The account reset was stopped.",
    L"PC 대체값 초기화에 실패해 계정 설정 변경을 중단했습니다."
};
static const UiText uiResetPartial = {
    L"PC substitutions cleared. The account reset failed. Try again.",
    L"PC 대체값은 해제했습니다. 계정 초기화는 실패했습니다. 다시 시도하세요."
};
static const UiText uiResetAccountError = {
    L"Could not reset this account's fonts.",
    L"계정 초기화에 실패했습니다."
};
static const UiText uiDefaultsSaved = {
    L"Default font families saved. ",
    L"기본 서체 저장 완료. "
};
static const UiText uiReady = {
    L"Click Sync saved fonts to apply saved settings to this session. GDI results are measured in PickUrFont.",
    L"저장값만 바뀌었다면 ‘저장값을 세션에 반영’을 누르세요. GDI 시험은 이 앱에서 측정합니다."
};
static const UiText uiDownloading = {
    L" · Downloading · ",
    L" 받는 중 · "
};
static const UiText uiInstalledSelected = {
    L"Installed font selected.",
    L"설치된 글꼴을 선택했습니다."
};
static const UiText uiMissingDownload = {
    L"Font not installed. Use the download button to get the official file.",
    L"설치 목록에 없습니다. 다운로드 버튼으로 공식 파일을 받을 수 있습니다."
};
static const UiText uiMissingSystemFont = {
    L"Font not found in the installed list. Check Windows font settings.",
    L"설치 목록에서 찾지 못했습니다. Windows 글꼴 설정에서 확인하세요."
};
static const UiText uiRefreshed = {
    L"Refreshed the session, GDI mapping, and saved settings.",
    L"현재 세션, GDI 선택 결과, 저장값을 다시 읽었습니다."
};
static const UiText uiOpenBundledFont = {
    L"This font is not in the installed list. Open the bundled file in Windows Font Viewer?",
    L"이 글꼴이 설치 목록에 없습니다. 동봉한 글꼴을 Windows 글꼴 설치 창에서 열까요?"
};
static const UiText uiOpenDialogError = {
    L"Could not open the font picker.",
    L"글꼴 선택 창을 열 수 없습니다."
};
static const UiText uiSettings = {
    L"Session and saved settings",
    L"세션 및 저장 설정"
};
static const UiText uiSync = {
    L"Sync saved fonts",
    L"저장값을 세션에 반영"
};
static const UiText uiFamilies = {
    L"Installed fonts",
    L"설치된 글꼴"
};
static const UiText uiRefresh = {
    L"Refresh",
    L"설정 다시 확인"
};
static const UiText uiOpenFonts = {
    L"Open bundled fonts folder",
    L"동봉 글꼴 폴더 열기"
};
static const UiText uiCatalog = {
    L"Get fonts",
    L"받을 글꼴"
};
static const UiText uiAccountScope = {
    L"My account · Classic Windows menus, titles, messages, and icon labels",
    L"내 계정 · 기존 Windows 메뉴, 제목, 메시지, 아이콘 레이블"
};
static const UiText uiApplyAccount = {
    L"Apply to my account",
    L"내 계정에 지금 적용"
};
static const UiText uiRestoreAccount = {
    L"Restore account backup",
    L"내 계정 원래 값 복원"
};
static const UiText uiMachineScope = {
    L"PC substitutions · Windows apps that use the Segoe mapping",
    L"PC의 Segoe 대체 규칙 · 이 규칙을 사용하는 Windows 앱에 적용"
};
static const UiText uiSaveMachine = {
    L"Save PC substitutions…",
    L"PC 대체 규칙 저장…"
};
static const UiText uiRestoreMachine = {
    L"Restore PC backup…",
    L"PC 대체 규칙 복원…"
};
static const UiText uiChromeFolder = {
    L"Chrome extension folder",
    L"Chrome 프로필 확장 폴더"
};
static const UiText uiStartRules = {
    L"Start menu rules for Windhawk",
    L"시작 메뉴용 Windhawk 규칙"
};
static const UiText uiResetButton = {
    L"Reset to Windows default fonts…",
    L"Windows 기본 글꼴로 초기화…"
};
static const UiText uiTitle = {
    L"PickUrFont 0.2.6 · Windows fonts",
    L"PickUrFont 0.2.6 · Windows 글꼴"
};
static const UiText uiLanguageSaveError = {
    L"Language changed for this session. Could not save the preference for the next launch.",
    L"이번 실행에 언어를 적용했습니다. 다음 실행을 위한 언어 설정을 저장하지 못했습니다."
};
