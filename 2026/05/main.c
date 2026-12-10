// components:
// - stuct which holds the buttons which are present
// - parse func, which reads in the input and poulates the struct
//   with the correct buttons
// - button implementations
// - storage for the current display state
// - "set" which stores the computed values (array)
//
// im pretty sure the max possible value is 999

#define BUFLEN (1000)
#define SETLEN (10000)

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// FILO stack for storing ints
// static size, defined on init
typedef struct stack {
	int *start;
	int capacity;
	int head;
} Stack;

void stack_init(Stack *sta, int capacity) {
	sta->start = calloc(capacity, sizeof(int));
	sta->capacity = capacity;
	sta->head = 0;
}

void stack_push(Stack *sta, int val) {
	sta->start[sta->head + 1] = val;
	sta->head++;
}

int stack_pop(Stack *sta) {
	sta->head--;
	return sta->start[sta->head + 1];
}

void stack_free(Stack *sta) { free(sta->start); }

void insert(int *disp, int p1, int p2) {
	*disp = *disp * 10 + p1;
	;
}

void mult(int *disp, int p1, int p2) {
	// printf("%d %d\n", p1, p2);
	*disp = *disp * p1;
	;
}

void divide(int *disp, int p1, int p2) {
	*disp = *disp / p1;
	;
}

void replace(int *disp, int p1, int p2) {
	if (*disp == 0 && p1 == 0) {
		*disp = p2;
		return;
	}
	char buf[BUFLEN] = {'0'};
	// printf("test %d", *disp);
	sprintf(buf, "%d", *disp);
	for (int i = 0; buf[i] != '\0'; i++) {
		if (buf[i] == p1 + '0') {
			buf[i] = p2 + '0';
		}
	}
	*disp = strtol(buf, NULL, 10); // str to int
}

void oct(int *disp, int p1, int p2) {
	if (*disp == 0)
		return;
	// int *buf = malloc(sizeof(int) * BUFLEN);
	int buf[BUFLEN] = {0};
	int n = *disp;
	int i = 0;
	while (n > 0) {
		buf[i] = n % 8;
		n /= 8;
		i++;
	}
	*disp = 0;
	while (i >= 0) {
		*disp = *disp * 10 + buf[i];
		i--;
	}
	// free(buf);
}

void backspace(int *disp, int p1, int p2) {
	*disp = *disp / 10;
	;
}

typedef struct Button {
	void (*fn)(int *, int, int);
	int params[2];
} Button;

typedef struct Microwave {
	// buttons
	Button *butts;
	int len;

} Microwave;

void del_mw(Microwave *mw) { free(mw->butts); }

enum { INSIDE, OUTSIDE };
enum { INSERT, MULT, DIVIDE, REPLACE, NONE };

/* end parsing current button */
void end_butt(int *state, int *op_type, int *pos_in_mv) {
	*state = OUTSIDE;
	*op_type = NONE;
	*pos_in_mv += 1;
}

int parse_input(FILE *f, Microwave *mv) {
	int c;
	int nbutts = 0;
	while ((c = getc(f)) && c != '\n' && c != EOF) {
		if (c == ']')
			nbutts++;
	}
	rewind(f);
	// allocate mv-storage
	mv->butts = malloc(sizeof(Button) * nbutts);
	mv->len = nbutts;

	int state = OUTSIDE;
	int op_type = NONE;
	int pos_in_mv = 0;

	while ((c = getc(f)) && c != '\n' && c != EOF) {
		if (c == '[' && state == OUTSIDE) {
			state = INSIDE;
		} else if (state == INSIDE) {
			switch (c) {
			case 'o':
				mv->butts[pos_in_mv].fn = oct;
				end_butt(&state, &op_type, &pos_in_mv);
				break;
			case 'b':
				mv->butts[pos_in_mv].fn = backspace;
				end_butt(&state, &op_type, &pos_in_mv);
				break;
			case '*':
				op_type = MULT;
				mv->butts[pos_in_mv].fn = mult;
				break;
			case '/':
				op_type = DIVIDE;
				mv->butts[pos_in_mv].fn = divide;
				break;
			case ']':
				if (op_type == INSERT) {
					mv->butts[pos_in_mv].fn = insert;
				}
				end_butt(&state, &op_type, &pos_in_mv);
				break;
			case '-':
				op_type = REPLACE;
				break;
			}
			if (c >= '0' && c <= '9') { // number
				switch (op_type) {
				case NONE:
					mv->butts[pos_in_mv].params[0] = c - '0';
					op_type = INSERT;
					break;
				case REPLACE: // second param
					mv->butts[pos_in_mv].fn = replace;
					mv->butts[pos_in_mv].params[1] = c - '0';
					end_butt(&state, &op_type, &pos_in_mv);
					break;
				case MULT:
				case DIVIDE:
					mv->butts[pos_in_mv].params[0] = c - '0';
					end_butt(&state, &op_type, &pos_in_mv);
					break;
				}
			}
		}
	}
	return EXIT_SUCCESS;
}

void test_mv(Microwave *mv, int *disp) {
	for (int i = 0; i < mv->len; i++) {
		mv->butts[i].fn(disp, mv->butts[i].params[0], mv->butts[i].params[1]);
		printf("%d\n", *disp);
	}
}

int main(void) {
	bool found[SETLEN] = {false};
	int display = 0;

	FILE *file = fopen("input.txt", "r");
	Microwave mv;
	parse_input(file, &mv);
	fclose(file);



	// test_mv(&mv, &display);
	// brute force
	// exit(-1);
	for (int i = 0; i < mv.len; i++) {
		for (int p = 0; p < mv.len; p++) {
			for (int k = 0; k < mv.len; k++) {
				mv.butts[i].fn(&display, mv.butts[i].params[0], mv.butts[i].params[1]);
				if (!found[display]) {
					printf("%d\n", display);
				}
				found[display] = true;
				mv.butts[p].fn(&display, mv.butts[p].params[0], mv.butts[p].params[1]);
				if (!found[display]) {
					printf("%d\n", display);
				}
				found[display] = true;
				mv.butts[k].fn(&display, mv.butts[k].params[0], mv.butts[k].params[1]);
				if (!found[display]) {
					printf("%d\n", display);
				}
				found[display] = true;
				display = 0;
			}
		}
	}

	int sum = 0;
	for (int i = 0; i < BUFLEN; i++) {
		if (found[i]) {
			sum += i;
		}
	}
	printf("\n%d\n", sum);

	del_mw(&mv);
	return EXIT_SUCCESS;
}
