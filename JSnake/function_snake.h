
#ifndef FUNCTION_SNAKE_H
#define FUNCTION_SNAKE_H

#include "jconfig.h"

coordinates_t InputControl(void);

void SetTurn(snake_t* snake, coordinates_t requestedDirection);

void EeatFood(snake_t* snake, food_t* food, field_t* field);

void UpdateAnimation(snake_t* snake, field_t* field);

void UpdateLogic(snake_t* snake, field_t* field, food_t* food);

int GenFood(food_t* food, field_t* field);

#endif

