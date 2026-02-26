/* 

Name : Abhijit Awasare
Project Name : Image Steganography Using LSB
Date : 05/12/2025
Description :
Steganography is a method of secretly hiding information inside another file,
which is called a cover file. In this project, 
image steganography is implemented using the LSB (Least Significant Bit) technique on a BMP image. 
A secret text file is hidden inside the image in such a way that there is no visible change in the image. 
Later, the hidden text is successfully extracted without affecting the image quality.

*/
#include <stdio.h>
#include<string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"


int main(int argc, char *argv[])
{
    EncodeInfo encInfo; // Structure for encoding information
    DecodeInfo decInfo; // Structure for decoding information

    if (argc < 2) // Check whether user gave minimum required arguments
    {
        printf("Error : No operation provided!\n");
        printf("Usage:\n");
        printf("For Encode : %s -e <input.bmp> <secret.txt> [output.bmp]\n", argv[0]);
        printf("For Decode : %s -d <input.bmp> [outut.txt]\n", argv[0]);
        return 1;  // Program ends with error
    }
    // Check whether user selected encode or decode
    OperationType op_type = check_operation_type(argv);
    if(op_type == e_encode) // If operation is encode
    {
        if(read_and_validate_encode_args(argv, &encInfo)==e_failure)  // Validate encoding arguments
        {
            printf("Error : validation failed!\n");
            return 1;
        }
        if(do_encoding(&encInfo) == e_failure) // Start encoding process
        {
            printf("Error : Encoding Output File\n");
        }
    }
    else if(op_type== e_decode)// If operation is decode
    {
        if(read_and_validate_dec_args(argv, &decInfo)==e_failure)  // Validate decoding arguments
        {
            printf("Error : validation failed!\n");
            return 1;
        }
        if(do_decoding(&decInfo)== e_failure)  // Start decoding process
        {
            printf("Error : Failure Decoding Input File\n");
        }
    } // If user gives wrong option
    else{
        printf("Error : Unsupported operation use -e or -d!\n");
    }
}
