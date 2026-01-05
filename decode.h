#ifndef DECODE_H
#define DECODE_H
#include<stdio.h>
#include "types.h" //contains user defined types

typedef struct _DecodeInfo
{
    /* stego Image info */
    char *stego_image_fname;
    FILE *fptr_stego_image;
    char image_data[8];

    /* Output File Info */
    char *output_fname;
    FILE *fptr_output;
    int extn_size;
    char extn_secret_file[4];
    long size_secret_file;

}DecodeInfo;

/* Read and validate Decode args from argv */
Status Read_and_validate_decode_args(char *argv[],DecodeInfo *DecInfo);


/* perform the decoding */
Status do_decoding(DecodeInfo *decInfo);

/* Get File pointers for i/p and o/p files */
Status open_files_decode(DecodeInfo *decInfo);

/* skip bmp image header */
Status skip_bmp_header(FILE *fptr_stego_image);

/* Decode Magic string */
Status decode_magic_string(DecodeInfo *decInfo);

/* Decode secret file extenstion size */
Status decode_secret_file_extn_size(DecodeInfo *decInfo);

/* Decode secret file extenstion */
Status decode_secret_file_edtn(DecodeInfo *decInfo);

/* decode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo);

/* Decode secret file data */
Status decode_secret_file_data(DecodeInfo*decInfo);

Status decode_image_to_data(char *data, int size,FILE *fptr_stego_image);

Status decode_byte_to_msb(char *data,char *image_buffer);

Status decode_size_to_msb(int *data, char *image_buffer);

#endif