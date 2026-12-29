/*
Adhish E
26022d_128
Developed an image steganography project using C to hide secret files inside BMP images without changing their appearance.
 Implemented encoding and decoding to store and retrieve files using the LSB technique and magic string verification.
*/
#include <stdio.h>
#include "encode.h"
#include "types.h"
#include "decode.h"

int main(int argc, char *argv[])
{
    OperationType ret = check_operation_type(argv);
    EncodeInfo encInfo;
    if (ret == e_encode)
    {
        Status result = read_and_validate_encode_args(argv, &encInfo);
        if (result == e_failure)
        {
            printf("error\n");
            return 0;
        }
        else
        {

            open_files(&encInfo);
            Status cap = check_capacity(&encInfo);
            // printf("%d\n",cap);
            if (cap == e_success)
            {
                if (do_encoding(&encInfo) == e_success)
                {
                    fclose(encInfo.fptr_src_image);
                    fclose(encInfo.fptr_stego_image);
                    fclose(encInfo.fptr_secret);

                    printf("encoding success\n");
                }
                else
                    printf("encoding failure\n");
            }
            else
            {
                printf("insufficient size");
                return 0;
            }
        }
    }
    else if (ret == e_decode)
    {
        DecodeInfo decInfo;

        if (argc != 3 && argc != 4)
        {
            printf("Invalid arguments\n");
            return 1;
        }

        if (read_and_validate_decode_args(argv, argc, &decInfo) == e_success)
        {
            if (open_decode_files(&decInfo) == e_success)
            {
                if (do_decoding(&decInfo) == e_success)
                {
                    printf("Decoding successful\n");
                }
                else
                {
                    printf("Decoding failed\n");
                }

                fclose(decInfo.fptr_stego_image);

                if (decInfo.fptr_output != NULL)
                    fclose(decInfo.fptr_output);
            }
            else
            {
                printf("Unable to open stego image\n");
            }
        }
        else
        {
            printf("Invalid arguments\n");
        }
    }
}
