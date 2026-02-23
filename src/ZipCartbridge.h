#pragma once
#include "raylib.h"
#include "zip.h"

/** @param fzip path zip
 * @param mode 'w' 'r'
 * @return struct zip_t*
 */
struct zip_t* OpenZip(const char* fzip,char mode);
void CloseZip(struct zip_t*);

void TextToZip(const char* ftext,struct zip_t* fzip);
void ImageToZip(const char* fimage,struct zip_t* fzip);
void WaveToZip(const char* fwave,struct zip_t* fzip);//don't work


Image ImageFromZip(struct zip_t* fzip,const char* fimage);
char* TextFromZip(struct zip_t* fzip,const char* ftext);
Wave WaveFromZip(struct zip_t* fzip,const char* fwave);//don't work
