# UnlockTool CLI 2.1.0

## Build
Open `UnlockTool.sln` or `UnlockTool.slnx` in Visual Studio 2026 with the Desktop development with C++ workload and Windows 10 SDK. Select `Release | x64`, then build `UnlockToolCLI`.

## Menu
1. System information
2. Task Manager: process list, search, optional process termination
3. System cleanup: scan and confirm each category
4. Local users: read-only list
5. Diagnostics: registry parameter status and recent BugCheck events
6. Disks: volume information, optional CHKDSK `/scan`, Disk Management
7. IFEO scanner: read-only listing
8. Restore default Windows appearance
9. Bootloader recovery through BCDBoot

Select Russian or English at startup. The CLI runs as the current user (`asInvoker`). Start it from an elevated terminal when an operation requires administrator privileges. Do not run repair operations unless the target Windows installation and system partition have been identified correctly.

The CLI reuses the GUI project's existing module sources. It is a separate executable; it does not replace `UnlockTool.exe`.

## Validation status
The project files and source integration have been checked in the preparation archive. A native MSVC build and runtime test on Windows have not been performed in this environment. Run `Rebuild Solution` in Visual Studio before distributing.

## 2.1.0 New Year Update

The CLI now shows a festive startup banner. Existing commands and confirmation flows are unchanged.
