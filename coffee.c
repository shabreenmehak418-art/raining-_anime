#include "raylib.h"
#include <math.h>
#include <stdlib.h>

#define WIDTH 900
#define HEIGHT 600

#define RAIN_COUNT 180
#define DROPS 30


float time = 0;
float rainPower = 1;
bool lights = true;



typedef struct
{
    Vector2 pos;
    float speed;

} Rain;



typedef struct
{
    Vector2 pos;
    float speed;
    float size;

} GlassDrop;



Rain rain[RAIN_COUNT];
GlassDrop drops[DROPS];



void InitRain()
{
    for(int i=0;i<RAIN_COUNT;i++)
    {
        rain[i].pos.x = rand()%WIDTH;
        rain[i].pos.y = rand()%HEIGHT;

        rain[i].speed =
        250 + rand()%300;
    }


    for(int i=0;i<DROPS;i++)
    {
        drops[i].pos.x =
        100+rand()%700;

        drops[i].pos.y =
        rand()%400;

        drops[i].speed =
        20+rand()%50;

        drops[i].size =
        5+rand()%12;
    }
}



void DrawRain()
{

    for(int i=0;i<RAIN_COUNT;i++)
    {

        DrawLineEx(
            rain[i].pos,
            (Vector2){
                rain[i].pos.x-8,
                rain[i].pos.y+25
            },
            2,
            Fade(SKYBLUE,0.6)
        );


        rain[i].pos.y +=
        rain[i].speed *
        rainPower *
        GetFrameTime();


        rain[i].pos.x -=
        20 *
        GetFrameTime();



        if(rain[i].pos.y>HEIGHT)
        {
            rain[i].pos.y=-20;
            rain[i].pos.x=rand()%WIDTH;
        }

    }

}




void DrawCityLights()
{

    for(int i=0;i<15;i++)
    {

        int x =
        i*70+20;


        int h =
        80+rand()%100;


        DrawRectangle(
            x,
            400-h,
            50,
            h,
            DARKGRAY
        );


        for(int j=0;j<5;j++)
        {

            DrawRectangle(
                x+10,
                420-h+j*25,
                8,
                12,
                Fade(YELLOW,0.7)
            );

        }

    }

}




void DrawWindow()
{

    // glass

    DrawRectangle(
        60,
        50,
        780,
        400,
        Fade(BLUE,0.35)
    );


    // frame

    DrawRectangleLinesEx(
        (Rectangle){
            60,
            50,
            780,
            400
        },
        15,
        BROWN
    );


}




void DrawGlassDrops()
{

    for(int i=0;i<DROPS;i++)
    {

        DrawLineEx(
            drops[i].pos,
            (Vector2){
                drops[i].pos.x,
                drops[i].pos.y+
                drops[i].size
            },
            3,
            Fade(WHITE,0.5)
        );


        drops[i].pos.y +=
        drops[i].speed*
        GetFrameTime();


        if(drops[i].pos.y>450)
        {
            drops[i].pos.y=50;
        }

    }

}
void DrawSteam()
{

    for(int i=0;i<5;i++)
    {

        float x =
        430 + sin(time*2+i)*12;


        float y =
        380-i*25;


        DrawCircle(
            x,
            y,
            8,
            Fade(WHITE,0.35)
        );

    }

}



void DrawCoffee()
{

    // saucer

    DrawEllipse(
        430,
        470,
        70,
        15,
        LIGHTGRAY
    );


    // cup

    DrawRectangle(
        380,
        390,
        100,
        80,
        WHITE
    );


    DrawRectangle(
        390,
        400,
        80,
        50,
        BROWN
    );


    // handle

    DrawCircle(
        485,
        430,
        20,
        WHITE
    );


    DrawSteam();

}




void DrawBook()
{

    DrawRectangle(
        180,
        470,
        150,
        20,
        MAROON
    );


    DrawLine(
        255,
        470,
        255,
        490,
        BLACK
    );

}



void DrawPlant()
{

    // pot

    DrawRectangle(
        700,
        430,
        60,
        60,
        BROWN
    );


    DrawCircle(
        730,
        390,
        45,
        DARKGREEN
    );


    DrawCircle(
        690,
        410,
        35,
        GREEN
    );


    DrawCircle(
        770,
        410,
        35,
        GREEN
    );

}




void DrawPerson()
{

    DrawCircle(
        250,
        300,
        30,
        BLACK
    );


    DrawRectangle(
        220,
        330,
        60,
        130,
        BLACK
    );

}




int main()
{

    InitWindow(
        WIDTH,
        HEIGHT,
        "Midnight Cafe Window"
    );


    SetTargetFPS(60);


    InitRain();



    while(!WindowShouldClose())
    {


        time += GetFrameTime();



        if(IsKeyDown(KEY_SPACE))
            rainPower=2.5f;
        else
            rainPower=1;



        if(IsKeyPressed(KEY_L))
            lights=!lights;



        BeginDrawing();



        // night background

        ClearBackground(
            (Color){10,15,45,255}
        );



        DrawCityLights();



        DrawWindow();



        DrawRain();



        DrawGlassDrops();



        // table

        DrawRectangle(
            80,
            500,
            760,
            100,
            BROWN
        );



        DrawBook();



        DrawCoffee();



        DrawPlant();



        DrawPerson();



        // warm light

        if(lights)
        {

            DrawCircle(
                450,
                350,
                250,
                Fade(ORANGE,0.15)
            );

        }



        DrawText(
            "SPACE = Heavy Rain   L = Lights",
            20,
            20,
            20,
            WHITE
        );



        EndDrawing();

    }



    CloseWindow();


    return 0;
}
