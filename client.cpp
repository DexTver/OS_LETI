#include <iostream>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <sys/stat.h>

using namespace std;

const char *FILENAME = "shared_memory_file";
const size_t FILESIZE = 4096;
const size_t DATASIZE = 4000;

int main() {
    int fd = -1;
    char *ptr = nullptr;

    while (true) {
        cout << "\nClient Menu:\n";
        cout << "1. Perform mapping\n";
        cout << "2. Read data\n";
        cout << "3. Exit\n";
        cout << "Select an option: ";

        int choice;
        cin >> choice;

        switch (choice) {
            case 1: {
                fd = open(FILENAME, O_RDWR);
                if (fd == -1) {
                    cout << "File opening error\n";
                    continue;
                }

                ptr = static_cast<char *>(mmap(NULL, FILESIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0));
                if (ptr == MAP_FAILED) {
                    cout << "File mapping error\n";
                    close(fd);
                    continue;
                }

                cout << "Mapping performed successfully\n";
                break;
            }

            case 2: {
                if (ptr == nullptr) {
                    cout << "Perform mapping first\n";
                    continue;
                }

                char *flag = ptr + DATASIZE;
                while (*flag != 1) {
                    usleep(100000);
                }

                cout << "Received data: " << ptr << "\n";

                *flag = 0;
                break;
            }

            case 3: {
                if (ptr != nullptr) {
                    munmap(ptr, FILESIZE);
                }
                if (fd != -1) {
                    close(fd);
                }
                cout << "Client shutdown\n";
                return 0;
            }

            default:
                cout << "Invalid choice\n";
                break;
        }
    }

    return 0;
}
