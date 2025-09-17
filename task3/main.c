#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 4096

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <source_file> <destination_file>\n", argv[0]);
        return 1;
    }
    
    const char *source_file = argv[1];
    const char *dest_file = argv[2];
    
    FILE *src_fp = fopen(source_file, "rb");
    if (src_fp == NULL) {
        printf("Error: Cannot open source file '%s'\n", source_file);
        return 1;
    }
    
    FILE *dest_fp = fopen(dest_file, "wb");
    if (dest_fp == NULL) {
        printf("Error: Cannot create destination file '%s'\n", dest_file);
        fclose(src_fp);
        return 1;
    }
    
    unsigned char buffer[BUFFER_SIZE];
    size_t bytes_read;
    size_t total_copied = 0;
    
    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, src_fp)) > 0) {
        size_t bytes_written = fwrite(buffer, 1, bytes_read, dest_fp);
        
        if (bytes_written != bytes_read) {
            printf("Error: Write operation failed\n");
            fclose(src_fp);
            fclose(dest_fp);
            return 1;
        }
        
        total_copied += bytes_written;
    }
    
    if (ferror(src_fp)) {
        printf("Error: Read operation failed\n");
        fclose(src_fp);
        fclose(dest_fp);
        return 1;
    }
    
    fclose(src_fp);
    
    if (fclose(dest_fp) != 0) {
        printf("Error: Failed to close destination file\n");
        return 1;
    }
    
    printf("File copied successfully. Total bytes copied: %zu\n", total_copied);
    return 0;
}