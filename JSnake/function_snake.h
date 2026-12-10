
#ifndef FUNCTION_SNAKE_H
#define FUNCTION_SNAKE_H

#include "jconfig.h"

coordinates_t InputControl(void);

void SetTurn(snake_t* snake, coordinates_t requestedDirection);

void UpdateAnimation(snake_t* snake);

void UpdateLogic(snake_t* snake, field_t* field);

int GenFood(food_t* food, snake_t* snake, field_t* field);

#endif

