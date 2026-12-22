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
    InitSnake(&Jsnake, &gamefield, (coordinates_t) { 0, 0 }, controlColor, 3);
    InitFood(&apple);
    LoadHighscore();
    srand(time(NULL));
    if (!GenFood(&apple, &gamefield))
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
    f->pos.x = 0;
    f->pos.y = 0;
    f->value = 1;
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

    if (snake == NULL || field == NULL || field->tiles == NULL ||
        length < 1 || length > MAX_SEG)
        return;

    for (i = 0; i < snake->length; i++)
    {
        field_segment_t* old_tile = Field_GetTile(field, snake->seg[i].pos.x, snake->seg[i].pos.y);
        if (old_tile != NULL && old_tile->type == TILE_SNAKE)
        {
            old_tile->type = TILE_EMPTY;
            old_tile->rast.color = COLOR_WHITE;
            old_tile->rast.size = RASTSIZE;
            old_tile->rast.offset = JCOORD(0, 0);
            old_tile->rast.draw = 1;
        }
    }

    snake->length = length;
    snake->dir = dir;

    for (i = 0; i < length; i++)
    {
        field_segment_t* tile;

        snake->seg[i].pos.x = (field->size.x / 2) - dir.x * i;
        snake->seg[i].pos.y = (field->size.y / 2) - dir.y * i;

        tile = Field_GetTile(field, snake->seg[i].pos.x, snake->seg[i].pos.y);
        if (tile != NULL)
        {
            tile->type = TILE_SNAKE;
            tile->rast.color = farbe;
            tile->rast.size = RASTSIZE;
            tile->rast.offset = JCOORD(0, 0);
            tile->rast.draw = 1;
        }

        snake->seg[i].dir = snake->dir;
    }

    snake->progress = 0;
    snake->target.x = snake->seg[0].pos.x + snake->dir.x;
    snake->target.y = snake->seg[0].pos.y + snake->dir.y;


    return;
}
