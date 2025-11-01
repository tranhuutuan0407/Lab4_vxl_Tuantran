#include "global.h"

int STATUS = INIT;

int RED = 5;
int YELLOW = 2;
int GREEN = 3;

int t = 0;

void update() {
	if (RED != YELLOW + GREEN) {
		RED = 5;
		GREEN = 3;
		YELLOW = 2;
	}
}
