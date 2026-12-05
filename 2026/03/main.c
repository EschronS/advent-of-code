#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// store the points for each column as their row pos idx
// for each point in a column check how far away the next pixel is
// check the parallel pixel N away to get a square

bool *alloc_forest(int width, int depth) { return malloc(sizeof(bool) * (width)*depth); }

void print_map(bool *forest, int line_len, int depth, int file_len) {
	for (int i = 0; i < file_len - depth; i++) {
		printf("%d", forest[i]);
		if ((i + 1) % line_len == 0)
			printf("\n");
	}
}

int main(void) {
	FILE *f = fopen("input.txt", "r");

	fseek(f, 0, SEEK_END);
	long file_len = ftell(f); // byte
	rewind(f);

	long line_len = 0;
	char c;
	while ((c = getc(f)) && c != '\n') {
		line_len++;
	}
	rewind(f);
	printf("file len: %ld, line len: %ld\n", file_len, line_len);

	// allocate
	int lines = file_len / (line_len + 1);
	bool *forest = alloc_forest(line_len, lines);

	// read in
	int idx = 0;
	while ((c = getc(f)) && c != EOF) {
		if (c == '#') {
			forest[idx] = true;
			idx++;
		} else if (c == '.') {
			idx++;
		} // ignore \n
	}

	fclose(f);

	int square = 0;
	int x = 0; // initial tree x and y
	int y = 0;
	int down = 0; // downwards looking target second tree
	while (x < line_len) {
		if (forest[x + y * line_len]) { // found tree
			// check square for each further encountered tree
			down = y + 1;
			while (down < lines) {
				if (forest[x + down * line_len]) { // if second tree downwards
					/* bounds check */             /*check right and top right*/
					if (down - y + x < line_len && forest[x + down * line_len + down - y] &&
						forest[x + y * line_len + down - y]) {
						square++;
					}
					// printf("x %d y %d down %d squares %d\n", x, y, down, square);
				}
				down++;
			}
		}
		if (y < lines - 1)
			y++;
		else { // walk right
			y = 0;
			x++;
		}
	}
    // print_map(forest, line_len, lines, file_len);

	free(forest);

	printf("num of squares: %d\n", square);
}
