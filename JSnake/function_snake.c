/*
  Projektname:                 JSnake
  externe Schnittstelle:       Grafikausgabe mit Hilfe von "Simple Draw"
  Simple Draw:                 erstellt von Prof. Dr. Martin Gräfe
  Datei:                       function_snake.c
  Autor:                       Joel Wölfel
*/

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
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
    field_segment_t* tile;

    snake->progress += SPEED;

    snake->seg[0].rast.offset.x = (snake->seg[0].dir.x) * snake->progress;
    snake->seg[0].rast.offset.y = (snake->seg[0].dir.y) * snake->progress;

    snake->seg[snake->length - 1].rast.size.x = RAST - abs(snake->seg[snake->length - 1].dir.x) * (RAST - snake->progress);
    snake->seg[snake->length - 1].rast.size.y = RAST - abs(snake->seg[snake->length - 1].dir.y) * (RAST - snake->progress);

    snake->seg[snake->length - 1].rast.offset.x = (snake->seg[snake->length - 1].dir.x < 0) * (RAST - snake->progress);
    snake->seg[snake->length - 1].rast.offset.y = (snake->seg[snake->length - 1].dir.y < 0) * (RAST - snake->progress);

    tile = Field_GetTile(field, snake->seg[snake->length - 1].rast.pos.x, snake->seg[snake->length - 1].rast.pos.y);
    if (tile != NULL)
    {
        tile->rast.draw = 1;
    }   

    tile = Field_GetTile(field, snake->seg[0].rast.pos.x, snake->seg[0].rast.pos.y);
    if (tile != NULL)   
    {
        tile->rast.draw = 1;
    }

    return;
  }



/******************************************************
    Funktion update Rasterlogik und steuerung.
    Kollisionsprüfung und wachstumsprüfung
*******************************************************/
void UpdateLogic(snake_t* snake, field_t* field)
{
    int i;
    field_segment_t* tile;

    if (snake->progress >= RAST)
    {
        tile = Field_GetTile(field, snake->seg[snake->length - 1].rast.pos.x, snake->seg[snake->length - 1].rast.pos.y);
        if (tile != NULL)
        {
            tile->type = TILE_EMPTY;
        }

        for (i = snake->length - 1; i > 0; i--)
        {
            tile = Field_GetTile(field, snake->seg[i - 1].rast.pos.x, snake->seg[i - 1].rast.pos.y);
            snake->seg[i] = snake->seg[i - 1];
        }

        snake->seg[snake->length - 1].rast.color = COLOR_WHITE;
        snake->seg[0].rast.pos = snake->target.pos;
        snake->progress = 0;
    }

    SetTurn(snake, InputControl());

    if (snake->seg[0].rast.pos.x == snake->target.pos.x && snake->seg[0].rast.pos.y == snake->target.pos.y)
    {
        snake->seg[0].dir = snake->dir;

        snake->target.pos.x = snake->seg[0].rast.pos.x + snake->dir.x;
        snake->target.pos.y = snake->seg[0].rast.pos.y + snake->dir.y;

        tile = Field_GetTile(field, snake->target.pos.x, snake->target.pos.y);
        if (tile == NULL)
        {
            fprintf(stderr, "Fehler: Ungültige Tile-Koordinaten (%d, %d)\n", snake->target.pos.x, snake->target.pos.y);
            return;
        }

        switch (tile->type)
        {
        case TILE_EMPTY:
        tile->type = TILE_SNAKE;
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
            tile->type = TILE_SNAKE;
            EeatFood(snake, &apple, field);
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
    
    if (!GenFood(food, snake, field))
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
    Belegt Sschlange ein Rasterfeld und gibt 1 zurück,
     wenn das Feld frei ist, sonst 0
*******************************************************/
static int SnakeOccupiesTile(const snake_t* snake, int x, int y)
{
    for (int i = 0; i < snake->length; i++)
    {
        if (snake->seg[i].rast.pos.x == x && snake->seg[i].rast.pos.y == y)
            return 1;
    }

    return 0;
}


/******************************************************
    Funktion Food für Schlange generieren
    zufallszahl im feld und nicht auf der Schlange
*******************************************************/
int GenFood(food_t* food, snake_t* snake, field_t* field)
{
    int free_tiles = 0;
    int selected_tile;

    if (food == NULL || snake == NULL || field == NULL || field->tiles == NULL)
        return 0;

    for (int y = 0; y < field->size.y; y++)
    {
        for (int x = 0; x < field->size.x; x++)
        {
            field_segment_t* tile = Field_GetTile(field, x+field->drawOrigin.x, y+field->drawOrigin.y);

            if (tile->type == TILE_EMPTY &&
                !SnakeOccupiesTile(snake, x + field->drawOrigin.x, y + field->drawOrigin.y))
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
            field_segment_t* tile = Field_GetTile(field, x+ field->drawOrigin.x, y+field->drawOrigin.y);

            if (tile->type == TILE_EMPTY &&
                !SnakeOccupiesTile(snake, x + field->drawOrigin.x, y + field->drawOrigin.y))
            {
                if (selected_tile == 0)
                {
                    food->rast.pos.x = x + field->drawOrigin.x;
                    food->rast.pos.y = y + field->drawOrigin.y;
                    food->rast.draw = 1;
                    tile->type = TILE_FOOD;
                    tile->rast.draw = 0;
                    return 1;
                }

                selected_tile--;
            }
        }
    }

    return 0;
}