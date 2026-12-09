
#ifndef FUNCTION_SNAKE_H
#define FUNCTION_SNAKE_H

#include "jconfig.h"

coordinates_t InputControl(void);

void SetTurn(snake_t* snake, coordinates_t requestedDirection);

void UpdateAnimation(snake_t* snake);

void UpdateLogic(snake_t* snake);

void GenFood(food_t* food);

#endif

