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
	int counter[6];
	for (int i = 0; i < 6; i++)
		counter[i] = 0;

	int head = 0;

	FILE *f = fopen("input.txt", "r");
	char c;

	while ((c = getc(f)) != '\n') {
		counter[lookup(&c) - 1]++;
	}
	fclose(f);

	int curr_pos = 1; // r
	int dist_trav = 0;

	while (counter[1] != 0) {
		if (counter[head] == 0) {
			if (head == 0) // if r wrap
				head = 5;
			else
				while (counter[head] <= 0 && head > 1)
					head--;
			// printf("%d\n", head);
		}

		dist_trav += step(curr_pos, head + 1);
		curr_pos = head + 1;
		// printf("%d\n", counter[head]);
		counter[head]--;
	}

	printf("dist: %d\n", dist_trav);
}
