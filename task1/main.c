#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_file_status(FILE *fp) {
    if (fp == NULL) {
        printf("FILE pointer is NULL\n");
        return;
    }

    printf("FILE structure status:\n");
    printf("  Current position: %ld\n", ftell(fp));
    printf("  EOF indicator: %s\n", feof(fp) ? "true" : "false");
    printf("  Error indicator: %s\n", ferror(fp) ? "true" : "false");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    const char *filename = argv[1];
    unsigned char data[] = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5};
    size_t data_size = sizeof(data);

    // Create and write file
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: Cannot create file %s\n", filename);
        return 1;
    }

    size_t written = fwrite(data, 1, data_size, fp);
    if (written != data_size) {
        printf("Error: Failed to write all data to file\n");
        fclose(fp);
        return 1;
    }

    fclose(fp);
    printf("File created successfully with %zu bytes\n", data_size);

    // Open and read file byte by byte
    fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error: Cannot open file %s for reading\n", filename);
        return 1;
    }

    printf("\nReading file byte by byte:\n");
    unsigned char byte;
    int byte_count = 0;

    while (fread(&byte, 1, 1, fp) == 1) {
        printf("Byte %d: %u\n", byte_count++, byte);
        print_file_status(fp);
        printf("---\n");
    }

    fclose(fp);

    // Reopen file and use fseek
    fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error: Cannot reopen file %s\n", filename);
        return 1;
    }

    // Seek to position 3 from beginning
    if (fseek(fp, 3, SEEK_SET) != 0) {
        printf("Error: fseek failed\n");
        fclose(fp);
        return 1;
    }

    printf("\nAfter fseek to position 3:\n");
    print_file_status(fp);

    // Read 4 bytes
    unsigned char buffer[4];
    size_t bytes_read = fread(buffer, 1, 4, fp);

    printf("\nBuffer after fread (read %zu bytes):\n", bytes_read);
    for (size_t i = 0; i < bytes_read; i++) {
        printf("buffer[%zu] = %u\n", i, buffer[i]);
    }

    printf("\nExpected buffer content: 1, 5, 9, 2\n");

    fclose(fp);
    return 0;
}