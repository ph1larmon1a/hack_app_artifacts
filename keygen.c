#define _GNU_SOURCE
#include <errno.h>
#include <openssl/md5.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/xattr.h>

static uint32_t bswap32_u(uint32_t x) {
    return ((x >> 24) & 0x000000ffU) |
           ((x >>  8) & 0x0000ff00U) |
           ((x <<  8) & 0x00ff0000U) |
           ((x << 24) & 0xff000000U);
}

static void cpuid_leaf1(uint32_t *eax, uint32_t *edx) {
#if defined(__x86_64__) || defined(__i386__)
    uint32_t a, b, c, d;
    __asm__ volatile ("cpuid" : "=a"(a), "=b"(b), "=c"(c), "=d"(d) : "a"(1));
    (void)b; (void)c;
    *eax = a;
    *edx = d;
#else
    fprintf(stderr, "CPUID is only available on x86/x86_64. Pass HWID as argv[1].\n");
    exit(2);
#endif
}

static void make_key_from_hwid(const char *hwid, char out_key[33]) {
    unsigned char digest[MD5_DIGEST_LENGTH];
    MD5((const unsigned char *)hwid, 16, digest);
    for (int i = 0; i < MD5_DIGEST_LENGTH; i++) {
        sprintf(out_key + (i * 2), "%02x", digest[15 - i]);
    }
    out_key[32] = '\0';
}

int main(int argc, char **argv) {
    char hwid[17];
    char key[33];
    const char *install_path = NULL;

    if (argc == 3 && strcmp(argv[1], "--install") == 0) {
        install_path = argv[2];
    } else if (argc == 2 && strcmp(argv[1], "--help") != 0) {
        if (strlen(argv[1]) != 16) {
            fprintf(stderr, "HWID must be exactly 16 hex characters.\n");
            return 2;
        }
        snprintf(hwid, sizeof(hwid), "%s", argv[1]);
        make_key_from_hwid(hwid, key);
        printf("HWID: %s\nLicense: %s\n", hwid, key);
        return 0;
    } else if (argc != 1 && install_path == NULL) {
        fprintf(stderr, "Usage: %s [HWID] | --install <path-to-hack_app>\n", argv[0]);
        return 2;
    }

    uint32_t eax, edx;
    cpuid_leaf1(&eax, &edx);
    snprintf(hwid, sizeof(hwid), "%08X%08X", bswap32_u(eax), bswap32_u(edx));
    make_key_from_hwid(hwid, key);

    printf("HWID: %s\nLicense: %s\n", hwid, key);

    if (install_path != NULL) {
        if (setxattr(install_path, "user.license", key, 33, 0) != 0) {
            fprintf(stderr, "setxattr failed for %s: %s\n", install_path, strerror(errno));
            return 1;
        }
        printf("Installed user.license xattr on %s\n", install_path);
    }
    return 0;
}
