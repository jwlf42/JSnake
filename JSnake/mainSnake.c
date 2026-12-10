/*
  Projektname:                 JSnake
  externe Schnittstelle:       Grafikausgabe mit Hilfe von "Simple Draw"
  Simple Draw:                 erstellt von Prof. Dr. Martin Gr�fe
  Datei:                       mainSnake.c
  Autor:                       Joel W�lfel
*/

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <windows.h>
#include "jprogramm.h"
#include "jfile.h"
#include "field.h"



int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	if (InitLog())
		return 1;

	InitWindow();
	
	while(gamestate!=exitgame)
	{
		switch (gamestate)
		{
		case menue:
			MenueLoop();
			break;
		case ready:
			GameReadyLoop();
			break;
		case running:
			GameLoop();
			break;
		case option:
			OptionLoop();
			break;
		case gameover:
			GameoverLoop();
			break;
		default:
			fprintf(stderr, "\nFehler: Kein g�ltiger Programmstatus: %d", gamestate);
			gamestate = menue;
		}
	}
	Field_Destroy(&gamefield);
	fprintf(stderr, "\nProgramm beendet\n");
	return 0;
}