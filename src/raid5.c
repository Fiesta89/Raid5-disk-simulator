#include <stdio.h>
#include <stdlib.h>

//input: block size (B), disk size (J) of input, input path, disk capacity (K), output disks path
void raid5_init(int argc, char *argv[]) {

    if (argc < 6) {
        printf("Not enough arguments\n");
        printf("Usage: %s <block_size> <disk_size> <input_path> <disk_capacity> <output_path>\n", argv[0]);
        exit(1);
    }

    int block_size = atoi(argv[1]);
    int disk_size = atoi(argv[2]);
    char *input_path = argv[3];
    int disk_capacity = atoi(argv[4]);
    char *output_path = argv[5];

    printf("Block size: %d\n", block_size);
    printf("Disk size: %d\n", disk_size);
    printf("Input path: %s\n", input_path);
    printf("Disk capacity: %d\n", disk_capacity);
    printf("Output path: %s\n", output_path);
}

int main(int argc, char *argv[]) {
    raid5_init(argc, argv);
    return 0;
}
