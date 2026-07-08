
#include<stdio.h>
#include<string.h>
#include "encode.h"
#include "common.h"


//defination to check the operation type which one should do
// checking if 2nd argument is what and based on that the operation is done
OperationType Check_operation_type(char *argv[])
{
        if(strcmp(argv[1],"-e")==0)        // Checking if the argument is -e means it do the encoding 
        {
            return e_encode;      
        }
        else if(strcmp(argv[1],"-d")==0)    // Checking if the argument is -d means it do the decoding 
        {
            return e_decode;
        }
        else
        {
            printf("Invalid operation!\n");
            return e_unsupported;              
        }
}

//To validate the file whether its .bmp file or not
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    // To check source image file is present or not
        if(argv[2]==NULL)
        {
            printf("File doesnot exist\n");
            return e_failure;
        }
    // To check source image file is .bmp file or not
        if(check_bmp_file(argv[2])==e_failure)                        
        {
            printf("Invalid BMP file\n");
            return e_failure;
        }
    // If source image present and its .bmp file then store in structure member
        encInfo->src_image_fname = argv[2]; 
                       
    // To check secrete file is present or not
        if(argv[3]==NULL)
        {
            printf("Secret File doesnot exist\n");              
            return e_failure;
        }
    // If secrete file is present then store it in structure member 
        encInfo -> secret_fname = argv[3] ; 
    // Extract extension from secret file 
        char *extn = strrchr(argv[3], '.');               
            if(extn != NULL)
            {
                strcpy(encInfo->extn_secret_file, extn);           
                printf("Secret file extension : %s\n",encInfo->extn_secret_file);   
            }
            else
            {
                printf("No extension found in secret file\n");
                return e_failure;
            }

    // To check the destination or stego image is present or not
    // If not present then create the file with default name                
        if(argv[4]!=NULL)
        {                      
            int en_ret = check_bmp_file(argv[4]);                     
            if(en_ret == e_failure)
            {
                printf("File is not .bmp file\n");
                return e_failure;
            }
            encInfo->stego_image_fname = argv[4];         
        }
        else
        {
         encInfo-> stego_image_fname = "default_fname.bmp";  
        }


    // No failure return e_success
        return e_success;
    
}

// To check the image file is .bmp file or not
Status check_bmp_file(char *fname)
{
    // Find dot in filename
        char *dot = strchr(fname, '.');                  

    // Check dot found or not
        if(dot != NULL)
        {
            if(strcmp(dot, ".bmp") == 0)                      
            {
                printf("Given file is .bmp file\n");
                return e_success;
            }
            else
            {
                printf("Error: File is not .bmp\n");
                return e_failure;
            }
        }
        else
        {
        printf("Error: No extension found\n");
        return e_failure;
        }
}

Status do_encoding(EncodeInfo *encInfo)
{
        
    // To check file opens or not
        if(open_files(encInfo))                                  //e_failure =1 if open file return 1 means the file does not opened
        {
            printf("[ERROR] Source image not opened successfully\n");
            return e_failure;
        }
        printf("[SUCCESS] Files opened successfully\n");        //if open file return 0 means file opened successfully

    // To check the Capacity 
        if(check_capacity(encInfo))                            //return 1 means the size is not enough to store 
        {
            printf("[ERROR] File size is not enough to store data\n");
            return e_failure;
        } 
        printf("[SUCCESS] Enough space available for encoding\n");             // return 0 means we have enough space

    // copy the header contents of RGB to stego image without any change
        if(copy_bmp_header(encInfo))                          //return 1 means failed to copy the header from source to destination
        {
            printf("[ERROR] Image header copy failed\n");
            return e_failure;
        }
        printf("[SUCCESS] BMP header copied successfully\n");  // return 0 copied header successfully

    // 1. Encode the magic string to RGB data
        if(encode_magic_string(MAGIC_STRING, encInfo))                //return 1 failed to encode magic string
        {
            printf("[ERROR] Magic string encoding failed\n");
            return e_failure;
        }
        printf("[SUCCESS] Magic string encoded successfully\n");       //return 0 encoded successfully

    // 2. Encode the secret file extn size
        if(encode_secret_file_extn_size(strlen(encInfo->extn_secret_file),encInfo))     // return 1 failed to encode the secret file extn size
        {
            printf("[ERROR] Secret file extension size encoding failed\n");
            return e_failure;
        }
        printf("[SUCCESS] Secret file extension size encoded\n"); // return 0 successfully encoded

    // 3. Encode the secret file extn
        if(encode_secret_file_extn(encInfo))                               //return 1 failed to encode secret  file extn
        {
            printf("[ERROR] Secret file extension encoding failed\n");
            return e_failure;
        }
        printf("[SUCCESS] Secret file extension encoded\n");     // return 0 encoded successfully

    // 4. Encode Secret file size
        if(encode_secret_file_size(encInfo->size_secret_file,encInfo))                                        //return 1 failed to encode secrete file size
        {
            printf("[ERROR] Secret file size encoding failed\n");
            return e_failure;
        }
        printf("[SUCCESS] Secret file size encoded\n");             // return 0 encoded secret file size successfully

    //5. Encode Secret file data 
        if(encode_secret_file_data(encInfo))                                       //return 1 failed to encode secret data
        {
            printf("[ERROR] Secret file data encoding failed\n");
            return 0;
        }
        printf("[SUCCESS] Secret file data encoded\n");           //return 0 encoded secret file data successfully

    // 6. Copy remaining file data 
        if(copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image))  //return 1 failed to remaining data
        {
            printf("[ERROR] Copying remaining image data failed\n");
            return e_failure;
        }
        printf("[SUCCESS] Remaining image data copied successfully\n");               //return 0 copied the remaining data successfully

        printf("ENCODING COMPLETED SUCCESSFULLY\n");
        return e_success;
}

// This function used to check wether the file opened properly or not
Status open_files(EncodeInfo *encInfo)
{
        encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");                     // Src Image file opened in read mode

    // Do Error handling
        if (encInfo->fptr_src_image == NULL)                                             //failed to open the source image file
        {
            printf("ERROR: Unable to open file %s\n", encInfo->src_image_fname); 

            return e_failure;
        }

        printf("Source file(.bmp) opened Successfully\n");

        encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");                             // Secret file opened in read mode 
    
    // Do Error handling
        if (encInfo->fptr_secret == NULL)                                                       //failed to open secret file
        {
            printf("ERROR: Unable to open file %s\n", encInfo->secret_fname);

            return e_failure;
        }
        printf( "Secret file opened Successfully\n");

    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");   // Stego Image file opened in write mode
    
    // Do Error handling
        if (encInfo->fptr_stego_image == NULL)                              //failed to open the stego image file
        {
            printf("ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

            return e_failure;
        }
        printf("Stego image file opened Successfully\n");

    // No failure return e_success
        
        return e_success;                                                  // if all the files opened sucessfully return 0
}

// To check the capacity 
Status check_capacity(EncodeInfo *encInfo)
{
    uint total_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);
    uint RGB_size = total_capacity - 54;
    uint required_size = (strlen(MAGIC_STRING) * 8) +(sizeof(int) * 8) +(strlen(encInfo->extn_secret_file) * 8) +(sizeof(int) * 8) +(encInfo->size_secret_file * 8);

    printf("Total Secret File Size   : %lu Bytes\n",encInfo->size_secret_file);
   
      if (required_size < RGB_size)
    {
        return e_success;
    }
    printf("The capacity is not enough to store\n");
    return e_failure;
}

//To check .bmp file size
uint get_image_size_for_bmp(FILE *fptr_image)
{
        uint width, height;
    // Seek to 18th byte
        fseek(fptr_image, 18, SEEK_SET);                    // width present from 18th position

    // Read the width (an int)
        fread(&width, sizeof(int), 1, fptr_image);           // to calculate the  total RGB data // to reads 4 bytes // for width
        //printf("width = %u\n", width);

    // Read the height (an int)
        fread(&height, sizeof(int), 1, fptr_image);          // to read 4 bytes for height
        //printf("height = %u\n", height);
        rewind(fptr_image);
    // Return image capacity
        int totalsize = width * height * 3;                   // 3 because RGB 1 pixel = 3
        return totalsize;
}
// To check the secret file size
uint get_file_size(FILE *fptr) // this will return .txt file size
{
    fseek(fptr, 0, SEEK_END); // to pass the file pointer to end of the file
    int size = ftell(fptr);   // to the position
    rewind(fptr);

    return size;
}


// To copy the header to stego image
Status copy_bmp_header(EncodeInfo *encInfo)
{
    char header[54];      // Temporary buffer to store BMP header

    rewind(encInfo->fptr_src_image);    // To keep the offset to starting point

    // Read 54 bytes from source image
    if(fread(header, 1, 54, encInfo->fptr_src_image) != 54)
    {
        printf("Error: Copying image header is failed\n");
        return e_failure;
    }

    // Write 54 bytes to destination image
    if(fwrite(header, 1, 54, encInfo->fptr_stego_image) != 54)
    {
        printf("Error: Failed to write the header to destination file\n");
        return e_failure;
    }

    // No failure return e_success
    return e_success;
}

Status encode_byte_to_lsb(char data, char image_buffer[])
{
    // Check if buffer is empty 
        if(image_buffer == NULL)
            return e_failure;
    // To encode 1 bit we need 8 bytes so loop runs 8 times
        for(int i = 0; i < 8; i++)
        {
            /* Clear LSB */
                image_buffer[i] = image_buffer[i] & 0xFE;

            /* Encode data bit (LSB to MSB) */
                image_buffer[i] = image_buffer[i] |((data >> i) & 1);
        }

        return e_success;
}
   
//1. To Encode the magic string to stego image
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    // loop runs till the end of the string length
        for(int i=0; i< strlen(magic_string); i++)
        {
        
            //reads 8 bytes of data 
                if(fread(encInfo->image_data,8,1,encInfo->fptr_src_image)!=1)  
                return e_failure; 

            //No failure in reading then
            //Encode the RGB data each byte last bit as magic string bit
                encode_byte_to_lsb(magic_string[i], encInfo->image_data);
            
            //reads 8 bytes of data 
                if(fwrite(encInfo->image_data,8,1,encInfo->fptr_stego_image)!=1)               
                return e_failure;
        }
            // No failure in reading and writing then return sucess
                return e_success;
        

}
//2. To Encode the secret file extn size to stego image
Status encode_secret_file_extn_size(long file_size,EncodeInfo *encInfo)
{
            // pointer to access each character.  & because size is normal variable
        char *ptr = (char *)&file_size;
        for(int i = 0; i < sizeof(int); i++)
        {
        // Read 8 bytes from source image
            if(fread(encInfo->image_data, 8, 1,encInfo->fptr_src_image) != 1)
            {
                printf("Error: Reading of data from source image file failed\n");
                return e_failure;
            }

        //No failure in reading then
        // Encode one byte into LSB
            encode_byte_to_lsb(ptr[i], encInfo->image_data);

        // Write encoded data into stego image
            if(fwrite(encInfo->image_data, 8, 1,encInfo->fptr_stego_image) != 1)
            {
                printf("Error in writing the data to stego image failed\n");
                return e_failure;
            }
        }
        return e_success;
}
//3. To Encode the secret file extn to stego image
Status encode_secret_file_extn(EncodeInfo *encInfo)
{
    const char *file_extn = encInfo->extn_secret_file;
    // loop runs till the strlen times
        for(int i = 0; i < strlen(file_extn); i++)
        {
            // Read 8 bytes from source image
                if(fread(encInfo->image_data, 1, 8,encInfo->fptr_src_image) != 8)
                {
                    printf("Error: Reading of data from source image file failed\n");
                    return e_failure;
                }

            //No failure in reading then
            // Encode one byte into LSB
                if(encode_byte_to_lsb(file_extn[i],encInfo->image_data)==e_failure)
                     return e_failure;

            //Write encoded data into stego image
                if(fwrite(encInfo->image_data, 1, 8,encInfo->fptr_stego_image) != 8)
                {
                    printf("Error in writing the data to stego image failed\n");
                    return e_failure;
                }
        }

    return e_success;
}
//4. To Encode the secret file size to stego image
Status encode_secret_file_size(long file_size,EncodeInfo *encInfo)
{
       char *ptr = (char*)&file_size;
    // loop runs till the size of int times
        for(int i = 0; i < sizeof(int); i++)
        {
            // Read 8 bytes from source image 
                if(fread(encInfo->image_data, 1, 8,encInfo->fptr_src_image) != 8)
                    return e_failure;

            // Encode one byte of secret file size lsb bit
                if(encode_byte_to_lsb(ptr[i],encInfo->image_data)==e_failure)
                    return e_failure;

            // Write encoded data into stego image 
                if(fwrite(encInfo->image_data, 1, 8,encInfo->fptr_stego_image) != 8)
                    return e_failure;
            
        }

    return e_success;
}
//3. To Encode the secret file data to stego image
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    // loop runs till the secret file times
        for(int i = 0; i < encInfo->size_secret_file; i++)
        {
            // Read 8 bytes from source image 
                if(fread(encInfo->image_data, 1, 8, encInfo->fptr_src_image) != 8)
                    return e_failure;

            // Read 1 byte from secret file 
                if(fread(&encInfo->secret_data, 1, 1,encInfo->fptr_secret) != 1)
                    return e_failure;

            // Encode secret data into image data lsb bit
                if(encode_byte_to_lsb(encInfo->secret_data[0],encInfo->image_data) == e_failure)
                    return e_failure;

            // Write encoded data into stego image 
                if(fwrite(encInfo->image_data, 1, 8,encInfo->fptr_stego_image) != 8)
                    return e_failure;
        }

    return e_success;
}
//3. To Encode the remaining image data to stego image
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    unsigned char ch;
    uint bytes_read;

    /* Read and write till EOF */
        while((bytes_read = fread(&ch, 1, 1, fptr_src)) > 0)
        {
            if(fwrite(&ch, 1, bytes_read, fptr_dest) != bytes_read)
            return e_failure;
        }
        return e_success;
}

