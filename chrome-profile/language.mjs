const strings = {
  optionsTitle: ["Chrome profile fonts · PickUrFont", "Chrome 프로필 글꼴 · PickUrFont"],
  heading: ["Chrome profile fonts", "Chrome 프로필 글꼴"],
  intro: ["Choose default web fonts for this Chrome profile. Sites can specify their own fonts. Chrome manages the fonts in its tabs and profile menu.", "이 프로필에서 기본 글꼴을 사용하는 웹페이지에 적용됩니다. 사이트에서 자체 글꼴을 지정할 수 있습니다. Chrome의 탭 제목과 프로필 메뉴는 브라우저에서 관리합니다."],
  font: ["Installed font", "설치된 글꼴"],
  apply: ["Apply web fonts", "웹 글꼴 적용"],
  restore: ["Clear extension settings", "확장이 적용한 값 해제"],
  loading: ["Reading the profile settings…", "프로필 설정을 읽는 중입니다."],
  table: ["Current settings reported by Chrome", "Chrome이 보고한 현재 설정"],
  script: ["Script", "문자 체계"],
  standard: ["Standard", "표준"],
  serif: ["Serif", "세리프"],
  sansserif: ["Sans serif", "산세리프"],
  Zyyy: ["Common", "공통"],
  Hang: ["Hangul", "한글"],
  Latn: ["Latin", "라틴"],
  footer: ["Clearing restores Chrome’s underlying profile preferences. Monospace fonts are managed separately.", "해제하면 Chrome이 보관한 기존 프로필 설정을 다시 사용합니다. 고정폭 글꼴은 별도로 관리됩니다."],
  compareLink: ["Open the Korean and English sample page", "한글·영문 비교 페이지 열기"],
  defaultFont: ["Chrome default", "Chrome 기본값"],
  restricted: ["restricted", "변경 제한"],
  otherExtension: ["another extension", "다른 확장"],
  changing: ["Updating settings…", "설정 변경 중…"],
  cleared: ["Cleared", "해제 확인"],
  applied: ["Applied", "적용 확인"],
  skipped: ["Skipped (managed by policy or another extension)", "건너뜀 (정책 또는 다른 확장에서 관리)"],
  failed: ["Could not verify", "확인 실패"],
  stillOwned: ["The override is still active after clearing.", "해제 후에도 확장 설정이 남아 있습니다."],
  mismatch: ["The font read back from Chrome differs from the selection.", "다시 읽은 글꼴이 선택값과 다릅니다."],
  checkFailed: ["Could not verify the current settings.", "현재 설정을 확인하지 못했습니다."],
  refreshFailed: ["Could not refresh the settings.", "설정을 새로고침하지 못했습니다."],
  choose: ["Choose a font to apply.", "적용할 글꼴을 선택하세요."],
  empty: ["Chrome returned an empty list of installed fonts.", "Chrome의 설치 글꼴 목록이 비어 있습니다."],
  readFailed: ["Could not read Chrome’s font settings.", "Chrome 글꼴 설정을 읽지 못했습니다."],
  saveFailed: ["Language changed for this page. Could not save the preference.", "이 페이지의 언어를 변경했습니다. 언어 설정을 저장하지 못했습니다."],
  sampleTitle: ["Font samples · PickUrFont", "글꼴 비교 · PickUrFont"],
  sampleHeading: ["Compare web fonts", "웹 글꼴 비교"],
  sampleIntro: ["Refresh this page after applying or clearing fonts. Each group shows standard, serif, then sans serif.", "확장에서 적용하거나 해제한 뒤 이 페이지를 새로고침하세요. 각 묶음은 표준, 세리프, 산세리프 순서입니다."],
  commonSample: ["Common · language unspecified", "공통 · 언어 지정 없음"],
  koSample: ["Korean", "한국어"],
  enSample: ["English", "영어"],
  monoSample: ["Monospace reference", "고정폭 대조군"],
  actionTitle: ["Open PickUrFont settings", "PickUrFont 글꼴 설정 열기"]
};

export function resolveLanguage(preference, browserLanguage) {
  if (preference === "ko" || preference === "en") return preference;
  return /^ko(?:-|$)/i.test(browserLanguage) ? "ko" : "en";
}
export function t(language, key) { return strings[key][language === "ko" ? 1 : 0]; }
export function browserDefault() { return resolveLanguage(null, chrome.i18n.getUILanguage()); }
export async function readLanguage() {
  const {uiLanguage} = await chrome.storage.local.get("uiLanguage");
  return resolveLanguage(uiLanguage, chrome.i18n.getUILanguage());
}
export function watchLanguage(callback) {
  chrome.storage.onChanged.addListener((changes, area) => {
    if (area === "local" && changes.uiLanguage)
      callback(resolveLanguage(changes.uiLanguage.newValue, chrome.i18n.getUILanguage()));
  });
}
export function translatePage(language) {
  document.documentElement.lang = language;
  for (const element of document.querySelectorAll("[data-text]")) {
    element.textContent = t(language, element.dataset.text);
    element.lang = language;
  }
}
