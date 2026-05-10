#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

static const unsigned char expected[] = {0x0f, 0x85, 0x8e, 0x00, 0x00, 0x00};
static const unsigned char patch[]    = {0xe9, 0x8f, 0x00, 0x00, 0x00, 0x90};
static const long patch_offset = 0x15ab;

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input-elf> <output-elf>\n", argv[0]);
        return 2;
    }

    FILE *in = fopen(argv[1], "rb");
    if (!in) { perror("fopen input"); return 1; }
    if (fseek(in, 0, SEEK_END) != 0) { perror("fseek"); fclose(in); return 1; }
    long size = ftell(in);
    if (size < 0) { perror("ftell"); fclose(in); return 1; }
    rewind(in);

    unsigned char *buf = malloc((size_t)size);
    if (!buf) { fprintf(stderr, "malloc failed\n"); fclose(in); return 1; }
    if (fread(buf, 1, (size_t)size, in) != (size_t)size) {
        fprintf(stderr, "read failed\n"); free(buf); fclose(in); return 1;
    }
    fclose(in);

    if (patch_offset + (long)sizeof(expected) > size) {
        fprintf(stderr, "input is too small for expected patch offset\n");
        free(buf); return 1;
    }
    if (memcmp(buf + patch_offset, expected, sizeof(expected)) != 0) {
        fprintf(stderr, "unexpected bytes at 0x%lx; refusing to patch\n", patch_offset);
        free(buf); return 1;
    }

    memcpy(buf + patch_offset, patch, sizeof(patch));

    FILE *out = fopen(argv[2], "wb");
    if (!out) { perror("fopen output"); free(buf); return 1; }
    if (fwrite(buf, 1, (size_t)size, out) != (size_t)size) {
        fprintf(stderr, "write failed\n"); free(buf); fclose(out); return 1;
    }
    fclose(out);
    chmod(argv[2], 0755);
    free(buf);

    printf("Patched %s -> %s at offset 0x%lx\n", argv[1], argv[2], patch_offset);
    return 0;
}
