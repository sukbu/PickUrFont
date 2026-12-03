import {browserDefault, readLanguage, translatePage, watchLanguage} from "./language.mjs";

translatePage(browserDefault());
watchLanguage(translatePage);
translatePage(await readLanguage().catch(browserDefault));
