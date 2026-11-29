#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char HEX_DIGITS[] = "0123456789abcdef";

// Read 1 hex char as int
static int read_hex_char(FILE *fp) {
    int ch;
    while ((ch = fgetc(fp)) != EOF) {
        if (ch >= '0' && ch <= '9') {
            return ch - '0';
        } else if (ch >= 'a' && ch <= 'f') {
            return ch - 'a' + 10;
        } else if (ch >= 'A' && ch <= 'F') {
            return ch - 'A' + 10;
        }
    }
    return -1;
}

static int read_hex_block(FILE *fp, int block_size, unsigned char *buffer) {
    // Read hex for all block
    for (int i = 0; i < block_size; i++) {
        int high = read_hex_char(fp);
        int low = read_hex_char(fp);

        if (high == -1 || low == -1) {
            return -1;
        }
        // Combines the high and low nibbles into a single byte
        buffer[i] = (high << 4) | low;
    }
    return 0;
}

static int write_hex_block(FILE *fp, int block_size, const unsigned char *buffer) {
    for (int i = 0; i < block_size; i++) {
        // Shifts 4 down for first 4 bits
        int high = buffer[i] >> 4;
        // Masks the last 4 bits for the second 4 bits
        int low = buffer[i] & 0x0F;
        //Convert back to hex and write
        if (fputc(HEX_DIGITS[high], fp) == EOF || fputc(HEX_DIGITS[low], fp) == EOF) {
            return -1;
        }
    }
    return 0;
}

//input: block size (B), disk size (J) of input, input path, disk capacity (K), output disks path
int main(int argc, char *argv[]) {

    // Has to be multi disks
    if (argc < 7) {
        printf("Not enough arguments\n");
        exit(1);
    }

    int block_size = atoi(argv[1]);
    int disk_size = atoi(argv[2]);
    int disk_capacity = atoi(argv[4]);
    int num_disks = argc - 5;

    // Check for valid input values
    if (block_size <= 0 || disk_size <= 0 || disk_capacity <= 0) {
        printf("Invalid input values\n");
        return 1;
    }

    // Check for valid RAID 5 parameters
    if (block_size == 0 || disk_size == 0 || disk_capacity == 0 || num_disks < 2 ||
        (disk_size % block_size) != 0 || (disk_capacity % block_size) != 0 || disk_capacity * (num_disks - 1) < disk_size) {
        fprintf(stderr, "Error: invalid RAID 5 parameters.\n");
        return 1;
    }

    // Open input file
    char *input_path = argv[3];
    FILE *input = fopen(input_path, "r");
    if (!input) {
        printf("Failed to open input file\n");
        exit(1);
    }

    // Malloc and open output files
    FILE **outputs = malloc(num_disks * sizeof(FILE *));
    for (int i = 0; i < num_disks; i++) {
        outputs[i] = fopen(argv[5 + i], "w");
        if (!outputs[i]) {
            fprintf(stderr, "Failed to open %s\n", argv[5 + i]);
            exit(1);
        }
    }

    // Read input blocks and write to output disks
    unsigned char *block_buffer = malloc(block_size);
    unsigned char *parity_buffer = malloc(block_size);
    int num_strips = disk_capacity / block_size;
    int hex_read = 0;

    for (int s = 0; s < num_strips; s++) {
        // Get the index of the parity block for the current strip
        int parity_index = (num_disks - 1) - (s % num_disks);
        // Set parity buffer to zero before calculating the new parity
        memset(parity_buffer, 0, block_size);
        
        for (int i = 0; i < num_disks - 1; i++) {
            int disk_index = (parity_index + 1 + i) % num_disks;

            // Read a block if enough data
            if (hex_read < disk_size) {
                read_hex_block(input, block_size, block_buffer);
                hex_read += block_size;
            }
            // Fills in zeros if not enough data left
            else {
                memset(block_buffer, 0, block_size);
            }

            // Byte-wise XOR
            for (int byte = 0; byte < block_size; byte++) {
                parity_buffer[byte] ^= block_buffer[byte];
            }

            // Write the block to correct disk
            write_hex_block(outputs[disk_index], block_size, block_buffer);
        }

        // Write the parity block to the correct disk
        write_hex_block(outputs[parity_index], block_size, parity_buffer);
    }
    fclose(input);
    for (int i = 0; i < num_disks; i++) {
        fclose(outputs[i]);
    }
    free(outputs);
    free(block_buffer);
    free(parity_buffer);
    return 0;
}
