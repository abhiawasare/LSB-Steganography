/*
Description:
This file contains the complete implementation of the decoding process. 
It validates the decoding arguments, opens the stego image, skips the BMP header, 
verifies the magic string, decodes the secret file extension, decodes the secret file size, 
and finally extracts the secret data from the image and stores it into the output file.
*/

#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#include "common.h"
#include "decode.h"
#include "types.h"


// This function checks and validates decoding command line arguments
Status read_and_validate_dec_args(char* argv[],DecodeInfo* decInfo)
{
    if(argv[2]==NULL) // Check if input file is provided or not
    {
        printf("Missing arguments....!\n");
        printf("Usage : ./a.out -d <input file> [output file]\n");
        return e_failure;
    }
    if(strstr(argv[2],".bmp")==NULL) // Check whether input file is a .bmp file
    {
        printf("Error : input file must be a .bmp %s\n", argv[2]);
        return e_failure;
    }

    decInfo->stego_image_fname = argv[2]; // Store stego image file name

   // Check whether user provided output file name
    if (argv[3] != NULL)
    {
        char str[70];
        strcpy(str, argv[3]);
        char *token = strtok(str, ".");
        decInfo->output_fname = malloc(50);
        strcpy(decInfo->output_fname , token);
    }
    else
    {
        // If output file name is not given, use default name
        printf("INFO: Output File not mentioned. creating stego_decoded.txt as default\n");
        decInfo->output_fname = malloc(50);
        strcpy(decInfo->output_fname, "output");
    }

    return e_success;
}

// This function controls the complete decoding process
Status do_decoding(DecodeInfo* decInfo)
{
    printf("INFO: Opening required files\n");

    if (open_dec_files(decInfo) == e_failure) // Open stego image file
    {
        printf("Error : failure opening file!\n");
        return e_failure;
    }

    printf("INFO: Opened %s\n", decInfo->stego_image_fname);

    fseek(decInfo->fptr_stego_image, 54, SEEK_SET); // Skip the first 54 bytes (BMP header)

    printf("INFO: Decoding Magic string Signature\n");
    if (decode_magic_string(decInfo) == e_failure) // Decode the magic string
    {
        printf("Error : decoding magic string!\n");
        return e_failure;
    }
    printf("INFO: Done\n");

    printf("INFO: Decoding Output File Extension Size\n");
    char extn_buffer[32];
    if (decode_secret_file_extn_size(decInfo, extn_buffer) == e_failure) // Decode secret file extension size
    {
        return e_failure;
    }
    printf("INFO: Done\n");

    printf("INFO: Decoding Output File Extension\n");
    if (decode_secret_file_extension(decInfo, extn_buffer) == e_failure)     // Decode secret file extension
    {
        printf("Error : decoding extension!\n");
        return e_failure;
    }
    printf("INFO: Done\n");

    // opening the output file
   decInfo->fptr_output = fopen(decInfo->output_fname, "w"); // Open output file for writing
    if (!decInfo->fptr_output)
    {
        printf("Error: Unable to open %s\n", decInfo->output_fname);
        return e_failure;
    }
    printf("INFO: Opened %s\n", decInfo->output_fname);
    printf("INFO: Done. Opened all required files\n");

    printf("INFO: Decoding %s File Size\n", decInfo->output_fname);

    // Decode secret file size
    uint secret_file_size = decode_secret_file_size(decInfo);
    if(secret_file_size==0)    
    {
        printf("Error: unable to decode the secret file size!\n");
        return e_failure;
    }
    printf("INFO: Done\n");

    printf("INFO: Decoding %s File Data\n", decInfo->output_fname);

    // Decode secret data and write into output file
    if (decode_secret_data(decInfo, secret_file_size) == e_failure)
    {
        printf("Error : decoding secret data!\n");
        return e_failure;
    }
    printf("INFO: Done\n");
    printf("INFO: ## Decoding Done Successfully ##\n");
    printf("INFO: This File is Created -> %s\n", decInfo->output_fname);

    return e_success;
}

// This function decodes magic string from LSB and compares with original
Status decode_magic_string(DecodeInfo *decInfo)
{
    char str[8];
    char temp[3];
    temp[2] = '\0';
    // Decode 2 characters of magic string
    for (int i = 0; i < 2; i++)
    {
        if(fread(str, 1, 8, decInfo->fptr_stego_image)!=8)
        {
            printf("Error : unable to read bytes for magic string!\n");
            return e_failure;
        }
        temp[i] = decode_byte_to_lsb(str);
    }
    // Compare decoded magic string with original
    if(strcmp(temp, MAGIC_STRING)!=0)
    {
        printf("Error : Decoded magic string is not equal! decoded = '%s'\n",temp);
        return e_failure;
    }
    return e_success;
}
// This function extracts one character from 8 image bytes
char decode_byte_to_lsb(char *image_bytes)
{
    unsigned char ch = 0;
    for (int i = 0; i < 8; i++)
    {
        ch = ch | ((image_bytes[i] & 1) << i);
    }

    return ch; // Return decoded characterter
}

// This function decodes the secret file extension size
Status decode_secret_file_extn_size(DecodeInfo* decInfo, char* extn_buffer)
{
    char buffer[8];
    if(fread(buffer,1,8,decInfo->fptr_stego_image)!=8)   // Read 8 bytes to decode extension size
    {
        printf("Error : unable to read extn size bytes!\n");
        return e_failure;
    }

    decInfo->size_extn = (int) decode_byte_to_lsb(buffer);
    printf("INFO: Decoded Extension Size is %d\n", decInfo->size_extn);

    // Validate extension size
    if(decInfo->size_extn<=0)
    {
        printf("Error : invalid extn size decoded!\n");
        return e_failure;
    }
    return e_success;
}

// This function decodes the secret file extension
Status decode_secret_file_extension(DecodeInfo* decInfo, char* extn_buffer)
{
    char buffer[8];
    for (int i = 0; i < decInfo->size_extn; i++)
    {
        if(fread(buffer, 1, 8, decInfo->fptr_stego_image)!=8)
        {
            printf("Error : unable to read extension bytes!\n");
            return e_failure;
        }
        extn_buffer[i] = decode_byte_to_lsb(buffer);
    }
    
    // Add null character at the end of extension
    extn_buffer[decInfo->size_extn] = '\0';
    // Attach extension to output file name
    strcat(decInfo->output_fname, extn_buffer);
    return e_success;
}

// This function decodes the size of secret file
uint decode_secret_file_size(DecodeInfo* decInfo)
{
    char buffer[32];
     // Read 32 bytes for secret file size
    if(fread(buffer,1,32,decInfo->fptr_stego_image) != 32)
    {
        printf("Error : cannot read secret file size!\n");
        return 0;
    }
    uint size = 0;
    // Extract each bit and form the file size
    for (int i = 0; i < 32; i++)
    {
        size |= (buffer[i] & 1) << i;
    }
    return size;
}

// This function decodes secret file data and stores in output file
Status decode_secret_data(DecodeInfo* decInfo, uint file_size)
{
    char buffer[8];
    unsigned char ch;
    
    for (int i = 0; i < file_size;i++)
    {
        if(fread(buffer,1,8,decInfo->fptr_stego_image) != 8)
        {
            printf("Error : unable to read the secret data!\n");
            return e_failure;
        }
        ch = decode_byte_to_lsb(buffer);

        // Write decoded byte into output file
        if(fputc(ch, decInfo->fptr_output)==EOF)
        {
            printf("Error : unable to write to output file!\n");
            return e_failure;
        }
    }
    return e_success;
}

// This function opens the stego image file for decoding
Status open_dec_files(DecodeInfo* decInfo)
{
    // Open stego.bmp file
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "r");
    // Error handling
    if(decInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_image_fname);
        return e_failure;
    }

    // No failure return e_success
    return e_success;
}