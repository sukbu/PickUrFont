# PickUrFont 0.2.6 · Windows x64 C 소스 배포판

[English guide](README.md)

설치 글꼴을 미리 보고 Windows의 기존 Win32 글꼴 설정을 적용·복원하는 프로그램입니다. Windows 앱은 C로 작성했습니다. Chrome 프로필용 확장은 JavaScript를 사용합니다. ZIP에는 C 원본, 대화상자 리소스 원본, 빌드 스크립트, Chrome 확장 소스와 Noto Sans/Serif CJK KR Regular 글꼴이 들어 있습니다.

Windows 탐색기, 프로그램 제목 표시줄과 Chrome 확장 도구 모음에서 한글 ‘가’ 아이콘으로 PickUrFont를 찾을 수 있습니다.

## 화면 미리보기

![PickUrFont 0.2.6의 Windows 메인 창, Chrome 확장 옵션과 글꼴 비교 페이지](docs/preview/PickUrFont_0.2.6_Layout.png)

[미리보기와 전체 소스 ZIP 다운로드](https://github.com/sukbu/PickUrFont/archive/refs/heads/main.zip)

압축을 푼 뒤 [인터랙티브 미리보기](docs/preview/PickUrFont_0.2.6_Layout.html)를 브라우저에서 열면 Windows 메인 창, Chrome 확장 옵션, 글꼴 비교 페이지를 한국어와 영어로 살펴볼 수 있습니다. 표시값은 예시입니다. 실제 Windows 앱을 사용하려면 프로젝트 폴더의 `BUILD_AND_RUN.cmd`를 더블클릭하세요.

## 표시 언어

창 위쪽 **Language / 언어**에서 **English** 또는 **한국어**를 선택하면 바로 전환됩니다. 첫 실행은 Windows 표시 언어가 한국어이면 한국어로, 그 밖에는 영어로 열립니다. 선택은 Windows 계정별로 저장합니다. 표시 언어를 바꿔도 선택한 글꼴, 입력한 미리보기 문구와 진행 중인 다운로드는 유지됩니다. Windows 글꼴 뷰어, 설정 및 관리자 승인 창은 Windows의 언어 설정을 따릅니다.

Chrome 확장의 옵션 페이지에도 **Language / 언어** 선택기가 있습니다. 첫 실행은 Chrome의 표시 언어를 따르며 영어와 한국어 중 하나로 열립니다. 이후 선택은 해당 Chrome 프로필에 따로 저장됩니다.

## 빌드하고 실행하기

1. ZIP 전체를 다운로드 폴더 등 쓰기 가능한 위치에 압축 해제합니다.
2. **BUILD_AND_RUN.cmd**를 더블클릭합니다. C 소스와 화면 리소스를 매번 새로 컴파일합니다. 성공하면 같은 폴더에 **PickUrFont.exe**가 생기고 글꼴 선택 창이 열립니다.
3. 이후 실행 파일만 열어도 됩니다. 빌드만 하려면 이 폴더의 PowerShell에서 다음 명령을 실행합니다.

```powershell
.\BUILD_AND_RUN.cmd --build-only
```

빌드에는 일반 사용자 권한이면 충분합니다. 파일을 다른 곳으로 옮길 때는 동봉 글꼴을 열 수 있도록 실행 파일과 fonts, chrome-profile 폴더를 함께 옮기세요. Chrome에 등록한 확장 폴더는 같은 위치에 두세요. 빌드할 때 실행 중인 이전 PickUrFont가 같은 경로의 파일을 사용 중이라면 창을 닫고 다시 빌드하세요.

## 글꼴 내려받기

1. **받을 글꼴**에서 서체를 선택합니다. 이미 설치된 항목은 위쪽 설치 목록에서도 선택됩니다.
2. **다운로드 · 설치 창**을 누릅니다. 검증된 캐시가 있으면 오프라인으로 열고, 없으면 공식 배포처에서 Regular 파일 한 개를 받습니다. 받는 중에는 같은 버튼으로 취소할 수 있습니다.
3. Windows 글꼴 미리보기에서 **설치**를 누릅니다. 목록에 바로 나타나지 않으면 앱의 **설정 다시 확인**을 누르세요. PC 대체 규칙을 사용하려면 저장된 파일을 우클릭해 **모든 사용자용으로 설치**를 선택하세요. 설치와 Windows 또는 Chrome에 적용하는 동작은 개별적으로 선택합니다.

| 내려받을 서체 | 버전 | 파일 |
|---|---|---|
| Pretendard Regular | 1.3.9 | Pretendard-Regular.otf |
| Spoqa Han Sans Neo Regular | 3.2.1 · 서브셋 | SpoqaHanSansNeo-Regular.ttf |
| Noto Sans CJK KR Regular | 2.004 | NotoSansCJKkr-Regular.otf |
| Noto Serif CJK KR Regular | 2.003 | NotoSerifCJKkr-Regular.otf |

저장 위치는 `%LOCALAPPDATA%\PickUrFont\Downloads`입니다. 탐색기 주소창에 붙여넣으면 됩니다. 각 파일은 HTTPS로 받아 크기와 SHA-256을 검사한 후 최종 파일명으로 저장합니다. 설치 후 원하는 시점에 다운로드 사본을 삭제할 수 있습니다. 기존 Noto 글꼴 버튼과 동봉 폴더는 인터넷 연결 없이도 사용할 수 있습니다.

맑은 고딕, Segoe UI, Segoe UI Variable을 고르면 **Windows 글꼴 설정**을 열 수 있습니다. Windows에 포함된 기본 서체는 운영체제에서 관리합니다.

[공식 Pretendard](https://github.com/orioncactus/pretendard) · [공식 Spoqa Han Sans](https://github.com/spoqa/spoqa-han-sans) · [공식 Noto CJK](https://github.com/notofonts/noto-cjk)

## Windows 기본 글꼴로 초기화

**Windows 기본 글꼴로 초기화…**를 누르면 계정의 창 제목, 작은 제목, 메뉴, 상태 표시줄, 메시지, 아이콘 레이블에 돌아갈 글꼴을 미리 보여줍니다. 확인하면 현재 Windows 시각 스타일의 기본 글꼴 이름을 해당 항목에 저장하고, 세션에 반영해 다시 읽습니다. 기존 항목의 크기와 굵기는 유지합니다. 테마가 값을 주지 않는 항목은 한국어 표시 환경에서 맑은 고딕, 그 밖의 환경에서 Segoe UI를 제안하며 확인창에서 값을 볼 수 있습니다.

이 PC에서 Segoe UI 또는 Segoe UI Variable 대체값이 발견되면 두 이름에 대한 대체값을 해제합니다. 관리자 승인은 PC 변경 단계에서만 요청합니다. 다른 관리자 계정으로 승인해도 계정 글꼴 변경은 버튼을 누른 원래 사용자 창에서 수행합니다. 관리자 승인을 취소하면 계정 설정 변경도 중단합니다. PC 변경 후 계정 쓰기 오류가 발생하면 완료된 범위를 표시합니다. 다시 초기화하거나 ‘PC 대체 규칙 복원’을 사용할 수 있습니다.

**원래 값 복원**은 최초 백업 시점의 개인 설정으로 돌아갑니다. **기본 글꼴로 초기화**는 백업이 없어도 동작합니다. 기존 최초 백업을 유지하며, 백업이 없는 범위는 처음 초기화로 값이 바뀌기 직전에 백업합니다. 미리 설치한 서체는 계속 사용할 수 있습니다. Chrome 프로필은 확장의 **확장이 적용한 값 해제**, Windhawk 시작 메뉴는 추가한 규칙 두 개를 제거하고 저장하세요. 이미 실행 중인 앱이 종전 글꼴을 표시하면 해당 앱을 다시 여세요.

## 파일 선택 창만 바뀔 때

파일 선택 창의 목록, Windows 시작 메뉴, Chrome 프로필은 서로 다른 경로로 글꼴을 정합니다. 상단의 GDI 시험은 PickUrFont 프로세스가 선택한 서체를 표시합니다. 다른 프로세스의 글꼴을 측정하려면 해당 화면에서 확인해야 합니다.

### Chrome 프로필의 웹 글꼴

가장 간단한 방법은 해당 프로필에서 주소창에 `chrome://settings/fonts`를 입력하고 표준·세리프·산세리프에 원하는 글꼴을 선택하는 것입니다. 한글·라틴·언어 미지정 설정을 함께 바꾸고 원래 값으로 되돌리려면 동봉 확장을 사용하세요.

1. ZIP을 계속 보관할 경로에 압축 해제합니다. PickUrFont의 **Chrome 프로필 확장 폴더**를 누르면 사용할 폴더가 열립니다.
2. 적용할 Chrome 프로필에서 `chrome://extensions`를 열고 **개발자 모드 → 압축해제된 확장 프로그램을 로드**를 선택합니다. 방금 열린 **chrome-profile** 폴더 자체를 지정합니다. Windows 앱의 빌드와 별도로 프로필당 한 번 등록합니다.
3. 확장 옵션에서 **Noto Sans CJK KR**, **Noto Serif CJK KR** 또는 다른 설치 글꼴을 고른 뒤 **웹 글꼴 적용**을 누릅니다. 옵션은 확장 아이콘을 눌러 다시 열 수 있습니다. Noto가 목록에 없으면 fonts 폴더의 해당 OTF를 Windows에 설치하고 Chrome을 완전히 종료한 뒤 다시 여세요.
4. 표는 Chrome이 돌려준 값을 표시합니다. **한글·영문 비교 페이지 열기**에서 표준·세리프·산세리프의 변화를 확인하세요. 이미 열려 있던 페이지에서는 새로고침하세요.
5. **확장이 적용한 값 해제**를 누르면 Chrome이 보관한 기존 프로필 설정이 다시 드러납니다. 확장은 글꼴 설정과 표시 언어 저장에 필요한 권한을 사용합니다. 변경이 제한된 항목은 결과에 따로 표시합니다.

확장은 공통(Zyyy)·한글(Hang)·라틴(Latn)의 표준, 세리프, 산세리프 9개 항목을 다룹니다. 고정폭을 쓰는 코드, 자체 서체를 지정한 사이트, Chrome의 탭·주소창·프로필 아이콘 메뉴는 서로 별개입니다. 특정 웹페이지에서 사용한 실제 서체는 개발자 도구의 **Elements → Computed → Rendered Fonts**로 확인할 수 있습니다.

[Chrome 글꼴 API](https://developer.chrome.com/docs/extensions/reference/api/fontSettings) · [Chrome 로컬 확장 설치](https://developer.chrome.com/docs/extensions/get-started/tutorial/hello-world) · [Rendered Fonts 확인](https://developer.chrome.com/docs/devtools/css/reference/#fonts)

### Windows 키로 여는 시작 메뉴

Windows 기본 개인 설정에는 시작 메뉴의 글꼴 패밀리를 고르는 항목이 없습니다. 별도 도구를 사용하려면 **Windhawk → Mods → Windows 11 Start Menu Styler**를 설치하고 아래와 같이 설정하세요. Windows 앱은 설치된 글꼴을 고른 뒤 **시작 메뉴용 Windhawk 규칙**을 눌러 같은 방법을 확인할 수 있습니다. 두 도구의 설정은 각각 관리합니다.

1. 모드의 **Settings → Control styles**에서 아래 두 항목을 순서대로 추가합니다. 이미 개인 설정이 있다면 두 항목을 추가할 위치에서 같은 속성을 덮어쓰는 규칙이 있는지 확인하세요.
2. **Save settings** 후 Windows 키로 시작 메뉴를 다시 열어 고정된 앱 이름과 전원 아이콘을 확인합니다. Windows 업데이트로 컨트롤 구조가 달라지면 모드 설명의 해당 빌드 안내를 참고하세요.
3. 되돌리려면 추가한 두 항목을 제거하고 저장하세요.

| 순서 | Target | Styles |
|---|---|---|
| 1 | `TextBlock` | `FontFamily=Noto Sans CJK KR` |
| 2 | `FontIcon > Grid > TextBlock` | `FontFamily=Segoe Fluent Icons` |

첫 줄에는 Windows에 설치된 다른 글꼴 이름을 넣어도 됩니다. 두 번째 줄은 글자로 그린 아이콘의 모양을 유지합니다. 검색어를 입력한 뒤 나타나는 웹 기반 검색 결과에는 별도의 서식이 쓰일 수 있습니다.

[Windows 시작 메뉴 개인 설정](https://support.microsoft.com/ko-kr/windows/experience/personalization/customize-the-windows-start-menu) · [Windows 11 Start Menu Styler](https://windhawk.net/mods/windows-11-start-menu-styler) · [제작자의 글꼴 설정 예시](https://github.com/ramensoftware/windows-11-start-menu-styling-guide#change-the-font-and-text-color)

## 어느 컴파일러를 쓰나요?

- Windows x64용 MSVC와 Windows SDK가 설치되어 있으면 cl.exe가 /TC 옵션으로 C를 컴파일하고 rc.exe가 대화상자, 아이콘과 매니페스트를 빌드합니다. Visual Studio 설치 관리자에서 해당 구성 요소를 포함한 워크로드의 이름은 ‘C++를 사용한 데스크톱 개발’입니다.
- 사용할 수 있는 MSVC 환경이 없으면 Alpha에서 이전에 실행한 PickUrFont 0.2.2 또는 0.2.1의 TinyCC를 찾습니다. 찾으면 오프라인으로 빌드합니다.
- 두 경로가 모두 없으면 첫 실행 시 GNU Savannah에서 Windows x64용 TinyCC 0.9.27을 내려받습니다. ZIP의 SHA-256을 검증한 뒤 이 프로젝트의 build/tools에 보관합니다. 이후에는 보관한 복사본을 사용하며 시스템 PATH를 변경하지 않습니다.
- TinyCC 경로에서는 동봉한 스크립트가 .rc, 아이콘과 매니페스트를 읽어 리소스 오브젝트를 생성합니다. Windows Script Host의 JScript로 실행하며, 사용 가능한 경우 Node.js도 지원합니다. 새 종류의 대화상자 컨트롤을 추가할 때는 이 프로젝트 전용 변환기에도 추가하거나 Windows SDK로 빌드하세요.

## 편집할 파일

| 파일 | 내용 |
|---|---|
| source/font_download.c, source/font_download.h | 다운로드 목록, 공식 URL과 검증값, 스트리밍 수신과 캐시 관리 |
| source/PickUrFont.c | 글꼴 열거, 미리보기, 레지스트리 백업과 복원, Win32 세션 반영, GDI 글꼴 진단 |
| source/PickUrFont.rc, source/ids.h | 창 배치, 버튼 이름과 컨트롤 ID |
| artwork/PickUrFont.png | 아이콘 원본 이미지 (1254 × 1254) |
| source/PickUrFont.ico, chrome-profile/icons/ | Windows용 다중 해상도 아이콘과 Chrome용 PNG |
| source/ui_text.h | Windows 앱의 영어·한국어 문자열 |
| source/PickUrFont.manifest | Windows 응용 프로그램 매니페스트 |
| chrome-profile/ | Chrome 확장 및 한글·영문 비교 페이지 |
| source/tests/test.c | 모의 레지스트리·세션 회귀 검사 |
| BUILD_AND_RUN.cmd | 컴파일러 검색, 리소스 빌드, C 빌드, 실행 |

빌드 성공 로그는 build/last-build.txt에 저장합니다. 오류가 발생하면 해당 시도에 대한 로그 경로를 창에 표시합니다. 앱의 백업은 각 범위의 Software/PickUrFont/Native2/Baseline에 저장되어 기존 0.2.x 버전과 호환됩니다. 실행 후 ‘저장값을 세션에 반영’은 현재 계정의 Win32 글꼴에 작동합니다. 각 앱이 자체 지정한 글꼴을 사용할 수도 있습니다.

앱의 라이선스는 LICENSE.txt, 글꼴은 fonts/OFL.txt에 있습니다. tools/tinycc/include/stddef.h는 TinyCC 0.9.27 배포 소스에서 가져왔습니다. 관련 라이선스는 tools/tinycc/COPYING.txt에 있습니다.

[Microsoft 빌드 도구 설명](https://learn.microsoft.com/en-us/cpp/build/building-on-the-command-line) · [TinyCC](https://bellard.org/tcc/) · [다운로드 해시 출처](https://github.com/ScoopInstaller/Main/blob/master/bucket/tcc.json)
