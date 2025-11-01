#include <stdio.h>
#include <string.h>
#include "header.h"

void crc_division(char data[], int data_len, char crc[], char quotient[], int crc_len) {
    int i, j;
    char temp[data_len + crc_len + 1];
    strcpy(temp, data);

    for (i = 0; i < data_len; i++) {
        quotient[i] = temp[i];
        if (temp[i] == '1') {
            for (j = 0; j < 4; j++) {
                temp[i + j] = (temp[i + j] == DIVISOR[j]) ? '0' : '1';
            }
        }
    }

    strncpy(crc, temp + data_len, crc_len);
    crc[crc_len] = '\0';

    quotient[data_len] = '\0';

    return;
}

void identify_codeword_bits(char codeword[], int codeword_len) {
    int i;

    for (i = 0; i < codeword_len; i++) {
        if (i < 4) {
            printf("b%d: %c\n", 3 - i, codeword[i]);
        } else {
            printf("q%d: %c\n", codeword_len - 1 - i, codeword[i]);
        }
    }

    return;
}

void identify_received_codeword_bits(char codeword[], int codeword_len) {
    int i;
    for (i = 0; i < codeword_len; i++) {
        if (i < 4) {
            printf("b%d: %c\n", 3 - i, codeword[i]);
        } else {
            printf("q%d: %c\n", codeword_len - 1 - i, codeword[i]);
        }
    }

    return;
}

void print_received_codeword(char dataword[], char crc[], int data_len, int crc_len) {
    char received_codeword[data_len + crc_len + 1];

    strcpy(received_codeword, dataword);
    strcat(received_codeword, crc);
    printf("Received CodeWord: %s\n", received_codeword);

    return;
}

void identify_error_type(char sent_codeword[], char received_codeword[], int codeword_len) {
    int error_bits = 0;
    int start = -1;
    int end = -1;
    int i;

    for (i = 0; i < codeword_len; i++) {
        if (sent_codeword[i] != received_codeword[i]) {
            error_bits++;
            if (start == -1) {
                start = i;
            }
            end = i;
        }
    }

    if (error_bits == 1) {
        printf("The received codeword has a single-bit error.\n");
        if (start < 4) {
            printf("The error is located at identifier b%d\n", 3 - start);
        } else {
            printf("The error is located at identifier q%d\n", codeword_len - 1 - start);
        }
    } else if (error_bits > 1) {
        printf("The received codeword has a burst bit error.\n");
        printf("The burst error is located at: ");
        for (i = start; i <= end; i++) {
            if (i < 4) {
                printf("b%d", 3 - i);
            } else {
                printf("q%d", codeword_len - 1 - i);
            }
            if (i != end) {
                printf(", ");
            }
        }
        printf("\n");
    } else {
        printf("No errors detected in the received codeword.\n");
    }

    return;
}

int check_no_errors(char received_codeword[], int redundancy_bit_size) {
    int i;

    for (i = strlen(received_codeword) - redundancy_bit_size; i < strlen(received_codeword); i++) {
        if (received_codeword[i] != '0') {
            return 0;
        }
    }

    return 1;
}

void crc_division_for_received(char received_codeword[], int data_len, int crc_len) {
    char quotient[data_len + 1];
    char crc[crc_len + 1];
    crc_division(received_codeword, data_len, crc, quotient, crc_len);

    printf("\nERROR CORRECTION: \n");
    printf("Received CodeWord (n) is %s\n", received_codeword);
    printf("Quotient is %s\n", quotient);
    printf("Remainder is %s\n", crc);

    return;
}
