#include <stdio.h>

int main(void) {
    int nums[10];
    printf("Enter 10 integers:\n");
    fflush(stdout);
    for (int i = 0; i < 10; i++) {
        if (scanf("%d", &nums[i]) != 1) {
            printf("Invalid integer input.\n");
            return 1;
        }
    }

    FILE *fp = fopen("numbers.bin", "w+b");
    if (fp == NULL) {
        perror("Error opening numbers.bin");
        return 1;
    }

    if (fwrite(nums, sizeof(int), 10, fp) != 10) {
        printf("Error writing 10 integers.\n");
        fclose(fp);
        return 1;
    }

    long pos_idx;
    printf("Enter record position to read (0 to 9): ");
    fflush(stdout);
    if (scanf("%ld", &pos_idx) != 1 || pos_idx < 0 || pos_idx >= 10) {
        printf("Position must be between 0 and 9.\n");
        fclose(fp);
        return 1;
    }

    if (fseek(fp, pos_idx * (long)sizeof(int), SEEK_SET) != 0) {
        printf("fseek failed.\n");
        fclose(fp);
        return 1;
    }

    long byte_offset = ftell(fp);
    int val = 0;
    if (fread(&val, sizeof(int), 1, fp) != 1) {
        printf("Error reading integer at position %ld.\n", pos_idx);
        fclose(fp);
        return 1;
    }

    printf("Position %ld (byte offset %ld): value = %d\n", pos_idx, byte_offset, val);

    rewind(fp);
    printf("After rewind(), file position indicator is at byte offset: %ld\n", ftell(fp));

    fclose(fp);
    return 0;
}