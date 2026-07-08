#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include <string.h>
#include "types.h"
#include "common.h"

#define MAX_FILE_SUFFIX 20

typedef struct _DecodeInfo
{
    /* Stego image info */
    char *stego_image_fname;
    FILE *fptr_stego_image;

    /* Output file info */
    char *output_fname;
    FILE *fptr_output;

    /* Secret file info */
    char extn_secret_file[MAX_FILE_SUFFIX];
    long secret_file_size;

    /* Image buffer */
    char image_data[8];

} DecodeInfo;


/* Read and validate arguments */
Status read_and_validate_decode_args(char *argv[],DecodeInfo *decInfo);

/* Open files */
Status open_decode_files(DecodeInfo *decInfo);

/* Perform decoding */
Status do_decoding(DecodeInfo *decInfo);

/* Decode magic string */
Status decode_magic_string(DecodeInfo *decInfo);

/* Decode extension size */
Status decode_secret_file_extn_size(int *size,DecodeInfo *decInfo);

/* Decode extension */
Status decode_secret_file_extn(int size, DecodeInfo *decInfo);

/* Decode secret file size */
Status decode_secret_file_size(long *size, DecodeInfo *decInfo);

/* Decode secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Decode one byte */
char decode_byte_from_lsb(char *image_buffer);

#endif