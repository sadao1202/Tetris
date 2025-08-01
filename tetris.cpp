#include <stdio.h>
#include <thread>
#include <conio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

#include "mino.hpp"
#include "minoShapes.hpp"

int minoX = 5, minoY = 0;
int minoType = 0, minoAngle = 0;
int score = 0;

char displayBuffer[FIELD_HEIGHT][FIELD_WIDTH];

void display() {
	memcpy(displayBuffer, field, sizeof(field));
	for (int i = 0; i < MINO_HEIGHT; i++)
		for (int j = 0; j < MINO_WIDTH; j++)
			displayBuffer[minoY + i][minoX + j] |= minoShapes[minoType][minoAngle][i][j];

	system("cls");
	printf("Score : %d\n", score);
	for (int i = 0; i < FIELD_HEIGHT; i++) {
		for (int j = 0; j < FIELD_WIDTH; j++)
			printf(displayBuffer[i][j] ? "#" : " ");
		printf("\n");
	}
}

inline constexpr bool isHit(int _minoX, int _minoY, int _minoType, int _minoAngle) {
	for (int i = 0; i < MINO_HEIGHT; i++)
		for (int j = 0; j < MINO_WIDTH; j++)
			if (minoShapes[_minoType][_minoAngle][i][j]
				&& field[_minoY + i][_minoX + j])
				return true;
	return false;
}

void resetMino() {
	minoX = rand() % 7 + 1;
	minoY = 0;
	minoType = rand() % MINO_TYPE_MAX;
	minoAngle = rand() % MINO_ANGLE_MAX;
	if (isHit(minoX, minoY, minoType, minoAngle)) {
		printf("Game Over\n");
		getchar();
		exit(0);
	}
}

int main() {
  srand(time(NULL));
  resetMino();

  memset(field, 0, sizeof(field));
	for (int i = 0; i < FIELD_HEIGHT; i++)
		field[i][0] = field[i][FIELD_WIDTH-1] = 1;
	for (int i = 0; i < FIELD_WIDTH; i++)
		field[FIELD_HEIGHT-1][i] = 1;
  
  using namespace std::chrono;
  steady_clock::time_point lastDrop = steady_clock::now();
  const milliseconds dropInterval(500);

  while (1) {
		if (_kbhit()) {
			switch (_getch()) {
			// case 'w':
			case 's':	
				if (!isHit(
					minoX,		// int _minoX
					minoY + 1,	// int _minoY
					minoType,	// int _minoType
					minoAngle))	// int _minoAngle
					minoY++; 
				break;
			case 'a':	
				if(!isHit(
					minoX-1,	// int _minoX
					minoY,		// int _minoY
					minoType,	// int _minoType
					minoAngle))	// int _minoAngle
					minoX--; 
				break;
			case 'd':	
				if (!isHit(
					minoX + 1,	// int _minoX
					minoY,		// int _minoY
					minoType,	// int _minoType
					minoAngle))	// int _minoAngle
					minoX++; 
				break;
			case 0x20:	
				if (!isHit(
					minoX,								// int _minoX
					minoY,								// int _minoY
					minoType,							// int _minoType
					(minoAngle + 1) % MINO_ANGLE_MAX))	// int _minoAngle 
					minoAngle = (minoAngle + 1) % MINO_ANGLE_MAX;
			}
			display();
		}
    if (steady_clock::now() - lastDrop >= dropInterval) {
      lastDrop = steady_clock::now();

			if (isHit(minoX, minoY + 1, minoType, minoAngle)) {
				for (int i = 0; i < MINO_HEIGHT; i++)
					for (int j = 0; j < MINO_WIDTH; j++)
						field[minoY + i][minoX + j] |= minoShapes[minoType][minoAngle][i][j];

				{
					for (int i = 0; i < FIELD_HEIGHT - 1; i++) {
						bool lineFill = true;
						for (int j = 1; j < FIELD_WIDTH - 1; j++) {
							if (!field[i][j])
								lineFill = false;
						}

						if (lineFill) {
							for (int j = i; 0 < j; j--)
								memcpy(field[j], field[j - 1], FIELD_WIDTH);
							score += 10;
						}
					}
				}
				resetMino();
			}
			else {
        minoY++;
      }
			display();
		}
  }
}