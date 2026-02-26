/*
Description:
This file contains the structure and function declarations related to decoding. 
The DecodeInfo structure stores required information such as stego image name, 
output file name, file pointers, and extension size. 
It also declares all decoding-related functions. 
This file acts as a connecting link between the main file and decoding logic.
*/

#ifndef DECODE_H
#define DECODE_H

#include<stdio.h>
#include "types.h"

/* 
 * Structure to store information required for
 * encoding secret file to source Image
 * Info about output and intermediate data is
 * also stored
 */
typedef struct _DecodeInfo
{
    // /2 file names/
    char *stego_image_fname;
    char *output_fname;
    // /2 file pointers/
    FILE *fptr_stego_image;
    FILE *fptr_output;
    ///Decoding extn size/
    int size_extn;
} DecodeInfo;


//All the prototypes/
Status read_and_validate_dec_args(char *argv[], DecodeInfo *decInfo);
Status open_dec_files(DecodeInfo *decInfo);
Status do_decoding(DecodeInfo *decInfo);
Status decode_magic_string(DecodeInfo *decInfo);
char decode_byte_to_lsb(char *image_bytes);
Status decode_secret_file_extn_size(DecodeInfo *decInfo,char *extn_buffer);
Status decode_secret_file_extension(DecodeInfo *decInfo, char *extn_buffer);
uint decode_secret_file_size(DecodeInfo *decInfo);
Status decode_secret_data(DecodeInfo *decInfo, uint file_size);

#endif