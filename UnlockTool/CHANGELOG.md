# Changelog

## 2.0.0 Stable preparation — source updates (not yet a release)

### Reliability and safety
- Unified Win32 and x64 project configurations on the C++20 language standard.
- Added a persistent UTF-16 `.reg` backup before Registry-page edits and default-value repairs; backups are stored under `%LocalAppData%\UnlockTool\RegistryBackups`.
- Added a shortcut to open the Registry backup folder.
- Added a confirmation prompt before disabling a local account and improved protection for the currently signed-in account.
- Tightened local-account password input validation.
- Resolved `bcdboot.exe` and `cmd.exe` through the Windows system directory instead of relying on executable search paths.
- Validated drive-letter inputs before launching CHKDSK and BitLocker status commands.
- Improved Registry backup-file write error handling.

### Monitoring and feedback
- Added live system CPU usage to the Home page.
- Reduced process responsiveness-check overhead by enumerating top-level windows once per process snapshot instead of once per process.
- Added clearer status feedback for several Diagnostics, Recovery, BSOD and Disk Manager actions.

### Validation status
- Source and project-file checks only. MSVC compilation and Windows runtime testing have not been performed; this is not yet a Stable release.

## 2.0.0 Preview — UI and animation pass

### Interface
- Added subtle vertical gradients to the sidebar, header, buttons and cards.
- Added low-alpha panel elevation and a restrained highlight edge.
- Refined the brand tile and metric cards while keeping the existing dark-blue visual identity.
- Added a smoothly moving active-section rail in the sidebar.
- Added animated navigation hover states; hover motion does not replay the one-shot icon animation.
- Improved page-entry easing with a smaller diagonal slide.

### Animation settings
- Added a persistent animation-speed preference: Slow, Normal and Fast.
- Animation speed applies to page transitions, navigation icons, the active-section rail and hover states.
- Disabling animations returns the interface to static navigation/hover states and stops the animation timer.
- Animations remain paused while the window is inactive or minimized.

### Compatibility and scope
- Preserved Win32 + GDI+, C++20 and the existing domain modules.
- Kept the published version value at 1.2.0 for update-check compatibility; the interface labels this development build as 2.0.0 Preview.
- This is a UI preview, not the completed 2.0.0 feature release.
- MSVC build and runtime testing are still required in Visual Studio on Windows.


## 1.2.0 — 2026-11-18

### Interface
- Refined navigation icon animation behavior: icons animate only when their section is opened.
- Removed continuous hover-triggered icon motion.
- Added one-shot transitions that return icons to their normal resting state.
- Paused in-progress animations while the window is inactive or minimized.
- Kept the existing Win32 + GDI+ rendering path and Russian/English interface.

### Project
- Updated the application version and in-app version labels to 1.2.0.
- Updated Russian and English build documentation.
- Preserved existing page logic and domain modules.

## Previous development notes

The following entries are retained from the supplied source archive and describe earlier feature work.


## 2.0.1 — 2026-11-11

- Added asynchronous Update Checker using the public GitHub Releases API.
- Added manual update checks and a setting to enable or disable automatic checks at startup.
- Added release version comparison, release notes display and a link to the GitHub release page; downloading and installation remain user-controlled.

## 2.0.0 — 2026-11-10

- Expanded RegistryRepair to six typed parameters, including EnableCursorSuppression.
- Corrected typed registry writes for REG_DWORD and added a Windows Setup guard for SetupType/CmdLine.
- Added Recycle Bin cleanup and DNS resolver cache flushing.
- Added process context actions and a Windows Startup tab shortcut.
- Connected Diagnostics and Recovery shortcuts, including guarded WinRE behavior and UAC enablement with a `.reg` backup.
- Added BugCheck Event Log history, startup notifications, and TXT/HTML report export.
- Added a Disk Manager page with volume, file-system, disk-model, partition-style and supported health-prediction information.
- Fixed GUI subsystem configuration, UTF-8 compiler options, and the project icon path.
- Added classic `.sln` alongside `.slnx`, plus Russian and English build documentation.


## Visual polish
- Replaced the sidebar's inconsistent Unicode symbols with custom vector icons drawn by GDI+.
- Each navigation icon now has its own hover animation instead of sharing one horizontal pulse.
- Refined active navigation styling and the application brand mark.


## 2.0.0 Stable preparation — CLI project

- Added a separate `UnlockToolCLI` Visual Studio project and `UnlockToolCLI.exe` target.
- Reused the existing system modules; the GUI project and its entry point remain unchanged.
- Added RU/EN console selection, privilege detection, per-action confirmations, and a review-only IFEO scanner.
- CLI coverage includes system overview, processes, cleanup, local users, registry diagnostics, BSOD history, volumes, appearance restoration, and guarded bootloader recovery.
- MSVC build and Windows runtime validation are still required before calling the package Stable.


## [2.1.0] — New Year Update

- Synchronized the GUI release-check version and displayed build version to `2.1.0`.
- Added subtle GDI+ snowfall over the interface.
- Added a persistent snowfall ON/OFF setting in GUI Settings (`General\Snow`).
- Pauses snowfall while the window is inactive or minimized.
- Added a festive startup banner to the CLI.
- Cleanup now aborts file deletion if directory traversal is incomplete, avoiding a misleading partial cleanup.
- Disk model strings are converted with bounded reads from the device descriptor.
- Updated project documentation.

### Validation
- Source and project-file review performed.
- Native MSVC build and Windows runtime tests remain required.
