#ifndef INIT_SGAME
#define INIT_SGAME

#include "jconfig.h"

void InitGame();

void InitFood(food_t* f);

void InitSnake(snake_t* snake, field_t* field, coordinates_t dir, color_t farbe, int length);

#endif
