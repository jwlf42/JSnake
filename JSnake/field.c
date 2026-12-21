#include <stdlib.h>

#include "field.h"

int Field_Create(field_t* field, coordinates_t size)
{
    coordinates_t windowmid = { clientcenter.x, clientcenter.y };
    field_segment_t* tiles;
    size_t tile_count;

    if (field == NULL || size.x <= 0 || size.y <= 0)
        return 0;

    if ((size_t)size.x > (size_t)-1 / (size_t)size.y)
        return 0;

    tile_count = (size_t)size.x * (size_t)size.y;

    tiles = (field_segment_t*)calloc(tile_count, sizeof(field_segment_t));
    if (tiles == NULL)
        return 0;

    for (int y = 0; y < size.y; y++)
    {
        for (int x = 0; x < size.x; x++)
        {
            field_segment_t* tile = &tiles[y * size.x + x];
            
            if (x == 0 || y == 0 || x == size.x - 1 || y == size.y - 1)
            {
                tile->type = TILE_WALL;
                tile->rast.color = COLOR_BLACK;
            }
            else
            {
                tile->type = TILE_EMPTY;
                tile->rast.color = COLOR_WHITE;
            }

            tile->rast.pos.x = (windowmid.x/RAST) - (size.x / 2) + x;
            tile->rast.pos.y = (windowmid.y/RAST) - (size.y / 2) + y;
            tile->rast.size.x = RAST;
            tile->rast.size.y = RAST;
            tile->rast.offset.x = 0;
            tile->rast.offset.y = 0;
            tile->rast.draw = 1;
        }
    }

    free(field->tiles);
    field->tiles = tiles;
    field->size = size;
    field->drawOrigin = field->tiles[0].rast.pos;

    return 1;
}

field_segment_t* Field_GetTile(field_t* field, int x, int y)
{
    int localX;
    int localY;

    if (field == NULL || field->tiles == NULL)
    {
        return NULL;
    }

    localX = x - field->drawOrigin.x;
    localY = y - field->drawOrigin.y;

    if (localX < 0 || localY < 0 ||
        localX >= field->size.x || localY >= field->size.y)
    {
        return NULL;
    }

    return &field->tiles[localY * field->size.x + localX];
}

void Field_Destroy(field_t* field)
{
    if (field == NULL)
        return;

    free(field->tiles);
    field->tiles = NULL;
    field->size.x = 0;
    field->size.y = 0;
}
