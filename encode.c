#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "common.h"
uint extn=0;
uint file=0;
char *ptr1=NULL;


/* Read and validate encode arguments */
Status read_and_validate_encode_args(char *argv[], EncodeInfo* encInfo)
{
    char*ptr=strrchr(argv[2],'.');
    if(ptr!=NULL)
    {
        if(strcmp(ptr,".bmp")==0)
        {
            encInfo->src_image_fname = argv[2];
        }
        else
        {
            return e_failure;
        }
    }
    else
    {
        return e_failure;
    }

    char *ptr1=strrchr(argv[3],'.');
    if(ptr1!=NULL)
    {
        if(ptr1[1]!='\0')
        {
            encInfo->secret_fname  = argv[3];
        }
        else
        {
            return e_failure;
        }
    }
    else
    {
        return e_failure;
    }

    if(argv[4]!=NULL)
    {
        char*ptr2=strrchr(argv[4],'.');
        if(ptr2!=NULL)
        {
            if(strcmp(ptr2,".bmp")==0)
            {
               encInfo->stego_image_fname= argv[4];
            }
            else
            {
                return e_failure;
            }
        }
        else
        {
            return e_failure;
        }
    }
    else
    {
        encInfo->stego_image_fname = "stego.bmp";
    }
    return e_success;
    /*if argv[2] is having .bmp
         yes ==> store it in the structure --> encInfo->src_image_fname = argv[3];
         NO ==> return e_failure;

    if argv[3] is having a extn 
         Yes ==> store it in the structure --> encInfo->secret_fname = argv[4];
            ==>  store the extn in the structure 
        No ==> return e_failure;

    if argv[4] is passed
         Yes ==> if argv[4] is having .bmp
                    yes ==> store it in the structure 
                    NO ==> return e_failure;
        No ==> store the default file name in the structure*/

    
}
/*
 * Check whether the image has enough capacity
 * to store the secret data.
 */
/*
 * Check whether the image has enough capacity
 * to store the secret data.
 */

/*
 * Get image size
 * Input  : Source image file pointer
 * Output : Width × Height × 3
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;

    /* Move file pointer to width location */
    fseek(fptr_image, 18, SEEK_SET);

    /* Read image width */
    fread(&width, sizeof(int), 1, fptr_image);

    /* Read image height */
    fread(&height, sizeof(int), 1, fptr_image);

    /* Move pointer back to beginning of file */
    rewind(fptr_image);

    /* Return total image capacity */
    return (width * height * 3);
}
/*
 * Find the size of the secret file.
 */
/*
 * Get size of secret file
 */
uint get_file_size(FILE *fptr)
{
    uint size;

    /* Move to end of file */
    fseek(fptr, 0, SEEK_END);

    /* Get current position */
    size = ftell(fptr);

    /* Move back to beginning */
    rewind(fptr);

    return size;
}
/*
 * Copy first 54 bytes (BMP header)
 * from source image to destination image.
 */
Status copy_bmp_header(FILE *fptr_src_image,
                       FILE *fptr_dest_image)
{
    char ptr[54];
    if(fread(ptr,54,1,fptr_src_image)!=1)
    {
        return e_failure;
    }
    if(fwrite(ptr,54,1,fptr_dest_image)!=1)
    {
        return e_failure;
    }
    return e_success;
    /*copy header bmp header into src file */
}
/*
 * Copy all remaining image bytes
 * after encoding is completed.
 */
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;

    while (fread(&ch, 1, 1, fptr_src) == 1)
    {
        if (fwrite(&ch, 1, 1, fptr_dest) != 1)
        {
            return e_failure;
        }
    }

    return e_success;
}











Status encode_int_tolsb(int data, char *image_buffer)
{
   /* loop 32 __TIME
        image_buffer[i] = image_buffer[i] & ~1;
        get = data & 1<<i;
        image_buffer[i] = image_buffer[i] | get>>i;

    e_success;*/
}
/*
 * Function : do_encoding
 * Description : Controls the complete encoding process.
 */
Status do_encoding(EncodeInfo *encInfo)
{
    /* Open all required files */

    /* Check image capacity */
    Status head =copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image);
    //printf("%u\n",head);
    /* Copy BMP header */
    if(head==e_failure)
    {
        printf("error\n");
        return 0;
    }
    else
    {
        //printf("bh\nb");
        Status ret=encode_magic_string(MAGIC_STRING, encInfo);
        if(ret==e_success)
        {
            if(encode_extension_size(encInfo)==e_success)
            {
                if(encode_extension(encInfo)==e_success)
                {
                    if(encode_secret_file_size(file, encInfo)==e_success)
                    {
                        if(encode_secret_file_data(encInfo)==e_success)
                        {
                            if(copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_success)
                            {
                                return e_success;
                            }
                        }
                    }
                }
            }
        }
    }
    /* Encode magic string */

    /*Encode extension size*/

    /*Encode extension*/

    /*Encode file size*/

    /*Encode data*/

    /* Copy remaining image bytes */

    /* Close all opened files */
    

    return e_success;
}

OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1],"-e")==0)
    {
        printf("encoding\n");
        return e_encode;
    }
    else if(strcmp(argv[1],"-d")==0)
    {
        printf("decoding\n");
        return e_decode;
    }
    else
    {
        printf("invalid input\n");
        return e_unsupported;
    }
}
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
Status check_capacity(EncodeInfo *encInfo)
{
    /* Get total image capacity */
    encInfo->image_capacity =
        get_image_size_for_bmp(encInfo->fptr_src_image);

       // ==> print the file size;
    file=get_file_size(encInfo->fptr_secret);
    uint magic=strlen(MAGIC_STRING);
    int ex=4;
    int f=4;
    ptr1=strrchr(encInfo->secret_fname,'.');
    extn=strlen(ptr1);
    uint sum=(extn+ex+f+file+magic)*8;
    if(sum>encInfo->image_capacity)
    {
        return e_failure;
    }
    else
    {
        return e_success;
    }

   /*get size of all encoded data*/
   // magic string
   //size of extn (integer)
   //extn 
   //size of file
   // data
 // sumofall * 8 < image_capacitye

   //return e_success


    
}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    Status ret= encode_data_to_image(magic_string,strlen(magic_string),encInfo->fptr_src_image,encInfo->fptr_stego_image);
    if(ret==e_success)
    return e_success;
    return e_failure;
    //encode_data_to_image(char *magic_string, int strlen(magic_string), encInfo->fptr_src_image, encInfo->fptr_stego_image);
   //call encode_data_to_image()  -> common string encoding function
}
Status encode_extension_size(EncodeInfo *encInfo)
{
    //printf("%u\n",extn);
    int size=4;
    Status ret =encode_data_to_image((char*)&extn,size, encInfo->fptr_src_image,encInfo->fptr_stego_image);
    if(ret==e_success)
    {
        return e_success;
    }
    return e_failure;
}
Status encode_extension(EncodeInfo *encInfo)
{
    int size=strlen(ptr1);
    if(encode_data_to_image(ptr1,size, encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_success)
    return e_success;
    return e_failure;
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    int size=sizeof(file_size);
    if(encode_data_to_image((char*)&file_size,size, encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_success)
    return e_success;
    return e_failure;

}
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char ch;

    while (fread(&ch, 1, 1, encInfo->fptr_secret) == 1)
    {
        Status ret = encode_data_to_image(&ch,1,encInfo->fptr_src_image,encInfo->fptr_stego_image);

        if (ret == e_failure)
        {
            return e_failure;
        }
    }

    return e_success;
}


Status encode_data_to_image(const char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char arr[8];
    for(int i=0;i<size;i++)
    {
        fread(arr,1,8,fptr_src_image);
        Status ret =encode_byte_to_lsb(data[i],arr);
        if(ret==e_success)
        fwrite(arr,1,8,fptr_stego_image);
        else
        printf("failure\n");
    }

    //printf("hello");
    //arr[8]; // store 8 bytes
    //loop till size or till "/0"  
        //read 8 byte from src file
        //encode_byte_tolsb(data[i], arr); // to encode 1 byte at a time
        //write the arr to the dest file

    return e_success;


}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for(int i=8;i>0;i--)
    {
        int get=(data>>(i-1)&1);
        image_buffer[8-i]=(image_buffer[8-i]&~1)|get;
    }
    return e_success;
}