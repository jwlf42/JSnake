/*
  Projektname:                 JSnake
  externe Schnittstelle:       Grafikausgabe mit Hilfe von "Simple Draw"
  Simple Draw:                 erstellt von Prof. Dr. Martin Gr�fe
  Datei:                       draw_jprogramm.c
  Autor:                       Joel W�lfel
*/

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include "simple_draw.h"
#include "draw_jprogramm.h"

static void DrawField(const field_t* field)
{
    if (field == NULL || field->tiles == NULL)
        return;

    for (int y = 0; y < field->size.y; y++)
    {
        for (int x = 0; x < field->size.x; x++)
        {
            field_segment_t* tile = &field->tiles[y * field->size.x + x];

            if (tile->type != TILE_EMPTY)
            {
                if (tile->rast.draw == 0)
                    continue;

                tile->rast.draw = 0;   
                DrawRectFillRast(tile->rast, 2);
            }
        }
    }
}



/******************************************************
    Funktion Zeichnung des Spieles

*******************************************************/
void DrawGame()
{
    char sbuffer[20];
    coordinates_t pix;

    if (score != last_score)
    {
        sprintf(sbuffer, "Score: %d", score);
        PlaceTextDynamic((gamefield.drawOrigin.x + gamefield.size.x+2)*RAST, (gamefield.drawOrigin.y)*RAST, sbuffer, richtung_L);
        last_score = score;
    }

    if (highscore != last_highscore)
    {
        sprintf(sbuffer, "Highscore %d", highscore);
        PlaceTextDynamic((gamefield.drawOrigin.x + gamefield.size.x+2)*RAST, (gamefield.drawOrigin.y+1)*RAST, sbuffer, richtung_L);
        last_highscore = highscore;
    }

    if (apple.rast.draw == 1)
    {
        pix = RastToPix(apple.rast.pos);
        DrawRectFillRast(apple.rast, 2);
        SetPen(101, 67, 33, 5);
        DrawLine(pix.x + 12, pix.y + 8, pix.x + 12, pix.y + 2);

        apple.rast.draw = 0;
    }


    DrawField(&gamefield);
    
    //Schlangenblock uebermalen
    DrawRectFillRast(Jsnake.seg[Jsnake.length-1].rast, 2);

    //Schlangenkopf malen
    DrawRectFillRast(Jsnake.seg[0].rast, 2);
  
    return;
}



/******************************************************
  Zeichnet ein gef�lltes Quadrat auf Rasterposition 
  Strichst�rke (w) --> beeinflusst die Zeichengeschwindigkeit
*******************************************************/
void DrawRectFillRast(rast_t rast, int w)
{
    coordinates_t pix;

    pix = RastToPix(rast.pos);
    pix.x += rast.offset.x;
    pix.y += rast.offset.y;
    DrawRectFill(rast.size, pix.x, pix.y, rast.color, w);

    return;
}



/******************************************************
  Zeichnet ein Quadrat auf Rasterposition
  Strichstaerke (w) --> beeinflusst die Zeichengeschwindigkeit
*******************************************************/
void DrawRectRast(rast_t rast, int w)
{
    coordinates_t pix;

    pix = RastToPix(rast.pos);
    pix.x += rast.offset.x;
    pix.y += rast.offset.y;
    DrawRect(rast.size, pix.x, pix.y, rast.color, w);

    return;
}



/******************************************************
  Zeichnet ein gef�lltes Quadrat auf Position (x,y) in
  der groe�e (size), (farbe) und Strichst�rke (w)
*******************************************************/
void DrawRectFill(coordinates_t size, int x, int y, color_t farbe, int w)
{
    int i;
    int x_size = x + size.x;
    int y_size = y + size.y;

    SetPen(farbe.r, farbe.g, farbe.b, w);

    for (i = y; i < y_size; i += w)
    {
        DrawLine(x, i, x_size, i);
    }

    return;
}



/******************************************************
  Zeichnet ein Quadrat auf position (x,y) in der gr��e 
  (size), (farbe) und Strichst�rke (w)
*******************************************************/
void DrawRect(coordinates_t size, int x, int y, color_t farbe, int w)
{ 
    SetPen(farbe.r, farbe.g, farbe.b, w);
    MoveTo(x, y);
    DrawTo(x+size.x,y);
    DrawTo(x+size.x,y+size.y);
    DrawTo(x,y+size.y);
    DrawTo(x,y);

    return;
}



/******************************************************
  Hilfsfunktion alle statischen elemente in Initialisierung

*******************************************************/
void DrawStaticGame()
{
    PlaceTextDynamic(((gamefield.size.x/2)+gamefield.drawOrigin.x)*RAST, (gamefield.drawOrigin.y - 2) * RAST, "JSnake", richtung_L);
    PlaceTextDynamic((gamefield.drawOrigin.x + gamefield.size.x+2)*RAST, ((gamefield.size.y / 2)+2) * RAST, "Spielen mit den Tasten \"W, A ,S, D\"", richtung_L);

    //standardfield.draw = 1;
    //gamefield.tiles->rast.draw= 1;
    apple.rast.draw = 1;
    last_highscore = -1;
    last_score = -1;

    return;
}



/******************************************************
  Hilfsfunktion Umrechnung Rasterkoordinaten 
  in Pixelkoordinaten
*******************************************************/
coordinates_t RastToPix(coordinates_t pos)
{
    coordinates_t pix;

    pix.x = pos.x * RAST;
    pix.y = pos.y * RAST;

    return pix;
}



/******************************************************
  Hilfsfunktion Textausrichtung 
  (Linksb�ndig, mittig, Rechtsbuendig)
*******************************************************/
void PlaceTextDynamic(int x, int y, char* text, richtung_t modus)
{

    int textWidth = strlen(text) * 7;
    if (modus == richtung_L)
    {
        PlaceText(x, y, text);
    }
    if (modus == richtung_M)
    {
        PlaceText(client.x / 2 - textWidth / 2, y, text);
    }
    if (modus == richtung_R)
    {
        PlaceText(client.x - x - textWidth, y, text);
    }

    return;
}