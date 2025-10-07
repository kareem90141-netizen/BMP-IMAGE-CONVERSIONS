
#include<Bmp_header.h>

void gethelp(char *arg)
{
    printf("\n===========BMP IMAGE PROCESSOR============\n");
    printf("USAGE\n");
    printf("  Grayscale:        %s <input.bmp> <output.bmp> 1\n",arg);
    printf("  B&W:              %s <input.bmp> <output.bmp> 2\n",arg);
    printf("  Enhanced Gradient:%s <input.bmp> <output.bmp> 3\n",arg);

    printf("=====MODES======\n");
    printf(" 1.Convert to grayscale image\n");
    printf(" 2.Convert to Black & White using Otsu threshold\n");
    printf(" 3.Convert to Enhanced gradient effect\n");
    printf("==============================================================\n");
    return;
}

int validateBMP(Bmpheader *header,BmpheaderInfo *headerinfo)
{
    if(header->bftype != 0x4D42 || headerinfo->bitcount != 24 || headerinfo->bitcompression != 0)
        return 0;
    return 1;
     
}

void convertRowToGrayscale(uint8_t *row,int width)
{
    for(int i=0;i<width*3;i+=3)
    {
        uint8_t b = row[i];
        uint8_t g=row[i+1];
        uint8_t r=row[i+2];
        uint8_t gray = (uint8_t)(0.299*r + 0.587*g + 0.114*b);
        row[i] = row[i+1] = row[i+2] = gray;
        /*uint8_t gray = (row[i]+row[i+1]+row[i+2])/3;
        row[i]=row[i+1]=row[i+2]=gray;*/
    }
}

uint8_t otsuthreshold(FILE *infile,BmpheaderInfo *headerinfo)
{
    int width=headerinfo->width;
    int height=headerinfo->height;
    int padding=(4-(width*3)%4)%4;

    unsigned long histogram[256]={0};
    uint8_t *row=(uint8_t*)malloc(width*3);
    if(!row)
    {
        printf("Memory allocation failed for Otsu calculation,using a default threshold\n");
        return 128;
    }

    //build histogram
    fseek(infile,sizeof(Bmpheader)+sizeof(BmpheaderInfo),SEEK_SET);
    for(int i=0;i<height;i++)
    {
        fread(row,1,width*3,infile);
        fseek(infile,padding,SEEK_CUR);
        for(int j=0;j<width*3;j+=3)
        {
            uint8_t b = row[j];
            uint8_t g = row[j+1];
            uint8_t r = row[j+2];

            uint8_t gray = (uint8_t)(0.299*r + 0.587*g + 0.114*b);
            //uint8_t gray=(row[j]+row[j+1]+row[j+2])/3;
            histogram[gray]++;
        }
    }
    free(row);

    //apply otsu method
    unsigned long total=width*height;  //number of pixels
    double sum=0;
    for(int t=0;t<256;t++)
       sum+=t*histogram[t];

    double sumB=0;  //cummulative sum of intensities
    uint32_t wB=0,wF=0;
    double maxVar=0.0;
    uint8_t threshold=0;

    for(int t=0;t<256;t++)
    {
        wB+=histogram[t];
        if(wB==0)
           continue;
        wF=total-wB;
        if(wF==0)
           break;
        
        sumB += (double)t*histogram[t];

           double mB=sumB/wB;   //background mean intensity
           double mF=(sum-sumB)/wF;  //foreground mean intensity

           double varbetween = (double)wB*(double)wF*(mB-mF)*(mB-mF);
           if(varbetween>maxVar)
           {
              maxVar=varbetween;
              threshold=t;
           }
    }
    printf("Otsu threshold: %d\n",threshold);
    return threshold;

}
void convertRowToBW(uint8_t *row,int width,uint8_t threshold)
{
    for(int i=0;i<width*3;i+=3)
    {
        int b=row[i];
        int g=row[i+1];
        int r=row[i+2];
        uint8_t gray = (uint8_t)(0.299*r + 0.587*g+0.114*b);
        gray=(gray>threshold)?255:0;
        row[i]=row[i+1]=row[i+2]=gray;

    }
}

void convertRowToEnhanced(uint8_t *row,int width)
{
    for(int i=0;i<width*3;i+=3)
    {
        uint8_t b= row[i];
        uint8_t g = row[i+1];
        uint8_t r = row[i+2];

        uint16_t sum = r+g+b;
        uint8_t enhanced = (sum>255) ? 255:sum;

        row[i] = (b*2 + enhanced)/3;
        row[i+1] = (g + enhanced)/3;
        row[i+2] = (r*2 + enhanced)/3;
    }
}
Error processBMP(FILE *infile,FILE *outfile,BmpheaderInfo *headerinfo,Conversion mode,uint8_t threshold)
{
    int width = headerinfo->width;
    int height = headerinfo->height;
    int padding = (4-(width*3)%4)%4;

    uint8_t *row = (uint8_t*)malloc(width*3);
    if(!row)
    {
        printf("Memory Allocation failed\n");
        return error_memory;
    }
    for(int i=0;i<height;i++)
    {
        fread(row,1,width*3,infile);
        fseek(infile,padding,SEEK_CUR);

        switch(mode)
        {
            case mode_grayscale :
                  convertRowToGrayscale(row,width);
                  break;
            case mode_BW :
                  convertRowToBW(row,width,threshold);
                  break;
            case mode_enhanced :
                  convertRowToEnhanced(row,width);
                  break;     
        }

        //write processed row
        fwrite(row,1,width*3,outfile);
        for(int p=0;p<padding;p++)
        {
            fputc(0,outfile);
        }
    }
    free(row);
    return success;
}

