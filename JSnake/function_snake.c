/*
  Projektname:                 JSnake
  externe Schnittstelle:       Grafikausgabe mit Hilfe von "Simple Draw"
  Simple Draw:                 erstellt von Prof. Dr. Martin Gräfe
  Datei:                       function_snake.c
  Autor:                       Joel Wölfel
*/

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "init_sgame.h"
#include "function_snake.h"
#include "simple_draw.h"
#include "field.h"



/******************************************************
  Animationsupadate, Berechnung offset

*******************************************************/
void UpdateAnimation(snake_t *snake, field_t *field)
{
    field_segment_t* head_tile;
    field_segment_t* tail_tile;

    if (snake == NULL || field == NULL || field->tiles == NULL || snake->length < 1)
        return;

    snake->progress += SPEED;

    head_tile = Field_GetTile(field, snake->seg[0].pos.x, snake->seg[0].pos.y);
    if (head_tile != NULL && head_tile->type == TILE_SNAKE)
    {
        head_tile->rast.size = RASTSIZE;
        head_tile->rast.color = controlColor;
        head_tile->rast.offset.x = snake->seg[0].dir.x * snake->progress;
        head_tile->rast.offset.y = snake->seg[0].dir.y * snake->progress;
        head_tile->rast.draw = 1;
    }

    tail_tile = Field_GetTile(field, snake->seg[snake->length - 1].pos.x, snake->seg[snake->length - 1].pos.y);
    if (tail_tile != NULL && tail_tile->type == TILE_SNAKE)
    {
        tail_tile->rast.size.x = RAST - abs(snake->seg[snake->length - 1].dir.x) * (RAST - snake->progress);
        tail_tile->rast.size.y = RAST - abs(snake->seg[snake->length - 1].dir.y) * (RAST - snake->progress);

        tail_tile->rast.offset.x = (snake->seg[snake->length - 1].dir.x < 0) * (RAST - snake->progress);
        tail_tile->rast.offset.y = (snake->seg[snake->length - 1].dir.y < 0) * (RAST - snake->progress);
        tail_tile->rast.color = COLOR_WHITE;
        tail_tile->rast.draw = 1;
    }

    return;
  }



/******************************************************
    Funktion update Rasterlogik und steuerung.
    Kollisionsprüfung und wachstumsprüfung
*******************************************************/
void UpdateLogic(snake_t* snake, field_t* field, food_t* food)
{
    int i;
    field_segment_t* tile;

    if (snake->progress >= RAST)
    {
        if ((tile = Field_GetTile(field, snake->seg[snake->length - 1].pos.x, snake->seg[snake->length - 1].pos.y)) != NULL && tile->type == TILE_SNAKE)
        {
            tile->type = TILE_EMPTY;
        }

        for (i = snake->length - 1; i > 0; i--)
        {
            snake->seg[i] = snake->seg[i - 1];
        }
        
        snake->seg[0].pos = snake->target;
        snake->progress = 0;

        if((tile = Field_GetTile(field, snake->seg[0].pos.x, snake->seg[0].pos.y)) != NULL && tile->type == TILE_EMPTY)
        {
            tile->type = TILE_SNAKE;
        }
    }

    SetTurn(snake, InputControl());

    if (snake->seg[0].pos.x == snake->target.x && snake->seg[0].pos.y == snake->target.y)
    {
        snake->seg[0].dir = snake->dir;

        snake->target.x = snake->seg[0].pos.x + snake->dir.x;
        snake->target.y = snake->seg[0].pos.y + snake->dir.y;

        if ((tile = Field_GetTile(field, snake->target.x, snake->target.y))==NULL)
        {
            fprintf(stderr, "Fehler: Ungültige Tile-Indizes (%d, %d)\n", snake->target.x, snake->target.y);
            return;
        }

        switch (tile->type)
        {
        case TILE_EMPTY:
            break;
        case TILE_WALL:
            gamestate = gameover;
            break;
        case TILE_BLOCK:
            gamestate = gameover;
            break;
        case TILE_SNAKE:
            gamestate = gameover;
            break;
        case TILE_FOOD:
            EeatFood(snake, food, field);
            tile->type = TILE_SNAKE;
            break;
        default:
            break;
        }
    }
    return;
}


/******************************************************
    Steuerung mit "W,A,S,D" Tasten. Gibt 0 zurück, wenn 
    keine Taste gedrückt oder die gegenteilige gedrückt wurde
*******************************************************/
coordinates_t InputControl()
{
    coordinates_t current = {0, 0};
    int taste;

    // Steuerung mit "W,S,A,D" Tasten 
    taste = GetKey();

    switch (taste)
    {
    case 87: //W
        current.x = 0;
        current.y = -1;
        break;
    case 83://S
        current.x = 0;
        current.y = 1;
        break;
    case 65: //A
        current.x = -1;
        current.y = 0;
        break;
    case 68: //D
        current.x = 1;
        current.y = 0;
        break;
    }

    return current;
}

void EeatFood(snake_t* snake, food_t* food, field_t* field)
{
    snake->length += food->value;
    
    for (int i = 1; i <= food->value; i++)
    {
        snake->seg[snake->length - i] = snake->seg[snake->length - food->value - 1];
    }
    
    if (!GenFood(food, field))
        gamestate = gameover;

    score += food->value;

    if (score > highscore)
    {
        highscore = score;
    }
}

void SetTurn(snake_t* snake, coordinates_t requestedDirection)
{
    if (requestedDirection.x == 0 && requestedDirection.y == 0)
    {
        return;
    }

    if (requestedDirection.x != -snake->seg[0].dir.x || requestedDirection.y != -snake->seg[0].dir.y)
    {
        snake->dir = requestedDirection;
    }
    return;
}


/******************************************************
    Funktion Food für Schlange generieren
    zufallszahl im feld und nicht auf der Schlange
*******************************************************/
int GenFood(food_t* food, field_t* field)
{
    int free_tiles = 0;
    int selected_tile;

    if (food == NULL || field == NULL || field->tiles == NULL)
        return 0;

    for (int y = 0; y < field->size.y; y++)
    {
        for (int x = 0; x < field->size.x; x++)
        {
            field_segment_t* tile = Field_GetTile(field, x, y);

            if (tile != NULL && tile->type == TILE_EMPTY)
                free_tiles++;
        }
    }

    if (free_tiles == 0)
        return 0;

    selected_tile = rand() % free_tiles;

    for (int y = 0; y < field->size.y; y++)
    {
        for (int x = 0; x < field->size.x; x++)
        {
            field_segment_t* tile = Field_GetTile(field, x, y);

            if (tile != NULL && tile->type == TILE_EMPTY)
            {
                if (selected_tile == 0)
                {
                    food->pos.x = x;
                    food->pos.y = y;
                    tile->type = TILE_FOOD;
                    tile->rast.size = food->rast.size;
                    tile->rast.offset = food->rast.offset;
                    tile->rast.color = food->rast.color;
                    tile->rast.draw = 1;
                    return 1;
                }

                selected_tile--;
            }
        }
    }

    return 0;
}