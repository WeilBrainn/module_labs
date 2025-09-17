#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int is_prime(unsigned int n) {
    if (n < 2) return 0;
    if (n == 2) return 1;
    if (n % 2 == 0) return 0;
    
    for (unsigned int i = 3; i * i <= n; i += 2) {
        if (n % i == 0) return 0;
    }
    return 1;
}

int has_prime_byte(unsigned int value) {
    unsigned char bytes[4];
    bytes[0] = value & 0xFF;
    bytes[1] = (value >> 8) & 0xFF;
    bytes[2] = (value >> 16) & 0xFF;
    bytes[3] = (value >> 24) & 0xFF;
    
    for (int i = 0; i < 4; i++) {
        if (is_prime(bytes[i])) {
            return 1;
        }
    }
    return 0;
}

void process_xor8(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error: Cannot open file '%s'\n", filename);
        return;
    }
    
    unsigned char byte;
    unsigned char result = 0;
    size_t byte_count = 0;
    
    while (fread(&byte, 1, 1, fp) == 1) {
        result ^= byte;
        byte_count++;
    }
    
    if (ferror(fp)) {
        printf("Error: Read operation failed\n");
    } else {
        printf("XOR8 result: %u (0x%02X)\n", result, result);
        printf("Total bytes processed: %zu\n", byte_count);
    }
    
    fclose(fp);
}

void process_xorodd(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error: Cannot open file '%s'\n", filename);
        return;
    }
    
    unsigned int value;
    unsigned int result = 0;
    size_t sequences_processed = 0;
    size_t sequences_with_prime = 0;
    
    while (fread(&value, sizeof(unsigned int), 1, fp) == 1) {
        sequences_processed++;
        if (has_prime_byte(value)) {
            result ^= value;
            sequences_with_prime++;
        }
    }
    
    if (ferror(fp)) {
        printf("Error: Read operation failed\n");
    } else {
        printf("XORODD result: %u (0x%08X)\n", result, result);
        printf("Total 4-byte sequences: %zu\n", sequences_processed);
        printf("Sequences with prime bytes: %zu\n", sequences_with_prime);
    }
    
    fclose(fp);
}

void process_mask(const char *filename, const char *mask_str) {
    unsigned int mask;
    if (sscanf(mask_str, "%x", &mask) != 1) {
        printf("Error: Invalid hex mask '%s'\n", mask_str);
        return;
    }
    
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error: Cannot open file '%s'\n", filename);
        return;
    }
    
    unsigned int value;
    size_t total_sequences = 0;
    size_t matching_sequences = 0;
    
    while (fread(&value, sizeof(unsigned int), 1, fp) == 1) {
        total_sequences++;
        if ((value & mask) == mask) {
            matching_sequences++;
        }
    }
    
    if (ferror(fp)) {
        printf("Error: Read operation failed\n");
    } else {
        printf("Mask: 0x%08X\n", mask);
        printf("Matching sequences: %zu\n", matching_sequences);
        printf("Total sequences: %zu\n", total_sequences);
    }
    
    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <input_file> <operation> [mask]\n", argv[0]);
        printf("Operations:\n");
        printf("  xor8 - XOR all bytes in file\n");
        printf("  xorodd - XOR 4-byte sequences containing prime bytes\n");
        printf("  mask <hex_value> - Count sequences matching hex mask\n");
        return 1;
    }
    
    const char *filename = argv[1];
    const char *operation = argv[2];
    
    if (strcmp(operation, "xor8") == 0) {
        process_xor8(filename);
    } else if (strcmp(operation, "xorodd") == 0) {
        process_xorodd(filename);
    } else if (strcmp(operation, "mask") == 0) {
        if (argc != 4) {
            printf("Error: mask operation requires hex value\n");
            return 1;
        }
        process_mask(filename, argv[3]);
    } else {
        printf("Error: Unknown operation '%s'\n", operation);
        return 1;
    }
    
    return 0;
}