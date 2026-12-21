/*
  Projektname:                 JSnake
  externe Schnittstelle:       Grafikausgabe mit Hilfe von "Simple Draw"
  Simple Draw:                 erstellt von Prof. Dr. Martin Gr�fe
  Datei:                       init_sgame.c
  Autor:                       Joel W�lfel
*/

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <time.h>
#include "init_sgame.h"
#include "jbutton.h"
#include "function_snake.h"
#include "jfile.h"
#include "draw_jprogramm.h"
#include "field.h"



/******************************************************
   Spiel Initialisierung

*******************************************************/
void InitGame()
{
    score = 0;

    if (!Field_Create(&gamefield, (coordinates_t) { FIELD_WIDTH, FIELD_HEIGHT }))
    {
        fprintf(stderr, "\nSpielfeld konnte nicht angelegt werden.\n");
        gamestate = exitgame;
        return;
    }
    InitGameButtons();
    InitSnake(&Jsnake, &gamefield, (coordinates_t) { 0, 0 }, controlColor, 2);
    InitFood(&apple);
    LoadHighscore();
    srand(time(NULL));
    if (!GenFood(&apple, &Jsnake, &gamefield))
        gamestate = gameover;
    DrawStaticGame();
    DrawGame();

    return;
}



/*******************************************************
  Essen Initialisierung

*******************************************************/
void InitFood(food_t* f)
{
    f->value = 1;
    f->rast.draw = 0;
    f->rast.size.x = RAST - 8;
    f->rast.size.y = RAST - 8;
    f->rast.offset.x = 4;
    f->rast.offset.y = 8;
    f->rast.color = COLOR_APPLERED;

    return;
}



/******************************************************
   Schlange initialisieren �bergabe als Pointer
   Funktion soll sp�ter mehrere Objekte initialisieren
*******************************************************/
void InitSnake(snake_t* snake, field_t* field, coordinates_t dir, color_t farbe, int length)
{
    int i;

    if (length < 1)
        return;

    snake->length = length;
    snake->dir = dir;

    for (i = 0; i < length; i++)
    {
        field_segment_t* tile;

        snake->seg[i].rast.size = RASTSIZE;
        snake->seg[i].rast.pos.x = field->drawOrigin.x + (field->size.x / 2) - dir.x * i;
        snake->seg[i].rast.pos.y = field->drawOrigin.y + (field->size.y / 2) - dir.y * i;

        tile = Field_GetTile(field, snake->seg[i].rast.pos.x, snake->seg[i].rast.pos.y);
        if (tile != NULL)
            tile->type = TILE_SNAKE;

        snake->seg[i].rast.offset.x = 0;
        snake->seg[i].rast.offset.y = 0;
        snake->seg[i].dir = snake->dir;
        snake->seg[i].rast.color = farbe;
        snake->seg[i].rast.draw = 1;
    }

    snake->seg[length - 1].rast.color = COLOR_WHITE;
    snake->progress = 0;
    snake->target.pos.x = snake->seg[0].rast.pos.x + snake->dir.x;
    snake->target.pos.y = snake->seg[0].rast.pos.y + snake->dir.y;

    return;
}
