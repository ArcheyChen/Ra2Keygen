#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

void GenerateSerialNumber(char *input_chars, char *output_buffer) {
    int group_size;
    int end_boundary;
    unsigned int checksum_part1;
    unsigned int uVar1;
    int iVar2;
    int multiplier;
    int power_of_ten;
    
    // First part calculation (6-digit groups, mod 97)
    checksum_part1 = 0;
    multiplier = -5;
    do {
        iVar2 = 1;
        group_size = 6;
        do {
            iVar2 = iVar2 * 10;
            group_size = group_size - 1;
        } while (group_size != 0);
        
        power_of_ten = 0;
        group_size = multiplier + 7;
        while (1) {
            end_boundary = 0x12;  // 18 in decimal
            if (group_size < 0x13) {  // 19 in decimal
                end_boundary = group_size;
            }
            if (end_boundary <= multiplier) break;
            if (-1 < multiplier) {
                power_of_ten = power_of_ten + (input_chars[multiplier] - 0x30) * iVar2;
            }
            iVar2 = iVar2 / 10;
            multiplier = multiplier + 1;
        }
        checksum_part1 = (power_of_ten + checksum_part1) % 0x61;  // mod 97
        multiplier = group_size;
    } while (group_size < 0x12);  // while < 18
    
    // Second part calculation (4-digit groups, mod 93)
    uVar1 = 0;
    multiplier = 0;
    do {
        iVar2 = 1;
        group_size = 4;
        do {
            iVar2 = iVar2 * 10;
            group_size = group_size - 1;
        } while (group_size != 0);
        
        power_of_ten = 0;
        group_size = multiplier + 5;
        while (1) {
            end_boundary = 0x12;  // 18 in decimal
            if (group_size < 0x13) {  // 19 in decimal
                end_boundary = group_size;
            }
            if (end_boundary <= multiplier) break;
            if (-1 < multiplier) {
                power_of_ten = power_of_ten + (input_chars[multiplier] - 0x30) * iVar2;
            }
            iVar2 = iVar2 / 10;
            multiplier = multiplier + 1;
        }
        uVar1 = (power_of_ten + uVar1) % 0x5d;  // mod 93
        multiplier = group_size;
    } while (group_size < 0x12);  // while < 18
    
    // Format output string: XXXXXX-XXXXXX-XXXXXX-####
    sprintf(output_buffer, "%c%c%c%c%c%c-%c%c%c%c%c%c-%c%c%c%c%c%c-%04u",
            input_chars[0], input_chars[1], input_chars[2], input_chars[3], input_chars[4], input_chars[5],
            input_chars[6], input_chars[7], input_chars[8], input_chars[9], input_chars[10], input_chars[11],
            input_chars[12], input_chars[13], input_chars[14], input_chars[15], input_chars[16], input_chars[17],
            checksum_part1 * 100 + uVar1);
}

int main(int argc, char *argv[]) {
    char input_chars[19];
    char output_buffer[256];
    int no_correction = 0;
    char *debug_prefix = NULL;
    
    // Check for flags
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--no-correction") == 0) {
            no_correction = 1;
            // Shift remaining arguments
            for (int j = i; j < argc - 1; j++) {
                argv[j] = argv[j + 1];
            }
            argc--;
            i--;
        } else if (strncmp(argv[i], "--debug-prefix=", 15) == 0) {
            debug_prefix = argv[i] + 15;
            // Shift remaining arguments
            for (int j = i; j < argc - 1; j++) {
                argv[j] = argv[j + 1];
            }
            argc--;
            i--;
        }
    }
    
    if (argc == 2) {
        // Use provided 18 digits
        char *input = argv[1];
        int j = 0;
        
        for (int i = 0; input[i] != '\0' && j < 18; i++) {
            if (input[i] >= '0' && input[i] <= '9') {
                input_chars[j++] = input[i];
            }
        }
        
        if (j != 18) {
            printf("Error: Need exactly 18 digits\n");
            return 1;
        }
        
        // Auto-correct to 0207 unless --no-correction is used
        if (!no_correction && (input_chars[0] != '0' || input_chars[1] != '2' || 
            input_chars[2] != '0' || input_chars[3] != '7')) {
            input_chars[0] = '0';
            input_chars[1] = '2';
            input_chars[2] = '0';
            input_chars[3] = '7';
        }
        
        input_chars[18] = '\0';
        GenerateSerialNumber(input_chars, output_buffer);
        printf("%s\n", output_buffer);
        
    } else if (argc == 1) {
        if (debug_prefix) {
            // Debug mode: single output with custom prefix
            int prefix_len = strlen(debug_prefix);
            
            if (prefix_len > 18) {
                printf("Error: Prefix too long (max 18 digits)\n");
                return 1;
            }
            
            // Copy prefix
            for (int i = 0; i < prefix_len; i++) {
                input_chars[i] = debug_prefix[i];
            }
            
            // Fill remaining positions with random digits
            srand(time(NULL));
            for (int i = prefix_len; i < 18; i++) {
                input_chars[i] = '0' + (rand() % 10);
            }
            
            input_chars[18] = '\0';
            GenerateSerialNumber(input_chars, output_buffer);
            printf("%s\n", output_buffer);
            
        } else {
            // Normal mode: Generate both RA2 and YR versions
            srand(time(NULL));
            
            // RA2 Original (025 prefix)
            input_chars[0] = '0';
            input_chars[1] = '2';
            input_chars[2] = '5';
            for (int i = 3; i < 18; i++) {
                input_chars[i] = '0' + (rand() % 10);
            }
            input_chars[18] = '\0';
            GenerateSerialNumber(input_chars, output_buffer);
            printf("RA2: %s\n", output_buffer);
            
            // Yuri's Revenge (050 prefix)  
            input_chars[0] = '0';
            input_chars[1] = '5';
            input_chars[2] = '0';
            for (int i = 3; i < 18; i++) {
                input_chars[i] = '0' + (rand() % 10);
            }
            input_chars[18] = '\0';
            GenerateSerialNumber(input_chars, output_buffer);
            printf("YR:  %s\n", output_buffer);
        }
    } else {
        printf("Usage: %s [--no-correction] [--debug-prefix=XXXX] [18-digits]\n", argv[0]);
        printf("  No args: Generate RA2 (025) and YR (050) serials\n");
        printf("  With digits: Calculate checksum for given 18 digits\n");
        printf("  --debug-prefix=XXXX: Use custom prefix, fill rest randomly\n");
        return 1;
    }
    
    return 0;
}