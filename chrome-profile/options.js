import {scripts, readProfile, updateProfile} from "./profile.mjs";
import {browserDefault, readLanguage, t, translatePage, watchLanguage} from "./language.mjs";

const api = chrome.fontSettings;
const list = document.querySelector("#font");
const languageSelect = document.querySelector("#language");
const status = document.querySelector("#status");
const apply = document.querySelector("#apply");
const restore = document.querySelector("#restore");
const values = document.querySelector("#values");
let language = browserDefault();
let busy = true;
let fonts = [];
let currentRows = [];
let statusMessage = () => t(language, "loading");

function enableControls() {
  list.disabled = busy || !fonts.length;
  apply.disabled = list.disabled || !list.value;
  restore.disabled = busy;
}

function showStatus(message) {
  statusMessage = message;
  status.textContent = message();
}

function renderTable() {
  values.replaceChildren();
  for (const [i, entries] of currentRows.entries()) {
    const tr = values.insertRow();
    const header = document.createElement("th");
    header.scope = "row";
    header.textContent = t(language, scripts[i].code);
    tr.append(header);
    for (const entry of entries) {
      const td = tr.insertCell();
      td.textContent = entry.fontId || t(language, "defaultFont");
      if (entry.levelOfControl === "not_controllable") td.append(" · " + t(language, "restricted"));
      if (entry.levelOfControl === "controlled_by_other_extensions") td.append(" · " + t(language, "otherExtension"));
    }
  }
}

function renderLanguage(next) {
  language = next;
  languageSelect.value = language;
  translatePage(language);
  renderTable();
  status.textContent = statusMessage();
}

function resultMessage(fontId, result) {
  const parts = [t(language, fontId === null ? "cleared" : "applied") + " " + result.changed + "/9."];
  if (result.skipped) parts.push(t(language, "skipped") + ": " + result.skipped + ".");
  if (result.failed.length) {
    const details = result.failed.map(failure => {
      const reason = failure.reason ? t(language, failure.reason) : failure.detail;
      return t(language, failure.script) + "/" + t(language, failure.genericFamily) + " (" + reason + ")";
    });
    parts.push(t(language, "failed") + ": " + details.join(", "));
  }
  return parts.join(" ");
}

async function change(fontId) {
  if (busy) return;
  busy = true;
  enableControls();
  showStatus(() => t(language, "changing"));
  try {
    await navigator.locks.request("pickurfont-profile-write", async () => {
      const result = await updateProfile(api, fontId);
      currentRows = await readProfile(api);
      renderTable();
      showStatus(() => resultMessage(fontId, result));
    });
  } catch (error) {
    showStatus(() => t(language, "checkFailed") + " " + error.message);
  } finally {
    busy = false;
    enableControls();
  }
}

languageSelect.disabled = true;
renderLanguage(await readLanguage().catch(browserDefault));
watchLanguage(renderLanguage);
languageSelect.disabled = false;
languageSelect.addEventListener("change", async () => {
  const next = languageSelect.value;
  renderLanguage(next);
  languageSelect.disabled = true;
  try { await chrome.storage.local.set({uiLanguage: next}); }
  catch { showStatus(() => t(language, "saveFailed")); }
  finally { languageSelect.disabled = false; }
});
apply.addEventListener("click", () => change(list.value));
restore.addEventListener("click", () => change(null));
list.addEventListener("change", enableControls);
window.addEventListener("focus", async () => {
  if (busy) return;
  try {
    const rows = await readProfile(api);
    if (!busy) { currentRows = rows; renderTable(); }
  } catch (error) { showStatus(() => t(language, "refreshFailed") + " " + error.message); }
});

try {
  currentRows = await readProfile(api);
  renderTable();
  fonts = (await api.getFontList()).filter(font => font.fontId);
  fonts.sort((a,b) => (a.displayName || a.fontId).localeCompare(b.displayName || b.fontId, language));
  for (const font of fonts) list.add(new Option(font.displayName || font.fontId, font.fontId));
  for (const candidate of [currentRows[0][0].fontId, "Noto Sans CJK KR"]) {
    if (fonts.some(f => f.fontId === candidate)) { list.value = candidate; break; }
  }
  showStatus(() => t(language, fonts.length ? "choose" : "empty"));
} catch (error) {
  showStatus(() => t(language, "readFailed") + " " + error.message);
} finally {
  busy = false;
  enableControls();
}
