#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "decode.h"
#include "types.h"
#include "common.h"

Status Read_and_validate_decode_args(char *argv[], DecodeInfo *DecInfo)
{
    if (strstr(argv[2], ".bmp"))
    {
        DecInfo->stego_image_fname = argv[2];
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

Status do_decoding(DecodeInfo *decInfo)
{
    if (open_files_decode(decInfo) != e_success)
    {
        printf("Error: Failed to open stego image file.\n");
        return e_failure;
    }

    if (skip_bmp_header(decInfo->fptr_stego_image) != e_success)
    {
        printf("Error: Failed to skip BMP header.\n");
        return e_failure;
    }

    if (decode_magic_string(decInfo) != e_success)
    {
        printf("Error: Magic string mismatch or decoding failed.\n");
        return e_failure;
    }

    if (decode_secret_file_extn_size(decInfo) != e_success)
    {
        printf("Error: Failed to decode secret file extension size.\n");
        return e_failure;
    }

    if (decode_secret_file_edtn(decInfo) != e_success)
    {
        printf("Error: Failed to decode secret file extension.\n");
        return e_failure;
    }

    // Prepare output filename
    char output_filename[20];
    sprintf(output_filename, "decoded%s", decInfo->extn_secret_file);
    decInfo->output_fname = output_filename;

    decInfo->fptr_output = fopen(output_filename, "w");
    if (decInfo->fptr_output == NULL)
    {
        perror("fopen");
        printf("Error: Unable to create output file\n");
        return e_failure;
    }

    if (decode_secret_file_size(decInfo) != e_success)
    {
        printf("Error: Failed to decode secret file size.\n");
        return e_failure;
    }

    if (decode_secret_file_data(decInfo) != e_success)
    {
        printf("Error: Failed to decode secret file data.\n");
        return e_failure;
    }

    printf("Decoding successful. Secret data saved in file: %s\n", decInfo->output_fname);
    return e_success;
}

Status open_files_decode(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "r");
    if (decInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        return e_failure;
    }
    return e_success;
}

Status skip_bmp_header(FILE *fptr_stego_image)
{
    fseek(fptr_stego_image, 54, SEEK_SET);
    return e_success;
}

Status decode_magic_string(DecodeInfo *decInfo)
{
    char buffer[3] = {0}; // MAGIC_STRING is 2 chars + '\0'
    char mag_str[10];
    decode_image_to_data(buffer, 2, decInfo->fptr_stego_image);

    printf("Enter magic string :  ");
    scanf(" %s",mag_str);
    if (strcmp(buffer, mag_str ) != 0)
    {
        return e_failure;
    }

    printf("Magic string decoded and verified.\n");
    return e_success;
}

Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    char buffer[32];
    fread(buffer, 1, 32, decInfo->fptr_stego_image);
    decInfo->extn_size = 0;
    decode_size_to_msb(&decInfo->extn_size, buffer);
    return e_success;
}

Status decode_secret_file_edtn(DecodeInfo *decInfo)
{
    for (int i = 0; i < decInfo->extn_size; i++)
    {
        char buffer[8];
        fread(buffer, 1, 8, decInfo->fptr_stego_image);
        decode_byte_to_msb(&decInfo->extn_secret_file[i], buffer);
    }
    decInfo->extn_secret_file[decInfo->extn_size] = '\0';
    return e_success;
}

Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char buffer[32];
    fread(buffer, 1, 32, decInfo->fptr_stego_image);
    decInfo->size_secret_file = 0;
    decode_size_to_msb((int *)&decInfo->size_secret_file, buffer);
    return e_success;
}

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char buffer[8];
    char ch;

    for (int i = 0; i < decInfo->size_secret_file; i++)
    {
        fread(buffer, 1, 8, decInfo->fptr_stego_image);
        decode_byte_to_msb(&ch, buffer);
        fputc(ch, decInfo->fptr_output);
    }
    return e_success;
}

Status decode_image_to_data(char *data, int size, FILE *fptr_stego_image)
{
    char buffer[8];

    for (int i = 0; i < size; i++)
    {
        fread(buffer, 8, 1, fptr_stego_image);
        decode_byte_to_msb(&data[i], buffer);
    }

    return e_success;
}

Status decode_byte_to_msb(char *data, char *image_buffer)
{
    *data = 0;
    for (unsigned int i = 0; i < 8; i++)
    {
        char get = image_buffer[i] & 1;
        *data = (*data << 1) | get;
    }
    return e_success;
}

Status decode_size_to_msb(int *data, char *image_buffer)
{
    *data = 0;
    for (int i = 0; i < 32; i++)
    {
        int get = image_buffer[i] & 1;
        *data = (*data << 1) | get;
    }
    return e_success;
}
