#include "ZipCartbridge.h"
#include <stdlib.h>
#include "zip.h"

struct zip_t* OpenZip(const char* fzip, char mode)
{
    struct zip_t* pzip=NULL;
    if(mode=='w')
        pzip = zip_open(fzip, ZIP_DEFAULT_COMPRESSION_LEVEL, mode);
    else if(mode=='r')
        pzip = zip_open(fzip, 0, 'r');

    if(pzip==NULL)
        TraceLog(LOG_ERROR,"zip : can't open %s",fzip);
    return pzip;
}
void CloseZip(struct zip_t* fzip)
{
    if(fzip!=NULL)
        zip_close(fzip);
}

void TextToZip(const char* ftext, struct zip_t* fzip)
{
    const char* data = LoadFileText(ftext);
    if( fzip != NULL)
    {
        if(zip_entry_open(fzip, ftext)==0)
        {
            unsigned char* buf = (unsigned char*)data;
            zip_entry_write(fzip, buf,TextLength(data)*2);
            MemFree(buf);
        }
        zip_entry_close(fzip);
    }
}


// work great
void ImageToZip(const char* fimage,struct zip_t* fzip)
{
    Image img = LoadImage(fimage);
    if( fzip != NULL)
    {
        if(zip_entry_open(fzip, fimage)==0)
        {
            int size = 0;
            unsigned char* buf = ExportImageToMemory(img,".png",&size);
            zip_entry_write(fzip, buf,size);
            MemFree(buf);
        }
        zip_entry_close(fzip);

    }
    UnloadImage(img);
}


const char* WaveToString(Wave wave)
{
    const char* lstr = TextFormat("%u %u %u %u ",
    wave.channels,
    wave.frameCount,
    wave.sampleRate,
    wave.sampleSize
    );
    short* sdata = wave.data;
    char strdata[wave.frameCount*wave.channels];
//     for(unsigned int i=0;i<wave.frameCount*wave.channels;i++)
//     {
//         strdata[i] = (char)sdata[i];
//     }
    strdata[wave.frameCount*wave.channels] = '\0';
    return TextFormat("%s %s",lstr,strdata);
}
Wave StringToWave(const char* str)
{
    Wave wave = {0};
    char ldata[wave.frameCount*wave.channels];
    sscanf(str,"%u %u %u %u %s ",
    &wave.channels,
    &wave.frameCount,
    &wave.sampleRate,
    &wave.sampleSize,
    ldata);
    wave.data = (short *)RL_MALLOC(wave.frameCount*wave.channels*sizeof(short));
    wave.data = ldata;
    return wave;
}
void WaveToZip(const char* fwave, struct zip_t* fzip)
{
    Wave wave = LoadWave(fwave);
    /*const char* lstr = WaveToString(wave);
    puts(lstr);
    UnloadWave(wave);
    if( fzip != NULL)
    {
        if(zip_entry_open(fzip, fwave)==0)
        {
            zip_entry_write(fzip,lstr,TextLength(lstr)*sizeof(char));
        }
        zip_entry_close(fzip);
    }*/
}



Image ImageFromZip(struct zip_t* fzip,const char* fimage)
{
    Image limage = {0};
    if( fzip != NULL)
    {
        if(zip_entry_open(fzip, fimage)==0)
        {
            //void* buf = NULL;
            unsigned char *buf=0;
            size_t size = zip_entry_size(fzip);
            buf = calloc(sizeof(unsigned char), size);
            zip_entry_noallocread(fzip, (void *)buf, size);
            limage = LoadImageFromMemory(".png",(unsigned char*)buf,size);
            MemFree(buf);
        }
        zip_entry_close(fzip);
    }
    return limage;
}

char* TextFromZip(struct zip_t* fzip, const char* ftext)
{
    char* ltext;
    if( fzip != NULL)
    {
        if(zip_entry_open(fzip, ftext)==0)
        {
            //void* buf = NULL;
            unsigned char *buf=0;
            size_t size = zip_entry_size(fzip);
            buf = calloc(sizeof(unsigned char), size);
            zip_entry_noallocread(fzip, (void *)buf, size);
            ltext= calloc(sizeof(char), size);
            memcpy(ltext,buf,size);
            MemFree(buf);
        }
        zip_entry_close(fzip);
    }

    return ltext;
}

Wave WaveFromZip(struct zip_t* fzip, const char* fwave)
{
    Wave wave = {0};
    if(fzip != NULL)
    {
        if(zip_entry_open(fzip,fwave)==0)
        {
            char *buf=0;
            size_t size = zip_entry_size(fzip);
            buf = calloc(sizeof(char), size);
            zip_entry_noallocread(fzip, (void *)buf, size);
            wave = StringToWave(buf);
            MemFree(buf);
        }
        zip_entry_close(fzip);
    }
    return wave;
}
