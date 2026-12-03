import {readLanguage, t, watchLanguage} from "./language.mjs";

function setTitle(language) { return chrome.action.setTitle({title: t(language, "actionTitle")}); }
watchLanguage(setTitle);
chrome.runtime.onStartup.addListener(() => readLanguage().then(setTitle));
chrome.action.onClicked.addListener(() => chrome.runtime.openOptionsPage());
chrome.runtime.onInstalled.addListener(({reason}) => {
  readLanguage().then(setTitle);
  if (reason === "install") chrome.runtime.openOptionsPage();
});
