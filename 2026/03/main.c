#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// store the points for each column as their row pos idx
// for each point in a column check how far away the next pixel is
// check the parallel pixel N away to get a square

typedef struct mat {
	bool *data;
	int width;
	int depth;
} Mat;

void free_mat(Mat *m) { free(m->data); }

bool *alloc_forest(int width, int depth) { return calloc(width * depth, sizeof(bool)); }

bool check(Mat *grid, int x, int y) {
	if (x < 0 || y < 0 || x >= grid->width || y >= grid->depth) {
		printf("ERROR, accessed out of bounds!\n");
		exit(-1);
	}
	return grid->data[x + y * grid->width];
}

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
	Mat fmat;
	fmat.data = forest;
	fmat.width = line_len;
	fmat.depth = lines;

	// read in
	int idx = 0;
	while ((c = getc(f)) && c != EOF) {
		if (c == '#') {
			fmat.data[idx] = true;
			idx++;
		} else if (c == '.') {
			fmat.data[idx] = false;
			idx++;
		} // ignore \n
	}

	fclose(f);

	int square = 0;
	int x = 0; // initial tree x and y
	int y = 0;
	int down = 0;      // downwards looking target second tree
	int right_off = 0; // look right_off from initial tree to second tree
	while (x < line_len) {
		if (check(&fmat, x, y)) { // found tree
								  // check square for each further encountered tree
			right_off = 0;
			while (x + right_off < line_len) {
				down = y + 1;
				while (down < lines) {
					if (check(&fmat, x + right_off, down)) { // if second tree downwards
						/* bounds check */
						int bot_r_x = x + right_off + (down - y);
						int bot_r_y = down - right_off;
						int top_r_x = x + (down - y);
						int top_r_y = y - right_off;
						// bounds checks
						if (top_r_y >= 0 && bot_r_x < line_len) {
							// check corner trees
							if (check(&fmat, bot_r_x, bot_r_y) && check(&fmat, top_r_x, top_r_y)) {
								square++;
							}
						}
						// printf("x %d y %d down %d squares %d\n", x, y, down, square);
					}
					down++;
				}
				right_off++;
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

	free_mat(&fmat);

	printf("num of squares: %d\n", square);
}
