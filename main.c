#include<stdio.h>
#include "Bmp_header.h"

int main(int argc,char *argv[])
{
    if(argc<4)
    {
        printf("ONCE GO THROUGH THE ARGUEMENT USAGE AND TYPE AGAIN\n");
        gethelp(argv[0]);
        return error_invalid_args;
    }
    char *inputfile = argv[1];
    char *outputfile = argv[2];
    int mode = atoi(argv[3]);
    uint8_t threshold = 128;
    if(mode<1 || mode>3)
    {
        printf("Invalid mode.Must be 1 or 2 or 3\n");
        return error_invalid_args;
    }

    FILE *infile = fopen(inputfile,"rb");
    FILE *outfile = fopen(outputfile,"wb");


    if(!infile || !outfile)
    {
        printf("File open error\n");
        return 1;
    }

    //Reading headers
    Bmpheader header;
    BmpheaderInfo headerinfo;


    fread(&header,sizeof(Bmpheader),1,infile);
    fread(&headerinfo,sizeof(BmpheaderInfo),1,infile);
    if(mode==2)
    {
        if(argc==5)
        {
            int temp=atoi(argv[4]);
            if(temp<0 || temp>255)
            {
                printf("Invalid thereshold\n");
                return 1;
            }
            threshold = temp;
        }
        else
        {
            threshold = otsuthreshold(infile,&headerinfo);
        }

    }
    //uint8_t threshold = otsuthreshold(infile,&headerinfo);
    fseek(infile,header.bfoffbits,SEEK_SET);


    if(!validateBMP(&header,&headerinfo))
    {
        printf("INVALID BMP\n");
        fclose(infile);
        fclose(outfile);
        return error_invalid_bmp;
    }
    fwrite(&header,sizeof(Bmpheader),1,outfile);
    fwrite(&headerinfo,sizeof(BmpheaderInfo),1,outfile);
    Error result = processBMP(infile,outfile,&headerinfo,mode,threshold);
    fclose(infile);
    fclose(outfile);

    if(result==success)
    {
        printf("Conversion Completed\n");
        printf("%s\n",outputfile);
    }
    else
    {
        printf("Conversion failed %d\n",result);
    }
    return result;
}




