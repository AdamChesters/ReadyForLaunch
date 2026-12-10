# Changelog

## 0.2.0-alpha.7 - 10 December 2026

- Click an app's name to start it straight away, even when ReadyForLaunch shows it as running.
- Updated Dear ImGui from 1.92.8 to 1.93.1. The look is unchanged, except that the section bars in the app editor are slightly shorter.

## 0.2.0-alpha.6 - 30 November 2026

- Feedback / Support: new Discord invite link (the old invite had expired).
- Feedback / Support: PayPal removed from the support options; GitHub Sponsors and Buy Me a Coffee remain.

## 0.2.0-alpha.5 - 26 November 2026

- Each app row now has a GO tick and a Stop tick. Untick Stop to leave an app running when you press Stop.
- A failed app can be edited during the session, then retried.
- Apps that need administrator rights now show the Windows approval prompt instead of failing with "requires elevation".
- When Stop cannot finish (an app ignores it or cannot be identified), the Stop button becomes Reset, which clears the session without closing anything.

## 0.2.0-alpha.4 - 17 October 2026

- Renamed PSVR2SimShaker to its new name, dcs2psvr2-shaker, in credits, the Help sample profile and the user guide.
- Plainer Help and guide wording for the original concept mockup.
- README support section now uses image buttons, with cleaned image metadata.

## 0.2.0-alpha.3 - 17 October 2026

- A failed app no longer holds up the launch sequence. Its row shows Failed, Status says what happened, and later apps launch as scheduled.
- Fixed a delayed app staying "Blocked" when the previous app started and then exited. Delays now count from the previous launch attempt.
- Fixed a dependent group waiting forever on an app that started and then exited normally.
- Updated Feedback / Support to the shared support component 2.0.0: Support wording, a row of Discord, Reddit, GitHub, LinkedIn and AdamCh.com buttons, and the Feedback form beside Check for updates.
- Updated the README support section to match.

## 0.2.0-alpha.2 - 5 October 2026

- Added a prominent Feedback / Donate button with ReadyForLaunch artwork and support information.
- Added Discord, donation and project links, with access to the existing updater.
- Standardized the bundled support panel and donation links in `/donate` and the README.
- Added feedback submission identifying ReadyForLaunch and the app version, without logs.


## 0.2.0-alpha.1 — 9 September 2026

- Add Help with the concept mockup, a scrollable Status window, and live app status lights.
- Skip detected running apps and show a warning instead of launching another instance.
- Add On GO to every row and preserve group dependencies when rows move or are disabled.
- Add Rename, Copy from, Copy to, and Delete to profile context menus; fix duplicate-name hover conflicts.
- Keep Running apps first, followed by Steam, Installed apps, and Browse EXE.
- Use stable launchers for Discord/Squirrel versioned installations and track their actual app process.
- Add Open target folder to app menus.
- Remove Emergency stop. Stop requests graceful closure of identified session apps, including reused instances.
- Add the GitHub updater adapted from PSVR2SimShaker (now dcs2psvr2-shaker), per-user installer, and version display at the top.
- Add the ReadyForLaunch icon, subtitle, alpha notices, and improved display scaling.
- Migrate first-preview settings to schema 2; preserve profiles during installation and updates.
- Adopt GPL-3.0 with attribution for reused updater code.

## 0.1.0 — 8 September 2026

Initial private Windows preview: app discovery, profiles, groups, dependencies, scheduler, and native UI.
