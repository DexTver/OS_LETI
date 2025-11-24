#include <windows.h>
#include <iostream>
#include <iomanip>
#include <string>
#include <io.h>
#include <conio.h>

using namespace std;

// Ожидание нажатия клавиши
void WaitForKeyPress() {
    cout << "\nPress any key to return to the menu...";
    _getch();
}

// Очистка экрана
void ClearScreen() {
    system("cls");
}

// Функция для отображения системной информации
void ShowSystemInfo() {
    SYSTEM_INFO sysInfo;
    GetSystemInfo(&sysInfo);

    cout << "=== System Information ===" << endl;
    cout << "Processor Architecture: ";
    switch (sysInfo.wProcessorArchitecture) {
        case PROCESSOR_ARCHITECTURE_AMD64: cout << "x64 (AMD or Intel)";
            break;
        case PROCESSOR_ARCHITECTURE_ARM: cout << "ARM";
            break;
        case PROCESSOR_ARCHITECTURE_ARM64: cout << "ARM64";
            break;
        case PROCESSOR_ARCHITECTURE_IA64: cout << "Intel Itanium";
            break;
        case PROCESSOR_ARCHITECTURE_INTEL: cout << "x86";
            break;
        default: cout << "Unknown";
            break;
    }
    cout << endl;

    cout << "Page Size: " << sysInfo.dwPageSize << " bytes" << endl;
    cout << "Minimum Application Address: " << hex << sysInfo.lpMinimumApplicationAddress << endl;
    cout << "Maximum Application Address: " << hex << sysInfo.lpMaximumApplicationAddress << endl;
    cout << "Number of Processors: " << dec << sysInfo.dwNumberOfProcessors << endl;
}

// Функция для отображения статуса памяти
void ShowMemoryStatus() {
    MEMORYSTATUSEX memStatus;
    memStatus.dwLength = sizeof(memStatus);
    GlobalMemoryStatusEx(&memStatus);

    cout << "=== Memory Status ===" << endl;
    cout << "Memory in use: " << memStatus.dwMemoryLoad << "%" << endl;
    cout << "Total physical memory: " << memStatus.ullTotalPhys / (1024 * 1024) << " MB" << endl;
    cout << "Available physical memory: " << memStatus.ullAvailPhys / (1024 * 1024) << " MB" << endl;
    cout << "Total page file: " << memStatus.ullTotalPageFile / (1024 * 1024) << " MB" << endl;
    cout << "Available page file: " << memStatus.ullAvailPageFile / (1024 * 1024) << " MB" << endl;
    cout << "Total virtual memory: " << memStatus.ullTotalVirtual / (1024 * 1024) << " MB" << endl;
    cout << "Available virtual memory: " << memStatus.ullAvailVirtual / (1024 * 1024) << " MB" << endl;
}

// Функция для проверки состояния участка памяти
void QueryMemoryRegion() {
    LPVOID address;
    cout << "Enter memory address to query (in hex, e.g., 0x12345678): ";
    cin >> hex >> address;
    cout << address << endl;

    MEMORY_BASIC_INFORMATION memInfo;
    SIZE_T result = VirtualQuery(address, &memInfo, sizeof(memInfo));

    if (result == 0) {
        cout << "VirtualQuery failed. Error code: " << GetLastError() << endl;
        return;
    }

    cout << "=== Memory Region Information ===" << endl;
    cout << "Base Address: " << hex << memInfo.BaseAddress << endl;
    cout << "Allocation Base: " << hex << memInfo.AllocationBase << endl;

    cout << "Allocation Protect: ";
    switch (memInfo.AllocationProtect) {
        case PAGE_READONLY: cout << "PAGE_READONLY";
            break;
        case PAGE_READWRITE: cout << "PAGE_READWRITE";
            break;
        case PAGE_WRITECOPY: cout << "PAGE_WRITECOPY";
            break;
        case PAGE_EXECUTE: cout << "PAGE_EXECUTE";
            break;
        case PAGE_EXECUTE_READ: cout << "PAGE_EXECUTE_READ";
            break;
        case PAGE_EXECUTE_READWRITE: cout << "PAGE_EXECUTE_READWRITE";
            break;
        case PAGE_EXECUTE_WRITECOPY: cout << "PAGE_EXECUTE_WRITECOPY";
            break;
        case PAGE_NOACCESS: cout << "PAGE_NOACCESS";
            break;
        case PAGE_GUARD: cout << "PAGE_GUARD";
            break;
        case PAGE_NOCACHE: cout << "PAGE_NOCACHE";
            break;
        case PAGE_WRITECOMBINE: cout << "PAGE_WRITECOMBINE";
            break;
        default: cout << "Unknown";
            break;
    }
    cout << endl;

    cout << "Region Size: " << dec << memInfo.RegionSize / 1024 << " KB" << endl;

    cout << "State: ";
    switch (memInfo.State) {
        case MEM_COMMIT: cout << "MEM_COMMIT";
            break;
        case MEM_FREE: cout << "MEM_FREE";
            break;
        case MEM_RESERVE: cout << "MEM_RESERVE";
            break;
        default: cout << "Unknown";
            break;
    }
    cout << endl;

    cout << "Protect: ";
    switch (memInfo.Protect) {
        case PAGE_READONLY: cout << "PAGE_READONLY";
            break;
        case PAGE_READWRITE: cout << "PAGE_READWRITE";
            break;
        case PAGE_WRITECOPY: cout << "PAGE_WRITECOPY";
            break;
        case PAGE_EXECUTE: cout << "PAGE_EXECUTE";
            break;
        case PAGE_EXECUTE_READ: cout << "PAGE_EXECUTE_READ";
            break;
        case PAGE_EXECUTE_READWRITE: cout << "PAGE_EXECUTE_READWRITE";
            break;
        case PAGE_EXECUTE_WRITECOPY: cout << "PAGE_EXECUTE_WRITECOPY";
            break;
        case PAGE_NOACCESS: cout << "PAGE_NOACCESS";
            break;
        case PAGE_GUARD: cout << "PAGE_GUARD";
            break;
        case PAGE_NOCACHE: cout << "PAGE_NOCACHE";
            break;
        case PAGE_WRITECOMBINE: cout << "PAGE_WRITECOMBINE";
            break;
        default: cout << "Unknown";
            break;
    }
    cout << endl;

    cout << "Type: ";
    switch (memInfo.Type) {
        case MEM_IMAGE: cout << "MEM_IMAGE";
            break;
        case MEM_MAPPED: cout << "MEM_MAPPED";
            break;
        case MEM_PRIVATE: cout << "MEM_PRIVATE";
            break;
        default: cout << "Unknown";
            break;
    }
    cout << endl;
}

// Функция для резервирования и выделения памяти (раздельно)
void AllocateMemorySeparate() {
    int choice;
    cout << "1. Automatic address selection" << endl;
    cout << "2. Manual address selection" << endl;
    cout << "Enter your choice: ";
    cin >> choice;

    SIZE_T size;
    cout << "Enter size in bytes: ";
    cin >> size;

    LPVOID address = nullptr;
    if (choice == 2) {
        cout << "Enter desired address (in hex, e.g., 0x12345678): ";
        cin >> hex >> address;
    }

    LPVOID reserved = VirtualAlloc(address, size, MEM_RESERVE, PAGE_READWRITE);
    if (reserved == nullptr) {
        cout << "Memory reservation failed. Error code: " << GetLastError() << endl;
        return;
    }

    cout << "Memory reserved at address: " << hex << reserved << endl;

    LPVOID committed = VirtualAlloc(reserved, size, MEM_COMMIT, PAGE_READWRITE);
    if (committed == nullptr) {
        cout << "Memory commit failed. Error code: " << GetLastError() << endl;
        VirtualFree(reserved, 0, MEM_RELEASE);
        return;
    }

    cout << "Memory committed at address: " << hex << committed << endl;

    char release;
    cout << "Release memory now? (y/n): ";
    cin >> release;
    if (release == 'y' || release == 'Y') {
        if (VirtualFree(committed, 0, MEM_RELEASE)) {
            cout << "Memory successfully released." << endl;
        } else {
            cout << "Memory release failed. Error code: " << GetLastError() << endl;
        }
    }
}

// Функция для резервирования и выделения памяти (одновременно)
void AllocateMemorySimultaneous() {
    int choice;
    cout << "1. Automatic address selection" << endl;
    cout << "2. Manual address selection" << endl;
    cout << "Enter your choice: ";
    cin >> choice;

    SIZE_T size;
    cout << "Enter size in bytes: ";
    cin >> size;

    LPVOID address = nullptr;
    if (choice == 2) {
        cout << "Enter desired address (in hex, e.g., 0x12345678): ";
        cin >> hex >> address;
    }

    LPVOID allocated = VirtualAlloc(address, size, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (allocated == nullptr) {
        cout << "Memory allocation failed. Error code: " << GetLastError() << endl;
        return;
    }

    cout << "Memory allocated at address: " << hex << allocated << endl;

    char release;
    cout << "Release memory now? (y/n): ";
    cin >> release;
    if (release == 'y' || release == 'Y') {
        if (VirtualFree(allocated, 0, MEM_RELEASE)) {
            cout << "Memory successfully released." << endl;
        } else {
            cout << "Memory release failed. Error code: " << GetLastError() << endl;
        }
    }
}

// Функция для записи данных в память
void WriteToMemory() {
    LPVOID address;
    cout << "Enter memory address to write (in hex, e.g., 0x12345678): ";
    cin >> hex >> address;

    MEMORY_BASIC_INFORMATION memInfo;
    if (VirtualQuery(address, &memInfo, sizeof(memInfo))) {
        if (!(memInfo.Protect & (PAGE_READWRITE | PAGE_EXECUTE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_WRITECOPY))) {
            cout << "Memory is not writable at this address. Current protection: ";
            switch (memInfo.Protect) {
                case PAGE_READONLY: cout << "PAGE_READONLY";
                    break;
                case PAGE_EXECUTE_READ: cout << "PAGE_EXECUTE_READ";
                    break;
                case PAGE_NOACCESS: cout << "PAGE_NOACCESS";
                    break;
                default: cout << "Unknown (" << memInfo.Protect << ")";
                    break;
            }
            cout << endl;
            return;
        }
    }

    int value;
    cout << "Enter integer value to write: ";
    cin >> value;

    try {
        *((int *) address) = value;
        cout << "Value " << hex << value << " successfully written to address " << hex << address << endl;

        int readValue = *((int *) address);
        cout << "Read back value: " << hex << readValue << endl;
    } catch (...) {
        cout << "Write failed. Access violation at address " << hex << address << endl;
    }
}

// Функция для изменения защиты памяти
void ChangeMemoryProtection() {
    LPVOID address;
    cout << "Enter memory address (in hex, e.g., 0x12345678): ";
    cin >> hex >> address;

    MEMORY_BASIC_INFORMATION mbi;
    if (!VirtualQuery(address, &mbi, sizeof(mbi))) {
        cout << "VirtualQuery failed. Error: " << GetLastError() << endl;
        return;
    }

    if (mbi.State != MEM_COMMIT) {
        cout << "Memory is not committed at this address." << endl;
        return;
    }

    LPVOID baseAddress = mbi.BaseAddress;
    cout << "Using base address of the region: " << hex << baseAddress << endl;

    SIZE_T maxSize = mbi.RegionSize;
    cout << "Maximum size for this region: " << dec << maxSize << " bytes" << endl;

    SIZE_T size;
    cout << "Enter size in bytes (must be <= " << maxSize << "): ";
    cin >> size;

    if (size > maxSize) {
        cout << "Specified size exceeds the region size." << endl;
        return;
    }

    SYSTEM_INFO sysInfo;
    GetSystemInfo(&sysInfo);
    SIZE_T pageSize = sysInfo.dwPageSize;
    SIZE_T alignedSize = (size + pageSize - 1) & ~(pageSize - 1);

    cout << "Aligned size to " << alignedSize << " bytes (multiple of page size " << pageSize << ")" << endl;

    cout << "Select protection type:" << endl;
    cout << "1. PAGE_NOACCESS" << endl;
    cout << "2. PAGE_READONLY" << endl;
    cout << "3. PAGE_READWRITE" << endl;
    cout << "4. PAGE_EXECUTE" << endl;
    cout << "5. PAGE_EXECUTE_READ" << endl;
    cout << "6. PAGE_EXECUTE_READWRITE" << endl;
    cout << "Enter your choice: ";

    int choice;
    cin >> choice;

    DWORD newProtect;
    switch (choice) {
        case 1: newProtect = PAGE_NOACCESS;
            break;
        case 2: newProtect = PAGE_READONLY;
            break;
        case 3: newProtect = PAGE_READWRITE;
            break;
        case 4: newProtect = PAGE_EXECUTE;
            break;
        case 5: newProtect = PAGE_EXECUTE_READ;
            break;
        case 6: newProtect = PAGE_EXECUTE_READWRITE;
            break;
        default:
            cout << "Invalid choice. Using PAGE_READWRITE by default." << endl;
            newProtect = PAGE_READWRITE;
    }

    DWORD oldProtect;
    if (VirtualProtect(baseAddress, alignedSize, newProtect, &oldProtect)) {
        cout << "Protection changed successfully." << endl;
        cout << "Old protection: ";
        switch (oldProtect) {
            case PAGE_NOACCESS: cout << "PAGE_NOACCESS";
                break;
            case PAGE_READONLY: cout << "PAGE_READONLY";
                break;
            case PAGE_READWRITE: cout << "PAGE_READWRITE";
                break;
            case PAGE_EXECUTE: cout << "PAGE_EXECUTE";
                break;
            case PAGE_EXECUTE_READ: cout << "PAGE_EXECUTE_READ";
                break;
            case PAGE_EXECUTE_READWRITE: cout << "PAGE_EXECUTE_READWRITE";
                break;
            default: cout << "Unknown (" << oldProtect << ")";
                break;
        }
        cout << endl;

        MEMORY_BASIC_INFORMATION newMbi;
        if (VirtualQuery(baseAddress, &newMbi, sizeof(newMbi))) {
            cout << "New protection: ";
            switch (newMbi.Protect) {
                case PAGE_NOACCESS: cout << "PAGE_NOACCESS";
                    break;
                case PAGE_READONLY: cout << "PAGE_READONLY";
                    break;
                case PAGE_READWRITE: cout << "PAGE_READWRITE";
                    break;
                case PAGE_EXECUTE: cout << "PAGE_EXECUTE";
                    break;
                case PAGE_EXECUTE_READ: cout << "PAGE_EXECUTE_READ";
                    break;
                case PAGE_EXECUTE_READWRITE: cout << "PAGE_EXECUTE_READWRITE";
                    break;
                default: cout << "Unknown (" << newMbi.Protect << ")";
                    break;
            }
            cout << endl;
        }
    } else {
        cout << "Failed to change protection. Error code: " << GetLastError() << endl;
    }
}

// Главное меню
void ShowMenu() {
    cout << "=== Memory Management Menu ===" << endl;
    cout << "1. Get System Information" << endl;
    cout << "2. Get Memory Status" << endl;
    cout << "3. Query Memory Region" << endl;
    cout << "4. Allocate Memory (Separate Reserve/Commit)" << endl;
    cout << "5. Allocate Memory (Simultaneous Reserve/Commit)" << endl;
    cout << "6. Write to Memory" << endl;
    cout << "7. Change Memory Protection" << endl;
    cout << "8. Exit" << endl;
    cout << "Enter your choice: ";
}

int main() {
    ClearScreen();
    char choice;
    while (true) {
        ShowMenu();
        cin >> choice;
        cin.ignore();
        ClearScreen();

        switch (choice) {
            case '1': ShowSystemInfo();
                break;
            case '2': ShowMemoryStatus();
                break;
            case '3': QueryMemoryRegion();
                break;
            case '4': AllocateMemorySeparate();
                break;
            case '5': AllocateMemorySimultaneous();
                break;
            case '6': WriteToMemory();
                break;
            case '7': ChangeMemoryProtection();
                break;
            case '8': cout << "Exiting program..." << endl;
                return 0;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
        if (choice >= '1' && choice <= '7') {
            WaitForKeyPress();
            ClearScreen();
        }
    }
}
