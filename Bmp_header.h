#include<stdio.h>
#include<stdint.h>
#include<stdlib.h>
#pragma pack(push,1)
typedef struct 
{
    uint16_t bftype;   
    uint32_t bfsize;
    uint16_t bfreserved1;
    uint16_t bfreserved2;
    uint32_t bfoffbits;  //pixel data start offset
}Bmpheader;

typedef struct 
{
    uint32_t headsize;
    int32_t width;
    int32_t height;
    uint16_t biplanes;
    uint16_t bitcount;
    uint32_t bitcompression;
    uint32_t pixelsize;
    int32_t horizontal;
    int32_t vertical;
    uint32_t clrused;
    uint32_t biclrimp;
}BmpheaderInfo;

#pragma pack(pop)

typedef enum
{
    mode_grayscale=1,
    mode_BW,
    mode_enhanced,
}Conversion;

typedef enum
{
    success,
    error_invalid_args,
    error_file_open,
    error_invalid_bmp,
    error_memory,
    error_file_read,
}Error;

void gethelp(char *arg);
int validateBMP(Bmpheader *header,BmpheaderInfo *headerinfo);
void convertRowToGrayscale(uint8_t *row,int width);
uint8_t otsuthreshold(FILE *infile,BmpheaderInfo *headerinfo);
void convertRowToBW(uint8_t *row,int width,uint8_t threshold);
void convertRowToEnhanced(uint8_t *row,int width);
Error processBMP(FILE *infile,FILE *outfile,BmpheaderInfo *headerinfo,Conversion mode,uint8_t threshold);






