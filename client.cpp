#include <windows.h>
#include <iostream>
#include <string>

constexpr auto PIPE_NAME = R"(\\.\pipe\MyNamedPipe)";

void ShowMenu() {
    std::cout << "\n=== Client Menu ===\n";
    std::cout << "1. Connect to server\n";
    std::cout << "2. Read messages\n";
    std::cout << "3. Close and exit\n";
    std::cout << "Choose an option: ";
}

int main() {
    HANDLE hPipe = INVALID_HANDLE_VALUE;
    OVERLAPPED ov = {};
    HANDLE hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
    ov.hEvent = hEvent;
    bool connected = false;
    bool running = true;
    while (running) {
        ShowMenu();
        int choice;
        std::cin >> choice;
        std::cin.ignore();
        switch (choice) {
        case 1:
            if (!connected) {
                hPipe = CreateFile(
                    PIPE_NAME,
                    GENERIC_READ,
                    0,
                    NULL,
                    OPEN_EXISTING,
                    FILE_FLAG_OVERLAPPED,
                    NULL
                );
                if (hPipe == INVALID_HANDLE_VALUE) {
                    std::cerr << "CreateFile failed: " << GetLastError() << "\n";
                } else {
                    connected = true;
                    std::cout << "Connected to server.\n";
                }
            } else {
                std::cout << "Already connected.\n";
            }
            break;
        case 2:
            if (connected) {
                const DWORD bufSize = 4096;
                char* buffer = new char[bufSize + 1];
                DWORD readBytes = 0;
                ResetEvent(hEvent);
                ov.Pointer = buffer;
                if (!ReadFileEx(hPipe, buffer, bufSize, &ov,
                    [](DWORD dwErr, DWORD cbBytes, LPOVERLAPPED lpOv) {
                        if (dwErr == 0 && cbBytes > 0) {
                            char* buf = reinterpret_cast<char*>(lpOv->Pointer);
                            buf[cbBytes] = '\0';
                            std::cout << "Received: " << buf << std::endl;
                        } else if (dwErr != 0) {
                            std::cerr << "ReadFileEx error: " << dwErr << std::endl;
                        }
                    })) {
                    std::cerr << "ReadFileEx failed: " << GetLastError() << "\n";
                    delete[] buffer;
                } else {
                    SleepEx(INFINITE, TRUE);
                    delete[] buffer;
                }
            } else {
                std::cout << "Not connected.\n";
            }
            break;
        case 3:
            if (connected) CloseHandle(hPipe);
            CloseHandle(hEvent);
            running = false;
            break;
        default:
            std::cout << "Invalid choice.\n";
        }
    }
    return 0;
}
