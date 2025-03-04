#include <sys/stat.h>
#include <errno.h>

// Redirect `_write` to UART or ignore
int _write(int file, char *ptr, int len) {
    (void)file; // Suppress unused warning
    for (int i = 0; i < len; i++) {
        // TODO: Implement UART/Serial output here if needed
    }
    return len;
}

// Stub `_read` (e.g., for scanf)
int _read(int file, char *ptr, int len) {
    (void)file;
    errno = ENOSYS; // No implementation
    return -1;
}

// Stub `_close`
int _close(int file) {
    (void)file;
    return -1;
}

// Stub `_lseek`
int _lseek(int file, int ptr, int dir) {
    (void)file; (void)ptr; (void)dir;
    return 0;
}

// Stub `_fstat`
// int _fstat(int file, struct stat *st) {
//     (void)file;
//     st->st_mode = S_IFCHR;
//     return 0;
// }

// Stub `_isatty`
int _isatty(int file) {
    (void)file;
    return 1;
}
