#include "ZipCartbridge.h"
#include <stdio.h>
//#include "raylib.h"
int main(int narg,char** sarg)
{

    //InitAudioDevice();
    InitWindow(800, 450, "Chargement image depuis ZIP");
    SetTargetFPS(60);


    //Sound s={0};

    if(true){
        struct zip_t* fzip = OpenZip("test.zip",'w');
//         ImageToZip("hermes-p.png",fzip);
//         TextToZip("test-miniz.cx",fzip);
 //       WaveToZip("pickupCoin.wav",fzip);
        CloseZip(fzip);
    }
    else
    {
        struct zip_t* fzip = OpenZip("test.egba",'r');
//         Image img = ImageFromZip(fzip,"hermes-p.png");
//         printf("\n IMAGE DATA : %d %d\n",img.width,img.height);
//
//         char* ltext = TextFromZip(fzip,"test-miniz.cx");
//         printf("\n TEXT DATA : %s\n",ltext);
//         MemFree(ltext);
        /*Wave w = WaveFromZip(fzip,"pickupCoin.wav");
        s = LoadSoundFromWave(w);
        UnloadWave(w);*/
        CloseZip(fzip);
    }
    //UnloadImage(img);
    while (!WindowShouldClose())
    {
        if(IsKeyDown(KEY_C)){}
            //PlaySound(s);
        BeginDrawing();
        ClearBackground(RED);

        EndDrawing();

    }


    //UnloadSound(s);
    //CloseAudioDevice();
    CloseWindow();
    return 0;
}
