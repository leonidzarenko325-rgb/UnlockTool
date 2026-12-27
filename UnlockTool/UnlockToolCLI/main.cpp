#include <Windows.h>
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <limits>
#include <algorithm>
#include <sstream>
#include <locale>
#include <io.h>
#include <fcntl.h>
#include <cwctype>

#include "../UnlockTool/TaskManager.h"
#include "../UnlockTool/Cleanup.h"
#include "../UnlockTool/Users.h"
#include "../UnlockTool/DiskManager.h"
#include "../UnlockTool/RegistryRepair.h"
#include "../UnlockTool/BootloaderRepair.h"
#include "../UnlockTool/AppearanceRepair.h"
#include "../UnlockTool/BSODMonitor.h"
#include "../UnlockTool/DebuggerDetector.h"

namespace
{
    bool g_english = false;

    bool IsAdmin()
    {
        BOOL isMember = FALSE;
        SID_IDENTIFIER_AUTHORITY authority = SECURITY_NT_AUTHORITY;
        PSID administrators = nullptr;
        if (!AllocateAndInitializeSid(&authority, 2,
            SECURITY_BUILTIN_DOMAIN_RID, DOMAIN_ALIAS_RID_ADMINS,
            0, 0, 0, 0, 0, 0, &administrators))
            return false;
        CheckTokenMembership(nullptr, administrators, &isMember);
        FreeSid(administrators);
        return isMember == TRUE;
    }

    std::wstring Tr(const wchar_t* ru, const wchar_t* en)
    {
        return g_english ? en : ru;
    }

    void Pause()
    {
        std::wcout << L"\n" << Tr(L"Нажмите Enter для продолжения...", L"Press Enter to continue...");
        std::wstring ignored;
        std::getline(std::wcin, ignored);
    }

    int ReadChoice()
    {
        std::wstring line;
        if (!std::getline(std::wcin, line))
            return -1;
        try { return std::stoi(line); }
        catch (...) { return -1; }
    }

    bool Confirm(const std::wstring& prompt)
    {
        std::wcout << prompt << (g_english ? L" [y/N]: " : L" [д/Н]: ");
        std::wstring answer;
        std::getline(std::wcin, answer);
        if (answer.empty()) return false;
        wchar_t c = static_cast<wchar_t>(std::towlower(answer[0]));
        return g_english ? c == L'y' : (c == L'д' || c == L'y');
    }

    std::wstring ReadLine(const std::wstring& prompt)
    {
        std::wcout << prompt;
        std::wstring value;
        std::getline(std::wcin, value);
        return value;
    }

    std::wstring FormatBytes(unsigned long long bytes)
    {
        const wchar_t* units[] = { L"B", L"KB", L"MB", L"GB", L"TB" };
        double value = static_cast<double>(bytes);
        int unit = 0;
        while (value >= 1024.0 && unit < 4) { value /= 1024.0; ++unit; }
        std::wostringstream out;
        out << std::fixed << std::setprecision(unit ? 1 : 0) << value << L' ' << units[unit];
        return out.str();
    }

    void ShowSystem()
    {
        // Report stable system facts without relying on deprecated version APIs.
        SYSTEM_INFO si{};
        GetNativeSystemInfo(&si);
        wchar_t windows[MAX_PATH]{};
        GetWindowsDirectoryW(windows, MAX_PATH);
        MEMORYSTATUSEX mem{};
        mem.dwLength = sizeof(mem);
        GlobalMemoryStatusEx(&mem);

        std::wcout << L"\n=== " << Tr(L"Система", L"System") << L" ===\n";
        std::wcout << Tr(L"Каталог Windows: ", L"Windows directory: ") << windows << L"\n";
        std::wcout << Tr(L"Архитектура: ", L"Architecture: ")
            << (si.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_AMD64 ? L"x64" :
                si.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_ARM64 ? L"ARM64" : L"x86") << L"\n";
        std::wcout << Tr(L"ОЗУ всего: ", L"Total RAM: ") << FormatBytes(mem.ullTotalPhys) << L"\n";
        std::wcout << Tr(L"ОЗУ свободно: ", L"Available RAM: ") << FormatBytes(mem.ullAvailPhys) << L"\n";
        std::wcout << Tr(L"Права администратора: ", L"Administrator: ")
            << (IsAdmin() ? Tr(L"Да", L"Yes") : Tr(L"Нет", L"No")) << L"\n";
        std::wcout << Tr(L"Версия Windows доступна через системные API; точная версия не запрашивается устаревшим GetVersionEx.",
                         L"Windows version is intentionally not inferred from legacy GetVersionEx.") << L"\n";
    }

    void Processes()
    {
        auto processes = TaskManager::GetProcesses();
        std::wcout << L"\n" << Tr(L"Процессов: ", L"Processes: ") << processes.size() << L"\n";
        std::wcout << std::left << std::setw(8) << L"PID" << std::setw(34) << Tr(L"Имя", L"Name")
                   << std::setw(13) << L"RAM" << L"CPU\n";
        for (const auto& p : processes)
        {
            std::wcout << std::left << std::setw(8) << p.pid
                << std::setw(34) << p.name.substr(0, 32)
                << std::setw(13) << (p.memoryAvailable ? FormatBytes(p.memoryUsage) : L"—");
            if (p.cpuAvailable) std::wcout << std::fixed << std::setprecision(1) << p.cpuUsage << L"%";
            else std::wcout << L"—";
            std::wcout << L"\n";
        }

        if (Confirm(Tr(L"Найти процесс по имени?", L"Search for a process?")))
        {
            auto query = ReadLine(Tr(L"Имя или часть имени: ", L"Name or part of name: "));
            auto found = TaskManager::SearchProcesses(processes, query);
            for (const auto& p : found)
                std::wcout << p.pid << L"  " << p.name << L"  " << p.exePath << L"\n";
            if (found.empty()) std::wcout << Tr(L"Совпадений нет.\n", L"No matches.\n");
        }

        if (Confirm(Tr(L"Завершить процесс по PID?", L"End a process by PID?")))
        {
            auto text = ReadLine(L"PID: ");
            DWORD pid = 0;
            try { pid = static_cast<DWORD>(std::stoul(text)); } catch (...) {}
            if (pid == 0) { std::wcout << Tr(L"Некорректный PID.\n", L"Invalid PID.\n"); return; }
            if (Confirm(Tr(L"Подтвердите завершение процесса. Несохранённые данные могут быть потеряны.",
                           L"Confirm process termination. Unsaved data may be lost.")))
                std::wcout << (TaskManager::EndProcess(pid) ? Tr(L"Процесс завершён.\n", L"Process ended.\n")
                                                           : Tr(L"Не удалось завершить процесс.\n", L"Could not end process.\n"));
        }
    }

    void RunCleanup()
    {
        auto items = Cleanup::GetCleanupItems();
        std::wcout << L"\n=== " << Tr(L"Очистка", L"Cleanup") << L" ===\n";
        for (size_t i = 0; i < items.size(); ++i)
        {
            auto& item = items[i];
            std::wcout << L"\n" << (i + 1) << L". " << item.name << L"\n";
            if (!Cleanup::ScanItem(item))
            {
                std::wcout << Tr(L"Не удалось просканировать категорию.\n", L"Could not scan this category.\n");
                continue;
            }
            std::wcout << Tr(L"Объём: ", L"Size: ") << FormatBytes(item.size)
                      << L"; " << Tr(L"файлов: ", L"files: ") << item.filesCount << L"\n";
            if (item.type == Cleanup::CleanupType::DnsCache)
                std::wcout << Tr(L"Размер DNS-кэша не предоставляется Windows API.\n",
                                 L"Windows does not expose DNS cache size through this API.\n");
            if (Confirm(Tr(L"Очистить эту категорию?", L"Clean this category?")))
            {
                if (Cleanup::CleanItem(item))
                    std::wcout << Tr(L"Операция выполнена.\n", L"Operation completed.\n");
                else
                    std::wcout << Tr(L"Очистка не выполнена полностью.\n", L"Cleanup did not complete successfully.\n");
            }
        }
    }

    void UsersList()
    {
        std::vector<Users::UserInfo> users;
        NET_API_STATUS status = Users::GetUsers(users);
        if (status != NERR_Success)
        {
            std::wcout << Tr(L"Не удалось получить список пользователей. Код: ",
                             L"Could not retrieve users. Status: ") << status << L"\n";
            return;
        }
        std::wcout << L"\n=== " << Tr(L"Локальные пользователи", L"Local users") << L" ===\n";
        for (const auto& u : users)
            std::wcout << L"• " << u.username << (u.fullName.empty() ? L"" : L" — " + u.fullName)
                       << (u.disabled ? Tr(L" [отключён]", L" [disabled]") : L"") << L"\n";
    }

    void Diagnostics()
    {
        RegistryRepair::Parameter params[] = {
            RegistryRepair::Parameter::Shell, RegistryRepair::Parameter::Userinit,
            RegistryRepair::Parameter::CmdLine, RegistryRepair::Parameter::AppInitDlls,
            RegistryRepair::Parameter::SetupType, RegistryRepair::Parameter::CursorSuppression,
            RegistryRepair::Parameter::BootExecute
        };
        std::wcout << L"\n=== " << Tr(L"Проверка параметров реестра", L"Registry parameter check") << L" ===\n";
        for (auto p : params)
        {
            RegistryRepair::ParameterInfo info{};
            if (RegistryRepair::ReadParameter(p, info))
                std::wcout << info.name << L": " << info.currentValue
                    << L"  [" << (info.matchesExpected ? Tr(L"OK", L"OK") : Tr(L"Проверить", L"Review")) << L"]\n";
            else
                std::wcout << RegistryRepair::GetParameterInfo(p).name
                    << L": " << Tr(L"недоступно", L"unavailable") << L"\n";
        }

        std::wcout << L"\n=== " << Tr(L"История BSOD", L"BSOD history") << L" ===\n";
        auto incidents = BSODMonitor::GetIncidents(15);
        if (incidents.empty()) std::wcout << Tr(L"Записи не найдены или журнал недоступен.\n",
                                                 L"No incidents found or event log unavailable.\n");
        for (const auto& incident : incidents)
            std::wcout << incident.timestamp << L" | " << incident.bugcheckCode << L" | "
                       << incident.provider << L"\n";
    }

    void Disks()
    {
        auto volumes = DiskManager::EnumerateVolumes();
        std::wcout << L"\n=== " << Tr(L"Диски и тома", L"Disks and volumes") << L" ===\n";
        for (size_t i = 0; i < volumes.size(); ++i)
        {
            const auto& v = volumes[i];
            std::wcout << (i + 1) << L". " << v.root << L"  " << v.label
                << L"  " << v.fileSystem;
            if (v.ready)
                std::wcout << L"  " << FormatBytes(v.freeBytes) << L" "
                    << Tr(L"свободно из ", L"free of ") << FormatBytes(v.totalBytes);
            std::wcout << L"  " << v.health << L"\n";
        }
        if (volumes.empty()) return;
        if (Confirm(Tr(L"Запустить проверку файловой системы /scan?", L"Run file-system check /scan?")))
        {
            auto input = ReadLine(Tr(L"Номер тома: ", L"Volume number: "));
            size_t index = 0;
            try { index = std::stoul(input); } catch (...) {}
            if (index > 0 && index <= volumes.size())
                std::wcout << (DiskManager::RunFileSystemScan(volumes[index - 1])
                    ? Tr(L"Проверка запущена.\n", L"Scan started.\n")
                    : Tr(L"Не удалось запустить проверку.\n", L"Could not start scan.\n"));
        }
        if (Confirm(Tr(L"Открыть управление дисками Windows?", L"Open Windows Disk Management?")))
            DiskManager::OpenDiskManagement();
    }

    void DebuggerScan()
    {
        auto entries = DebuggerDetector::Scan();
        std::wcout << L"\n" << Tr(L"Найдено записей IFEO: ", L"IFEO entries found: ") << entries.size() << L"\n";
        for (const auto& e : entries)
            std::wcout << e.imageName << L" -> " << e.debuggerPath << L"\n";
        std::wcout << Tr(L"Это только список для проверки; автоматическое удаление отключено в CLI.",
                         L"This is a review-only list; automatic removal is disabled in the CLI.") << L"\n";
    }

    void Appearance()
    {
        if (!Confirm(Tr(L"Восстановить стандартную тему и сглаживание шрифтов Windows?",
                       L"Restore the default Windows theme and font smoothing?"))) return;
        auto result = AppearanceRepair::RestoreDefaultAppearance();
        std::wcout << (result.success ? Tr(L"Готово: ", L"Completed: ") : Tr(L"Ошибка: ", L"Error: "))
                   << result.message << L"\n";
    }

    void BootRepair()
    {
        std::wcout << Tr(L"ВНИМАНИЕ: восстановление загрузчика меняет загрузочные файлы Windows.\n",
                         L"WARNING: boot repair changes Windows boot files.\n");
        auto winDir = ReadLine(Tr(L"Путь к папке Windows (например C:\\Windows): ",
                                  L"Windows directory (for example C:\\Windows): "));
        auto partition = ReadLine(Tr(L"Буква системного раздела (например S:): ",
                                     L"System partition letter (for example S:): "));
        if (partition.size() == 1) partition += L":";
        if (!BootloaderRepair::ValidateWindowsDirectory(winDir) ||
            !BootloaderRepair::ValidateSystemPartition(partition))
        {
            std::wcout << Tr(L"Пути не прошли проверку. Операция отменена.\n",
                             L"Path validation failed. Operation cancelled.\n");
            return;
        }
        if (!Confirm(Tr(L"Точно продолжить восстановление загрузчика?",
                       L"Are you sure you want to continue boot repair?"))) return;
        auto fw = ReadLine(Tr(L"Режим прошивки: 1 — UEFI, 2 — BIOS: ",
                              L"Firmware: 1 — UEFI, 2 — BIOS: "));
        auto type = fw == L"2" ? BootloaderRepair::FirmwareType::BIOS : BootloaderRepair::FirmwareType::UEFI;
        auto result = BootloaderRepair::Repair(winDir, partition, type);
        std::wcout << (result.success ? Tr(L"Успешно: ", L"Success: ") : Tr(L"Ошибка: ", L"Error: "))
                   << result.message << L" (" << result.exitCode << L")\n";
    }

    void Menu()
    {
        for (;;)
        {
            std::wcout << L"\n========================================\n"
                << L"             UnlockTool CLI\n"
                << L"========================================\n"
                << L"1. " << Tr(L"Информация о системе", L"System information") << L"\n"
                << L"2. " << Tr(L"Диспетчер задач", L"Task Manager") << L"\n"
                << L"3. " << Tr(L"Очистка системы", L"System cleanup") << L"\n"
                << L"4. " << Tr(L"Пользователи", L"Users") << L"\n"
                << L"5. " << Tr(L"Диагностика и BSOD", L"Diagnostics and BSOD") << L"\n"
                << L"6. " << Tr(L"Диски", L"Disks") << L"\n"
                << L"7. " << Tr(L"Сканер IFEO", L"IFEO scanner") << L"\n"
                << L"8. " << Tr(L"Восстановление оформления", L"Appearance repair") << L"\n"
                << L"9. " << Tr(L"Восстановление загрузчика", L"Boot repair") << L"\n"
                << L"0. " << Tr(L"Выход", L"Exit") << L"\n> ";
            int choice = ReadChoice();
            if (choice == 0 || choice == -1) break;
            switch (choice)
            {
            case 1: ShowSystem(); break;
            case 2: Processes(); break;
            case 3: RunCleanup(); break;
            case 4: UsersList(); break;
            case 5: Diagnostics(); break;
            case 6: Disks(); break;
            case 7: DebuggerScan(); break;
            case 8: Appearance(); break;
            case 9:
                if (!IsAdmin()) std::wcout << Tr(L"Для восстановления загрузчика нужны права администратора.\n",
                                                 L"Administrator privileges are required for boot repair.\n");
                else BootRepair();
                break;
            default: std::wcout << Tr(L"Неизвестный пункт меню.\n", L"Unknown menu item.\n"); break;
            }
            Pause();
        }
    }
}

int wmain()
{
    // Use UTF-16 mode for the Windows console wide streams. This avoids
    // dependence on the active ANSI code page or the user's system locale.
    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stdin), _O_U16TEXT);

    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO original{};
    const bool hasConsole = console && console != INVALID_HANDLE_VALUE &&
        GetConsoleScreenBufferInfo(console, &original);
    if (hasConsole)
        SetConsoleTextAttribute(console, FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);

    std::wcout << L"\n  *       .       *\n"
        L"     UNLOCKTOOL CLI\n"
        L"        v2.1.0\n"
        L"   NEW YEAR UPDATE 2027\n"
        L"  .       *       .\n\n";

    if (hasConsole) SetConsoleTextAttribute(console, original.wAttributes);
    std::wcout << L"1. Русский\n2. English\n> ";
    g_english = ReadChoice() == 2;
    if (!IsAdmin())
        std::wcout << Tr(L"\nЗапущено без прав администратора. Некоторые операции будут недоступны.\n",
                         L"\nRunning without administrator privileges. Some operations may be unavailable.\n");
    Menu();
    return 0;
}
