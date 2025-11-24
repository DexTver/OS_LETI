#include <iostream>
#include <string>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <sys/stat.h>
#include <cstring>

using namespace std;

const char *FILENAME = "shared_memory_file";
const size_t FILESIZE = 4096;
const size_t DATASIZE = 4000;

int main() {
    int fd = -1;
    char *ptr = nullptr;

    while (true) {
        cout << "\nServer Menu:\n";
        cout << "1. Perform mapping\n";
        cout << "2. Write data\n";
        cout << "3. Exit\n";
        cout << "Select an option: ";

        int choice;
        cin >> choice;

        switch (choice) {
            case 1: {
                fd = open(FILENAME, O_RDWR | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);
                if (fd == -1) {
                    cout << "File creation error\n";
                    continue;
                }

                if (ftruncate(fd, FILESIZE) == -1) {
                    cout << "File truncate error\n";
                    close(fd);
                    continue;
                }

                ptr = static_cast<char *>(mmap(NULL, FILESIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0));
                if (ptr == MAP_FAILED) {
                    cout << "File mapping error\n";
                    close(fd);
                    continue;
                }

                memset(ptr, 0, FILESIZE);

                cout << "Mapping performed successfully\n";
                break;
            }

            case 2: {
                if (ptr == nullptr) {
                    cout << "Perform mapping first\n";
                    continue;
                }

                cout << "Enter data to write: ";
                string data;
                cin.ignore();
                getline(cin, data);

                if (data.size() >= DATASIZE) {
                    cout << "Data too long, max size is " << DATASIZE - 1 << " characters\n";
                    continue;
                }

                sprintf(ptr, "%s", data.c_str());

                char *flag = ptr + DATASIZE;
                *flag = 1;

                cout << "Data written\n";
                break;
            }

            case 3: {
                if (ptr != nullptr) {
                    munmap(ptr, FILESIZE);
                }
                if (fd != -1) {
                    close(fd);
                    unlink(FILENAME);
                }
                cout << "Server shutdown\n";
                return 0;
            }

            default:
                cout << "Invalid choice\n";
                break;
        }
    }
}
