export const scripts = [
  {code: "Zyyy"},
  {code: "Hang"},
  {code: "Latn"}
];
export const families = ["standard", "serif", "sansserif"];
const owned = "controlled_by_this_extension";
const available = "controllable_by_this_extension";

export function readProfile(api) {
  return Promise.all(scripts.map(async ({code}) => Promise.all(
    families.map(genericFamily => api.getFont({script: code, genericFamily}))
  )));
}

// clearFont removes this extension's value, including an override temporarily
// hidden by another controller. Chrome retains the user's underlying preferences.
export async function updateProfile(api, fontId) {
  const result = {changed: 0, skipped: 0, failed: []};
  for (const {code} of scripts) {
    for (const genericFamily of families) {
      const key = {script: code, genericFamily};
      try {
        if (fontId === null) {
          await api.clearFont(key);
          const after = await api.getFont(key);
          if (after.levelOfControl === owned) {
            result.failed.push({...key, reason: "stillOwned"});
            continue;
          }
        } else {
          const before = await api.getFont(key);
          if (![available, owned].includes(before.levelOfControl)) {
            result.skipped++;
            continue;
          }
          await api.setFont({...key, fontId});
          const after = await api.getFont(key);
          if (after.levelOfControl !== owned || after.fontId !== fontId) {
            result.failed.push({...key, reason: "mismatch"});
            continue;
          }
        }
        result.changed++;
      } catch (error) {
        result.failed.push({...key, detail: error.message});
      }
    }
  }
  return result;
}
