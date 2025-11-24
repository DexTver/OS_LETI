#include <windows.h>
#include <iostream>
#include <string>

constexpr auto PIPE_NAME = R"(\\.\pipe\MyNamedPipe)";

void ShowMenu() {
    std::cout << "\n=== Server Menu ===\n";
    std::cout << "1. Create and wait for client\n";
    std::cout << "2. Disconnect client\n";
    std::cout << "3. Close pipe and exit\n";
    std::cout << "Choose an option: ";
}

int main() {
    HANDLE hPipe = INVALID_HANDLE_VALUE;
    HANDLE hEvent = NULL;
    OVERLAPPED ov = {};
    bool running = true;
    while (running) {
        ShowMenu();
        int choice;
        std::cin >> choice;
        std::cin.ignore();
        switch (choice) {
        case 1:
            if (hPipe == INVALID_HANDLE_VALUE) {
                hPipe = CreateNamedPipe(
                    PIPE_NAME,
                    PIPE_ACCESS_OUTBOUND | FILE_FLAG_OVERLAPPED,
                    PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT,
                    1,                // max instances
                    4096, 4096,       // output/input buffer sizes
                    0,                // default timeout
                    NULL              // default security
                );
                if (hPipe == INVALID_HANDLE_VALUE) {
                    std::cerr << "CreateNamedPipe failed: " << GetLastError() << "\n";
                    hPipe = INVALID_HANDLE_VALUE;
                    break;
                }
                hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
                if (!hEvent) {
                    std::cerr << "CreateEvent failed: " << GetLastError() << "\n";
                    CloseHandle(hPipe);
                    hPipe = INVALID_HANDLE_VALUE;
                    break;
                }
                ov.hEvent = hEvent;
                std::cout << "Waiting for client to connect...\n";
                if (!ConnectNamedPipe(hPipe, &ov)) {
                    if (GetLastError() == ERROR_IO_PENDING) {
                        WaitForSingleObject(hEvent, INFINITE);
                    } else if (GetLastError() != ERROR_PIPE_CONNECTED) {
                        std::cerr << "ConnectNamedPipe failed: " << GetLastError() << "\n";
                        CloseHandle(hPipe);
                        CloseHandle(hEvent);
                        hPipe = INVALID_HANDLE_VALUE;
                        hEvent = NULL;
                        break;
                    }
                }
                std::cout << "Client connected. Enter text to send (empty line to stop):\n";
                std::string line;
                while (true) {
                    std::getline(std::cin, line);
                    if (line.empty()) break;
                    DWORD written = 0;
                    ResetEvent(hEvent);
                    if (!WriteFile(hPipe, line.c_str(), (DWORD)line.size(), &written, &ov)) {
                        if (GetLastError() == ERROR_IO_PENDING) {
                            WaitForSingleObject(hEvent, INFINITE);
                            GetOverlappedResult(hPipe, &ov, &written, FALSE);
                        } else {
                            std::cerr << "WriteFile failed: " << GetLastError() << "\n";
                            break;
                        }
                    }
                    std::cout << "Sent " << written << " bytes.\n";
                }
            } else {
                std::cout << "Pipe already created.\n";
            }
            break;
        case 2:
            if (hPipe != INVALID_HANDLE_VALUE) {
                DisconnectNamedPipe(hPipe);
                std::cout << "Client disconnected.\n";
            } else {
                std::cout << "No pipe to disconnect.\n";
            }
            break;
        case 3:
            if (hPipe != INVALID_HANDLE_VALUE) CloseHandle(hPipe);
            if (hEvent) CloseHandle(hEvent);
            running = false;
            break;
        default:
            std::cout << "Invalid choice.\n";
        }
    }
    return 0;
}
