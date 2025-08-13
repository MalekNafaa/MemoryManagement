#ifdef _WIN32
#include <windows.h>
#include <psapi.h>
#else
#include <sys/mman.h>
#include <unistd.h>
#include <sys/wait.h>
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

// Function to print memory usage information
void print_memory_usage() {
#ifdef _WIN32
    PROCESS_MEMORY_COUNTERS pmc;
    if (GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc))) {
        printf("Memory Metrics:\n");
        printf("  - Page Faults: %lu\n", pmc.PageFaultCount);
        printf("  - Working Set Size: %llu KB\n", (unsigned long long)pmc.WorkingSetSize / 1024);
        printf("  - Pagefile Usage: %llu KB\n", (unsigned long long)pmc.PagefileUsage / 1024);
    } else {
        printf("Failed to get process memory info. Error: %lu\n", GetLastError());
    }
#else
    // Original Unix/Linux implementation
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork failed");
        return;
    }

    if (pid == 0) {
        setenv("COLUMNS", "80", 1);
        setenv("LINES", "25", 1);
        char pid_str[20];
        snprintf(pid_str, sizeof(pid_str), "%d", getppid());
        execl("/bin/ps", "ps", "-p", pid_str, "-o", "pid,vsz,rss,comm", (char *)NULL);
        perror("execl failed");
        _exit(EXIT_FAILURE);
    } else {
        int status;
        wait(&status);
    }
#endif
    printf("\n");
}

// Function that provides cross-platform memory allocation
void* safe_mmap(size_t size) {
#ifdef _WIN32
    void* ptr = VirtualAlloc(NULL, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (ptr == NULL) {
        fprintf(stderr, "VirtualAlloc failed: %lu\n", GetLastError());
        return NULL;
    }
    return ptr;
#else
    void* ptr = mmap(NULL, size, PROT_READ | PROT_WRITE,
                    MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (ptr == MAP_FAILED) {
        fprintf(stderr, "mmap failed: %s (errno=%d)\n", strerror(errno), errno);
        return NULL;
    }
    return ptr;
#endif
}

// Function for cross-platform memory deallocation
int safe_munmap(void* ptr, size_t size) {
    if (ptr == NULL) {
        fprintf(stderr, "Warning: Attempt to free NULL pointer\n");
        return -1;
    }

#ifdef _WIN32
    (void)size; // Unused parameter in Windows implementation
    if (!VirtualFree(ptr, 0, MEM_RELEASE)) {
        fprintf(stderr, "VirtualFree failed: %lu\n", GetLastError());
        return -1;
    }
#else
    if (munmap(ptr, size) == -1) {
        fprintf(stderr, "munmap failed: %s (errno=%d)\n", strerror(errno), errno);
        return -1;
    }
#endif
    return 0;
}

// Sleep for 15 seconds to allow manual analysis
void sleep15s() {
    printf("Sleeping for 15 seconds\n\n");
#ifdef _WIN32
    Sleep(15000); // Windows sleep is in milliseconds
#else
    sleep(15);    // Unix sleep is in seconds
#endif
}

int main() {
    sleep15s();
    
    printf("\n=== Initial Memory Usage ===\n");
    print_memory_usage();
    sleep15s();

    printf("\n=== Allocating 4KB with mmap ===\n");
    void *mapped_memory = safe_mmap(4096);
    if (mapped_memory == NULL) {
        return EXIT_FAILURE;
    }
    print_memory_usage();
    sleep15s();

    printf("\n=== Writing to mapped memory ===\n");
    memset(mapped_memory, '#', 4096);
    print_memory_usage();
    sleep15s();

    printf("\n=== Unmapping memory ===\n");
    if (safe_munmap(mapped_memory, 4096) == -1) {
        return EXIT_FAILURE;
    }
    print_memory_usage();
    sleep15s();

    return EXIT_SUCCESS;
}
