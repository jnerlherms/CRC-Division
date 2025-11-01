#ifndef HEADER_H
#define HEADER_H
#define DIVISOR "1011"
#include "header.c"

void crc_division(char data[], int data_len, char crc[], char quotient[], int crc_len);
void identify_codeword_bits(char codeword[], int codeword_len);
void identify_received_codeword_bits(char codeword[], int codeword_len);
void print_received_codeword(char dataword[], char crc[], int data_len, int crc_len);
void identify_error_type(char sent_codeword[], char received_codeword[], int codeword_len);
int check_no_errors(char received_codeword[], int redundancy_bit_size);
void crc_division_for_received(char received_codeword[], int data_len, int crc_len);

#endif
