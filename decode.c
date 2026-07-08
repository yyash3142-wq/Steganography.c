#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "decode.h"
#include "common.h"
#include "types.h"

/* Read and validate arguments */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if(argv[2] == NULL)
    {
        printf("Stego image file not provided\n");
        return e_failure;
    }

    decInfo->stego_image_fname = argv[2];

    if(argv[3] != NULL)
    {
        decInfo->output_fname = argv[3];
    }
    else
    {
        decInfo->output_fname = "output";
    }

    return e_success;
}

/* Open files */
Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname,"r");

    if(decInfo->fptr_stego_image == NULL)
    {
        printf("Unable to open stego image\n");
        return e_failure;
    }

    return e_success;
}

/* Decode one byte */
char decode_byte_from_lsb(char *image_buffer)
{
    char ch = 0;

    for(int i = 0; i < 8; i++)
    {
        ch = ch | ((image_buffer[i] & 1) << i);
    }

    return ch;
}

/* Decode magic string */
Status decode_magic_string(DecodeInfo *decInfo)
{
    char magic[strlen(MAGIC_STRING) + 1];

    for(int i = 0; i < strlen(MAGIC_STRING); i++)
    {
        fread(decInfo->image_data,1,8,decInfo->fptr_stego_image);

        magic[i] = decode_byte_from_lsb(decInfo->image_data);
    }

    magic[strlen(MAGIC_STRING)] = '\0';

    if(strcmp(magic, MAGIC_STRING) == 0)
    {
        return e_success;
    }

    printf("\nMAGIC STRING MISMATCH \n");

    return e_failure;
}

/* Decode extension size */
Status decode_secret_file_extn_size(int *size, DecodeInfo *decInfo)
{
    *size = 0;

    char *ptr = (char *)size;

    for(int i = 0; i < sizeof(int); i++)
    {
        fread(decInfo->image_data,1,8,decInfo->fptr_stego_image);

        ptr[i] =decode_byte_from_lsb(decInfo->image_data);
    }

    return e_success;
}

/* Decode extension */
Status decode_secret_file_extn(int size,DecodeInfo *decInfo)
{
    for(int i = 0; i < size; i++)
    {
        fread(decInfo->image_data,1,8,decInfo->fptr_stego_image);

        decInfo->extn_secret_file[i] = decode_byte_from_lsb(decInfo->image_data);
    }

    decInfo->extn_secret_file[size] = '\0';
    return e_success;
}

/* Decode secret file size */
Status decode_secret_file_size(long *size, DecodeInfo *decInfo)
{
    *size = 0;

    char *ptr = (char *)size;

    for(int i = 0; i < sizeof(int); i++)
    {
        fread(decInfo->image_data,1,8,decInfo->fptr_stego_image);

        ptr[i] = decode_byte_from_lsb(decInfo->image_data);
    }

    return e_success;
}

/* Decode secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char ch;

    for(long i = 0; i < decInfo->secret_file_size; i++)
    {
        fread(decInfo->image_data,1,8,decInfo->fptr_stego_image);
        ch = decode_byte_from_lsb(decInfo->image_data);
        printf("%c" , ch);
        fwrite(&ch,1,1,decInfo->fptr_output);
    }

    printf("\n");

    return e_success;
}

/* Main decode function */
Status do_decoding(DecodeInfo *decInfo)
{
    int extn_size;

    if(open_decode_files(decInfo) == e_failure)
        return e_failure;

    /* Skip BMP header */
    fseek(decInfo->fptr_stego_image,54,SEEK_SET);

    /* Decode magic string */
    if(decode_magic_string(decInfo) == e_failure)
        return e_failure;

    
    
    /* Decode extension size */
    decode_secret_file_extn_size(&extn_size,decInfo);
    /* Decode extension */
    decode_secret_file_extn(extn_size,decInfo);
    printf("MAGIC STRING MATCHED\n");
    printf("File Extension     : %s\n" , decInfo->extn_secret_file);
    char output_file[50];
    strcpy(output_file, decInfo->output_fname);
    strcat(output_file, decInfo->extn_secret_file);
    decInfo->fptr_output = fopen(output_file,"w");
    if(decInfo->fptr_output == NULL)
    {
        printf("Output file creation failed\n");
        return e_failure;
    }
    /* Decode file size */
    decode_secret_file_size(&decInfo->secret_file_size,decInfo);
    printf("Secret File Size  : %ld Bytes\n" ,decInfo->secret_file_size);
    printf("\nDecoded Secret Data : "); /* Decode file data */
    decode_secret_file_data(decInfo);
    printf("DECODING COMPLETED SUCCESSFULLY\n");
    fclose(decInfo->fptr_output);

    return e_success;
}