#include <linux/limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#define CYCLE (6)

int lookup(char *c) {
	switch (*c) {
	case 'r':
		return 1;
		break;
	case 'o':
		return 2;
		break;
	case 'y':
		return 3;
		break;
	case 'g':
		return 4;
		break;
	case 'b':
		return 5;
		break;
	case 'v':
		return 6;
		break;
	}
	return -1;
}

int step(int pos, int goal) {
	if (pos == goal) {
		return CYCLE;
	} else if (goal > pos) {
		return goal - pos;
	} else if (goal < pos) {
		return CYCLE - (pos - goal);
	}
	return -1;
}

int main(void) {
	int curr_pos = 1; // r
	int dist_trav = 0;

	FILE *f = fopen("input.txt", "r");
	char c;

	while ((c = getc(f)) != '\n') {
		int goal = lookup(&c);
		dist_trav += step(curr_pos, goal);
		curr_pos = goal;
	}
	fclose(f);

	printf("dist: %d\n", dist_trav);
}
