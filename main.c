// MAIN.C ====================

#include <stdio.h>
#include <string.h>
#include "header.h"

int main() {
    int binary_size, redundancy_bit_size;
    int i;

    printf("Enter the DataWord (k) Length: ");
    scanf("%d", &binary_size);

    int codeword_len;
    printf("Enter the CodeWord (n) Length: ");
    scanf("%d", &codeword_len);

    printf("Enter the AugmentedDataWord (r) Length: ");
    scanf("%d", &redundancy_bit_size);

    char binary[binary_size + 1];
    printf("Enter the DataWord (k): ");
    scanf("%s", binary);

    char redundancy[redundancy_bit_size + 1];
    do {
        printf("Enter the AugmentedDataWord (r) (Length: %d): ", redundancy_bit_size);
        scanf("%s", redundancy);

        if (strlen(redundancy) != redundancy_bit_size) {
            printf("(ERROR) The AugmentedDataWord must be exactly %d long.\n", redundancy_bit_size);
        }
    } while (strlen(redundancy) != redundancy_bit_size);

    char extended_binary[binary_size + redundancy_bit_size + 1];
    strcpy(extended_binary, binary);
    strcat(extended_binary, redundancy);

    char crc[redundancy_bit_size + 1];
    char quotient[binary_size + 1];
    crc_division(extended_binary, binary_size, crc, quotient, redundancy_bit_size);
    printf("\n");

    printf("IDENTIFIED BITS FOR THE SENT CODEWORD (n): \n");
    identify_codeword_bits(extended_binary, codeword_len);
    printf("\n");

    printf("CRC DIVISION RESULTS: \n");
    printf("CodeWord (n) length is %d \n", codeword_len);
    printf("CodeWord (n) is %s \n", extended_binary);
    printf("Quotient is %s \n", quotient);
    printf("Remainder is %s \n", crc);
    printf("\n");

    printf("IDENTIFIED BITS FOR THE RECEIVED CODEWORD (n): \n");
    print_received_codeword(binary, crc, binary_size, redundancy_bit_size);
    char received_codeword[binary_size + redundancy_bit_size + 1];
    strcpy(received_codeword, binary);
    strcat(received_codeword, crc);
    identify_received_codeword_bits(received_codeword, codeword_len);
    printf("\n");

    printf("ERROR DETECTION: \n");
    if (check_no_errors(received_codeword, redundancy_bit_size)) {
        printf("No errors detected.\n\n");
        printf("ERROR CORRECTION: \n");
        printf("No errors to be corrected. \n");
    } else {
        identify_error_type(extended_binary, received_codeword, codeword_len);
        crc_division_for_received(received_codeword, binary_size, redundancy_bit_size);
        printf("Corrected Recieved CodeWord: %s%s \n", binary, redundancy);
    }

    return 0;
}

// HEADER.H ====================



// HEADER.C ====================
