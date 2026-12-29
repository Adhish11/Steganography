#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "decode.h"
#include "common.h"

Status read_and_validate_decode_args(char *argv[], int argc, DecodeInfo *decInfo)
{
    decInfo->stego_image_fname = argv[2];

    if(argc == 4)
    {
        if(strlen(argv[3]) >= MAX_OUTPUT_NAME)
            return e_failure;

        strcpy(decInfo->output_fname, argv[3]);
    }
    else
    {
        strcpy(decInfo->output_fname, "decoded");
    }

    decInfo->fptr_stego_image = NULL;
    decInfo->fptr_output = NULL;

    return e_success;
}

Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");

    if(decInfo->fptr_stego_image == NULL)
        return e_failure;

    return e_success;
}

Status decode_byte_from_lsb(char *image_buffer, char *data)
{
    unsigned char value = 0;

    for(int i = 0; i < 8; i++)
    {
        value = (value << 1) | ((unsigned char)image_buffer[i] & 1);
    }

    *data = (char)value;

    return e_success;
}

Status decode_data_from_image(char *data, int size, FILE *fptr_stego_image)
{
    unsigned char image_buffer[8];

    for(int i = 0; i < size; i++)
    {
        if(fread(image_buffer, 1, 8, fptr_stego_image) != 8)
            return e_failure;

        if(decode_byte_from_lsb((char *)image_buffer, &data[i]) == e_failure)
            return e_failure;
    }

    return e_success;
}

Status decode_magic_string(DecodeInfo *decInfo)
{
    char magic[strlen(MAGIC_STRING) + 1];

    if(decode_data_from_image(magic, strlen(MAGIC_STRING),decInfo->fptr_stego_image) == e_failure)
        return e_failure;

    magic[strlen(MAGIC_STRING)] = '\0';

    if(strcmp(magic, MAGIC_STRING) == 0)
        return e_success;

    return e_failure;
}

Status decode_extension_size(DecodeInfo *decInfo)
{
    if(decode_data_from_image((char *)&decInfo->extension_size,sizeof(decInfo->extension_size),decInfo->fptr_stego_image) == e_failure)
        return e_failure;

    if(decInfo->extension_size == 0 ||decInfo->extension_size >= MAX_EXTENSION_SIZE)
        return e_failure;

    return e_success;
}

Status decode_extension(DecodeInfo *decInfo)
{
    if(decode_data_from_image(decInfo->extn_secret_file,decInfo->extension_size,decInfo->fptr_stego_image) == e_failure)
        return e_failure;

    decInfo->extn_secret_file[decInfo->extension_size] = '\0';

    if(strlen(decInfo->output_fname) + strlen(decInfo->extn_secret_file)
       >= MAX_OUTPUT_NAME)
        return e_failure;

    strcat(decInfo->output_fname, decInfo->extn_secret_file);

    decInfo->fptr_output = fopen(decInfo->output_fname, "wb");

    if(decInfo->fptr_output == NULL)
        return e_failure;

    return e_success;
}

Status decode_secret_file_size(DecodeInfo *decInfo)
{
    if(decode_data_from_image((char *)&decInfo->secret_file_size,sizeof(decInfo->secret_file_size),decInfo->fptr_stego_image) == e_failure)
        return e_failure;

    if(decInfo->secret_file_size < 0)
        return e_failure;

    return e_success;
}

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char buffer[1024];

    long remaining = decInfo->secret_file_size;

    while(remaining > 0)
    {
        int count = remaining > sizeof(buffer) ?sizeof(buffer) : (int)remaining;

        if(decode_data_from_image(buffer, count,decInfo->fptr_stego_image) == e_failure)
            return e_failure;

        if(fwrite(buffer, 1, count, decInfo->fptr_output) != (size_t)count)
            return e_failure;

        remaining -= count;
    }

    return e_success;
}

Status do_decoding(DecodeInfo *decInfo)
{
    // Skip BMP header
    if(fseek(decInfo->fptr_stego_image, 54, SEEK_SET) != 0)
        return e_failure;

    if(decode_magic_string(decInfo) == e_failure)
        return e_failure;

    if(decode_extension_size(decInfo) == e_failure)
        return e_failure;

    if(decode_extension(decInfo) == e_failure)
        return e_failure;

    if(decode_secret_file_size(decInfo) == e_failure)
        return e_failure;

    if(decode_secret_file_data(decInfo) == e_failure)
        return e_failure;

    return e_success;
}