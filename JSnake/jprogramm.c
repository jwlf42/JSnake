/*
  Projektname:                 JSnake
  externe Schnittstelle:       Grafikausgabe mit Hilfe von "Simple Draw"
  Simple Draw:                 erstellt von Prof. Dr. Martin Gr�fe
  Datei:                       Jprogramm.c
  Autor:                       Joel W�lfel
*/

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <windows.h>
#include "jprogramm.h"
#include "jfile.h"
#include "init_sgame.h"
#include "function_snake.h"
#include "draw_jprogramm.h"
#include "jbutton.h"
#include "simple_draw.h"



/******************************************************
   Fenster goe�e f�r simple draw zu Vollbild anpassen
   Spielfeld, Buttons und Highscore Initialisieren
*******************************************************/
void InitWindow()
{
	int border = GetSystemMetrics(SM_CXFRAME);    // Rahmen links/rechts
	int title = GetSystemMetrics(SM_CYCAPTION);  // Titelleiste oben
	int menu = GetSystemMetrics(SM_CYMENU);    

	screen.x = GetSystemMetrics(SM_CXSCREEN);
	screen.y = GetSystemMetrics(SM_CYSCREEN);

	client.x = screen.x - 2 * border;     // clientWidth =bildschirmbreite minus rand rechts links
	client.y = screen.y - title - border - menu;

	clientcenter.x = client.x / 2;
	clientcenter.y = client.y / 2;

	Rand_Links = 2 * RAST;
	Rand_Oben = 8 * RAST;

	controlColor = COLOR_SNAKEGREEN;

	ResizeGraphic(0, 0, client.x, client.y);

	ClearGraphic();

	InitProgrammButtons();
	
	return;
}



/******************************************************
   Startbildschrim Hauptmenue
   
*******************************************************/
void MenueLoop()
{
	button_t* MenueButtons[] = { &Starten, &Beenden, &Optionen };
	const int NUM_GO_BUTTONS = 3;
	int i;

	for (i = 0; i < NUM_GO_BUTTONS; i++)
	{
		MenueButtons[i]->needsredraw = 1;
	}

	PlaceTextDynamic(60, 150, "JSNAKE", richtung_M);

	while(CheckDDE(&gamestate)==0)
	{
		DrawButtons(MenueButtons, NUM_GO_BUTTONS);

		if(Starten.clicked & 2)
		{
			ClearGraphic();
			gamestate = ready;
			break;
		}

		if (Optionen.clicked & 2)
		{
			ClearGraphic();
			gamestate = option;
			break;
		}

		if (Beenden.clicked & 2)
		{
			ClearGraphic();
			gamestate = exitgame;
			break;
		}
	}
	return;
}



/******************************************************
   Warten aud Eingabe Bildschirm

*******************************************************/
void GameReadyLoop()
{
	button_t* GameReadyButtons[] = {&Hauptmenue};
	coordinates_t input={0,0};
	const int NUM_GO_BUTTONS = 1;
	int i;

	for (i = 0; i < NUM_GO_BUTTONS; i++)
	{
		GameReadyButtons[i]->needsredraw = 1;
	}

	InitGame();
	if (gamestate != ready)
		return;

	while(CheckDDE(&gamestate)==0)
	{
		DrawButtons(GameReadyButtons, NUM_GO_BUTTONS);

		input = InputControl();

		if (input.x != 0 || input.y != 0)
		{
			gamestate = running;
			//ClearGraphic();
			InitSnake(&Jsnake, input, controlColor, 3);
			break;
		}

		if (Hauptmenue.clicked & 2)
		{
			ClearGraphic();
			gamestate = menue;
			break;
		}
	}
	return;
}



/******************************************************
   Speiel schleife

*******************************************************/
void GameLoop()
{	
	//DrawStaticGame();
	//DrawGame();
	while(CheckDDE(&gamestate)==0)
	{
		UpdateLogic(&Jsnake, &gamefield);
		if (gamestate != running)
			break;
		UpdateAnimation(&Jsnake);
		DrawGame();
		Sleep(14);
	}
	return;
}



/******************************************************
   Optionen Bildschirm

*******************************************************/
void OptionLoop()
{
	button_t* OptionButtons[] = { &gruen, &blau, &lila, &rot, &hellgrau, &dunkelblau, &Back };
	const int NUM_GO_BUTTONS = 7;
	coordinates_t size = { OP_BUTTON,OP_BUTTON };
	int i;

	for (i = 0; i < NUM_GO_BUTTONS; i++)
	{
		OptionButtons[i]->needsredraw = 1;
	}
	
	PlaceTextDynamic(60, 150, "Schlangenfarbe w�hlen", richtung_M);
	PlaceText(client.x / 2 + 150, 150, "Anzeige:");

	while(CheckDDE(&gamestate)==0)
	{
		DrawButtons(OptionButtons, NUM_GO_BUTTONS);
		DrawRectFill(size, client.x / 2 + 220, 128, controlColor, 3);

		if (gruen.clicked & 2)
		{
			controlColor = gruen.normalcolor;
		}

		if (blau.clicked & 2)
		{
			controlColor = blau.normalcolor;
		}

		if (lila.clicked & 2)
		{
			controlColor = lila.normalcolor;
		}

		if (rot.clicked & 2)
		{
			controlColor = rot.normalcolor;
		}

		if (hellgrau.clicked & 2)
		{
			controlColor = hellgrau.normalcolor;
		}

		if (dunkelblau.clicked & 2)
		{
			controlColor = dunkelblau.normalcolor;
		}

		if (Back.clicked & 2)
		{
			ClearGraphic();
			gamestate = menue;
			break;
		}
	}
	return;
}



/******************************************************
   Gameoverbilschirm

*******************************************************/
void GameoverLoop()
{
	button_t* GameOverButtons[] = {&Neustart, &Hauptmenue};
	const int NUM_GO_BUTTONS = 2;
	int i;

	for (i = 0; i < NUM_GO_BUTTONS; i++)
	{
		GameOverButtons[i]->needsredraw = 1;
	}

	SaveScore();
	PlaceText((gamefield.size.x / 2) * RAST, (gamefield.size.y / 2) * RAST, "GAME OVER");
	//PlaceText(((FIELD_WIDTH / 2) * RAST)+Rand_Links, ((FIELD_HEIGHT / 2) * RAST)+Rand_Oben, "GAME OVER");

	while(CheckDDE(&gamestate)==0)
	{
		DrawButtons(GameOverButtons, NUM_GO_BUTTONS);

		if (Hauptmenue.clicked & 2)
		{
			ClearGraphic();
			gamestate = menue;
			break;
		}
		if (Neustart.clicked & 2)
		{
			ClearGraphic();
			gamestate = ready;
			break;
		}
	}
	return;
}