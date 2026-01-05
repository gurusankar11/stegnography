#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

OperationType check_operation_type(char *argv[])
{
    if (strcmp(argv[1], "-e") == 0)
        return e_encode;
    else if (strcmp(argv[1], "-d") == 0)
        return e_decode;
    else
        return e_unsupported;
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("Usage:\n");
        printf("./lsb_steg -e <.bmp file> <.txt file> [output file]\n");
        printf("./lsb_steg -d <.bmp file> [output file]\n");
        return 1;
    }

    switch (check_operation_type(argv))
    {
    case e_encode:
        if (argc < 4)
        {
            printf("INFO: Encoding: ./lsb_steg -e <.bmp file> <.txt file> [output file]\n");
            return 1;
        }
        else
        {
            EncodeInfo encode;
            printf("INFO: Output File not mentioned. Creating steged_img.bmp as default\n");
            if (read_and_validate_encode_args(argv, &encode) == e_success)
            {
                printf("INFO: Opening required files\n");
                do_encoding(&encode);
            }
            else
            {
                printf("ERROR: Encoding validation failed\n");
            }
        }
        break;

    case e_decode:
        if (argc < 3)
        {
            printf("INFO: Decoding: ./lsb_steg -d <.bmp file> [output file]\n");
            return 1;
        }
        else
        {
            DecodeInfo decode;
            printf("INFO: ## Decoding Procedure Started ##\n");
            if (Read_and_validate_decode_args(argv, &decode) == e_success)
            {
                do_decoding(&decode);
            }
            else
            {
                printf("ERROR: Decoding validation failed\n");
            }
        }
        break;

    default:
        printf("Invalid mode: Use -e for encoding or -d for decoding\n");
        printf("Usage:\n");
        printf("./lsb_steg -e <.bmp file> <.txt file> [output file]\n");
        printf("./lsb_steg -d <.bmp file> [output file]\n");
        break;
    }

    return 0;
}
