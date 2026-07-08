#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

int main(int argc, char *argv[])
{
    /* Check minimum arguments */
    if (argc < 3)
    {
        printf("Usage:\n");
        printf("./stego -e <source.bmp> <secret.txt> [stego.bmp]\n");
        printf("./stego -d <stego.bmp>\n");
        return 1;
    }

    /* Encoding Operation */
    if (strcmp(argv[1], "-e") == 0)
    {
        EncodeInfo encInfo;

        printf("INFO : Encoding Operation Selected\n");

        if (read_and_validate_encode_args(argv, &encInfo) == e_failure)
        {
            printf("ERROR : Encode Argument Validation Failed\n");
            return 1;
        }

        printf("INFO : Encode Argument Validation Successful\n");

        if (do_encoding(&encInfo) == e_success)
        {
            printf("INFO : Encoding Successful\n");
        }
        else
        {
            printf("ERROR : Encoding Failed\n");
            return 1;
        }
    }

    /* Decoding Operation */
    else if (strcmp(argv[1], "-d") == 0)
    {
        DecodeInfo decInfo;

        printf("INFO : Decoding Operation Selected\n");

        if (read_and_validate_decode_args(argv, &decInfo) == e_failure)
        {
            printf("ERROR : Decode Argument Validation Failed\n");
            return 1;
        }

        printf("INFO : Decode Argument Validation Successful\n");

        if (do_decoding(&decInfo) == e_success)
        {
            printf("INFO : Decoding Successful\n");
        }
        else
        {
            printf("ERROR : Decoding Failed\n");
            return 1;
        }
    }

    /* Invalid Option */
    else
    {
        printf("ERROR : Invalid Option\n");
        printf("Use -e for Encode or -d for Decode\n");
        return 1;
    }

    return 0;
}