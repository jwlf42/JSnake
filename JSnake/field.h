#ifndef FIELD_H
#define FIELD_H

#include "jconfig.h"

/* Pass a zero-initialized field on first use. */
int Field_Create(field_t* field, coordinates_t size);

/* Coordinates are local tile indices, starting at (0, 0). */
field_segment_t* Field_GetTile(field_t* field, int x, int y);

void Field_Destroy(field_t* field);

#endif
