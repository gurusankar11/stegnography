#include <stdio.h>
#include<string.h>
#include "encode.h"
#include "types.h"
#include "common.h"

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);    

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);
                          
    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    if(strstr(argv[2],".bmp"))
    {
        encInfo->src_image_fname = argv[2];
    }
    else
    {
        return e_failure;
    }
    /* First condition --> check the .bmp present or not (argv[2]) 
        -> True
            --> Store the file in src_image_fname variable
        -> False
            --> return e_failure; */
    
    char arr[10][10] = {".c",".txt",".sh",".html",".py"};
    int flag = 0;
    for(int i = 0;i<5;i++)
    {
        if(strstr(argv[3] , arr[i]))
        {
            strcpy(encInfo->extn_secret_file,arr[i]);
            encInfo->secret_extn_size = strlen(arr[i]);
            flag = 1 ;
            break;
        }
    }
    if(flag == 1)
    {
        encInfo->secret_fname = argv[3];

    }
    else
    {
        return e_failure;
    }

    /* Second condition --> check the extension based on your idea (like :-  ".txt", ".c", ".sh")
        -> True
            --> Store the file in secret_fname variable
        -> False
            --> return e_failure; */

    if(argv[4]!=NULL)
    {
        if(strstr(argv[4],".bmp"))
        {
            encInfo->stego_image_fname = argv[4];
        }
        else
        {
            return e_failure;
        }
    }
    else
    {
        encInfo->stego_image_fname = " stego.bmp";
    }

    return e_success;
}

    /* Third condition --> check the argv[4] is NULL or not
        -> True
            check the .bmp present or not (argv[4])
                -> True 
                    --> store the file in stego_image_fname variable
                -> False
                    --> return e_failure;
        -> False 
            store the default file name in stego_image_fname variable 
                stego_image_fname = " stego.bmp" */

    //return e_success;

/* perform the encoding */
Status do_encoding(EncodeInfo *encInfo)
{
    if(open_files(encInfo)!= e_success)
    {
        return e_failure;
    }
    if(check_capacity(encInfo)!= e_success)
    {
        return e_failure;
    }
    if(copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image)!= e_success)
    {
        return e_failure;
    }
    if(encode_magic_string(MAGIC_STRING,encInfo)!= e_success)
    {
        return e_failure;
    }
    if(encode_secret_file_extn_size(encInfo->secret_extn_size,encInfo) != e_success)
    {
        return e_failure;
    }
    if(encode_secret_file_extn(encInfo->extn_secret_file,encInfo) != e_success)
    {
        return e_failure;
    }
    if(encode_secret_file_size(encInfo->size_secret_file,encInfo) != e_success)
    {
        return e_failure;
    }
    if(encode_secret_file_data(encInfo)!= e_success)
    {
        return e_failure;
    }
    if(copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image)!= e_success)
    {
        return e_failure;
    }
}
Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);
    int size = 54 + (2 + 4 + encInfo->secret_extn_size + 4 + encInfo->size_secret_file) * 8;
    if(encInfo->image_capacity > size)
    {
        printf("This file has the capacity to store our secret data.\n");
        return e_success;
    }
    else
    {
        return e_failure;
    }

}
uint get_file_size(FILE *fptr)
{
    fseek(fptr,0,SEEK_END);
    return ftell(fptr);
}
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    printf("Copying Header\n");
    rewind(fptr_src_image);
    rewind(fptr_dest_image);
    char buffer[54]; 
    fread(buffer,54,1,fptr_src_image);
    fwrite(buffer,54,1,fptr_dest_image);
    printf("Copying Header Done\n");
    return e_success; 
    /* reset the both points at zero th position
       read 54 bytes for buautiful.bmp
       write 54 bytes int stego_img.bmp
       return e_success */
}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    printf("Enoding Magic string\n");
    char buffer[strlen(magic_string)];
    strcpy(buffer,magic_string);
    encode_data_to_image(buffer,strlen(magic_string),encInfo->fptr_src_image,encInfo->fptr_stego_image);
    printf("Encoding magic string done\n");
    return e_success;
    /* run a loop magic_string length time
       read 8 bytes of data from beautiful.bmp
       encode_byte_to_lsb(magic_string[i],image_buffer)==e_success
            write 8 bytes of encoded image_buffer into stego_img.bmp */
}
Status encode_secret_file_extn(const char *extn_secret_file,EncodeInfo *encInfo)
{
    char buffer[strlen(encInfo->extn_secret_file)];
    strcpy(buffer,encInfo->extn_secret_file);
    encode_data_to_image(buffer,strlen(encInfo->extn_secret_file),encInfo->fptr_src_image,encInfo->fptr_stego_image);
    return e_success;     
}
Status encode_data_to_image(char *data,int size,FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char buffer[8];
    for(int i =0;i<size;i++)
    {
        fread(buffer,1,8,fptr_src_image);
        if(encode_byte_to_lsb(data[i],buffer)==e_success)
        {
            fwrite(buffer,1,8,fptr_stego_image);
        }
    }
    return e_success;
    /* * run a loop upto length time
       * read 8 bytes of data from beautiful.bmp
       * encode_byte_to_lsb(data[i],image_buffer) == e_success
       * write 8 bytes of encoded image_buffer into stego_img.bmp */
}
Status encode_byte_to_lsb(char data,char *image_buffer)
{
    for(unsigned int i = 0;i<8;i++)
    {
         //clear the lsb of image buffer 
        image_buffer[i] = image_buffer[i] & ~1;

        //get the MSB 1bit from data
        //unsigned char get = data & (1<<(7-i))
        unsigned char get = (data >> (7-i)) & 1;

        //shift the 1 bit of data to lsb side
        //get = (get >> (7-i));

        //merge the both data
        image_buffer[i] = image_buffer[i] | get;

    }  
    return e_success;
}
Status encode_size_to_lsb(int data, char *image_buffer)
{
    for(int i=0;i<32;i++)
    {
        image_buffer[i] = image_buffer[i] & ~1;
        unsigned int get = (data >> (31-i)) & 1;
        image_buffer[i] = image_buffer[i] | get;
    }
    return e_success;
}
Status encode_secret_file_extn_size(long secret_extn_size,EncodeInfo *encInfo)
{
    char buffer[32];
    fread(buffer,32,1,encInfo->fptr_src_image);
    encode_size_to_lsb(encInfo->secret_extn_size,buffer);
    fwrite(buffer,32,1,encInfo->fptr_stego_image);
    return e_success;
}
Status encode_secret_file_size(long size_secret_file, EncodeInfo *encInfo)
{
    char buffer[32];
    fread(buffer,32,1,encInfo->fptr_src_image);
    encode_size_to_lsb(encInfo->size_secret_file,buffer);
    fwrite(buffer,32,1,encInfo->fptr_stego_image);
    return e_success;
}
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    printf("Info: Encoding %s File data\n",encInfo->secret_fname);
    char buffer[encInfo->size_secret_file];
    rewind(encInfo->fptr_secret);
    fread(buffer,1,encInfo->size_secret_file,encInfo->fptr_secret);
    encode_data_to_image(buffer,encInfo->size_secret_file,encInfo->fptr_src_image,encInfo->fptr_stego_image);
    printf("Done\n");
    return e_success;
}
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    printf("Info: Copying left over data\n");
    char ch;
    while(fread(&ch,sizeof(char),1,fptr_src)>0)
    {
        fwrite(&ch,sizeof(char),1,fptr_dest);
    }
    return e_success;
}
