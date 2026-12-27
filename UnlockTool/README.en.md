# UnlockTool 2.0.0 — Stable preparation

**Windows maintenance and recovery utility — C++ / Win32 / GDI+**

> This is a source candidate for UnlockTool 2.0.0 Stable, but it is not a final release yet: MSVC compilation and Windows runtime testing have not been performed. The internal `APP_VERSION` remains `1.2.0` until the stable release is ready, preserving compatibility with the current update checker.

This archive contains the Visual Studio source project. The original application structure is retained and additional modules are integrated.

## Open and build

1. Install **Visual Studio 2026** with **Desktop development with C++**.
2. Make sure the Windows 10 SDK is installed.
3. Open `UnlockTool.sln` or `UnlockTool.slnx`.
4. Select `Release` and `x64`.
5. Run **Build → Build Solution**.
6. Launch the resulting `UnlockTool.exe`. The project requests administrator privileges through its manifest.

The project uses toolset `v145` and C++20. `Win32` and `x64` configurations are available.

## Integrated sections

- **Task Manager:** process list, critical-process information, suspend/resume/terminate with critical-process protection, file-location context menu, and a shortcut to the Windows Startup tab.
- **Users:** the existing local-user management module.
- **Diagnostics:** System Information, SFC verification, Windows Services and Event Viewer.
- **Recovery:** Microsoft Store reset, Windows Update settings, SFC, DISM, CHKDSK, Advanced Startup / WinRE and UAC enablement with a `.reg` backup.
- **System Cleanup:** user temporary files, thumbnail cache, Recycle Bin and DNS cache. Recycle Bin cleanup is irreversible and requires confirmation.
- **BSOD Monitor:** BugCheck events from the System Event Log, Reliability Monitor/Event Viewer shortcuts, dump-folder access and TXT/HTML export. A new-event notification is shown when the app starts; startup launch can be enabled in Settings.
- **Registry:** Shell, Userinit, CmdLine, AppInit_DLLs, SetupType, EnableCursorSuppression and BootExecute. Registry value types are preserved; a persistent UTF-16 `.reg` backup is written before Registry-page changes under `%LocalAppData%\UnlockTool\RegistryBackups`.
- **Disk Manager:** volumes, file systems, capacity/free space, physical disk model, GPT/MBR style and SMART failure prediction when supported; CHKDSK, Disk Management and `manage-bde -status` shortcuts.
- **Settings:** Russian/English interface, notification/startup options, Update Checker for automatic and manual GitHub Releases checks, and application information.

## Stable preparation updates

- Unified Win32 and x64 configurations on C++20.
- Added live system CPU usage to the Home page.
- Reduced Task Manager responsiveness-check overhead by enumerating top-level windows once per process snapshot.
- Added persistent `.reg` backups before Registry-page edits and default repairs, plus a shortcut to open the backup folder. A failed backup cancels the requested change.
- Added confirmation before disabling a local account and improved protection for the signed-in account.
- Resolve BCDBoot and CMD through the Windows system directory; validate drive-letter input before CHKDSK and BitLocker commands.
- Added clearer action-launch feedback in several Diagnostics, Recovery, BSOD Monitor and Disk Manager flows.

## UI changes in 1.2.0

- The selected section icon plays a short animation only when navigating to that section.
- Navigating to the same section again replays its animation; hovering does not animate icons.
- Every animation returns to the icon's resting position and never loops continuously.
- Animations pause while the window is inactive or minimized; the existing animation setting is preserved.
- The application version, in-app version labels and documentation are synchronized to 1.2.0.

## Current limitations

- Source structure and project references were checked, but **this Linux environment cannot build or run a Win32 application**. A real Visual Studio rebuild and Windows testing on a separate system or VM are still required. This archive must not yet be treated as Stable.
- WinRE support is partial. Online SFC/DISM commands are blocked in WinRE to avoid servicing the recovery image by mistake. Automatic selection and servicing of an offline Windows installation are not implemented yet.
- Registry operations currently target the active `HKLM`, not an automatically loaded offline SYSTEM/SOFTWARE hive.
- Registry-page operations now save a persistent `.reg` backup before changing a value. This does not replace Windows testing of restore behavior across supported versions. UAC uses a separate `.reg` backup in the same folder.
- BSOD Monitor exports one aggregate TXT/HTML report. Per-incident reports, filters and persistent user sorting still need work.
- Disk health prediction is shown only when the drive and driver support the relevant IOCTL. Drive-letter changes open Windows Disk Management; BitLocker status runs `manage-bde`, while opening an encrypted volume delegates unlocking to Windows.
- Update Checker requires internet access and access to the GitHub API. Network errors do not block the application; updates are never downloaded or installed automatically.
- Full compatibility with Windows 10 1607, x86 and WinRE has not been confirmed separately.

## Project layout

- `UnlockTool/UnlockTool.vcxproj` — C++ project.
- `UnlockTool/UnlockTool.rc` and `UnlockTool/UnlockTool.ico` — application resources.
- `main.cpp` — main window, navigation and module integration.
- `UpdateChecker.*` — asynchronous check for the latest public GitHub Release.
- `RegistryRepair.*`, `RegistryPage.*` — registry functionality.
- `Cleanup.*` — cleanup operations.
- `TaskManager.*` — process management.
- `Users.*`, `UsersPage.*` — local users.
- `DiskManager.*`, `DiskManagerPage.*` — disks and volumes.
- `BSODMonitor.*`, `BSODMonitorPage.*` — BugCheck history.

Keep a current backup of important data before running recovery operations or changing system settings.

## CLI version

The solution now includes a separate **UnlockToolCLI** project that builds `UnlockToolCLI.exe`. The existing GUI project remains unchanged.

The CLI provides system information, process listing/search/termination, cleanup scan and confirmed cleanup, local-user listing, registry parameter diagnostics, recent BugCheck events, volume information and file-system scan, IFEO review, Windows appearance restoration, and guarded BCDBoot recovery. Russian and English are available at startup. The CLI uses `asInvoker`; administrative operations require launching it from an elevated terminal. Destructive or system-changing actions require explicit confirmation.

Build with **Release | x64** using **Build → Build Solution**, or build the CLI project independently.



## 2.1.0 — New Year Update

- Optional GUI snowfall with a persistent Settings toggle.
- Snow animation pauses while the window is inactive or minimized.
- Festive CLI startup banner and synchronized 2.1.0 version metadata.
- Native MSVC build and Windows runtime validation are required before release.
