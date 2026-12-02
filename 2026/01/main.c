#include <linux/limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

typedef struct idx_container {
	int idxs[2000];
	int len;
} Idx_container;

void print_container(Idx_container *cont) {
	for (int i = 0; i < cont->len; i++) {
		printf("%d\n", cont->idxs[i]);
	}
}

int contains(Idx_container *cont, int val) {
	for (int i = 0; i < cont->len; i++) {
		if (cont->idxs[i] == val)
			return i;
	}
	return -1;
};

int max(Idx_container *cont) {
	int big = 0;
	int id_of_b;
	for (int i = 0; i < cont->len; i++) {
		if (cont->idxs[i] > big) {
			big = cont->idxs[i];
			id_of_b = i;
		}
	}
	return id_of_b;
}

int min(Idx_container *cont) {
	int smallest = INT32_MAX;
	int id_of_s;
	for (int i = 0; i < cont->len; i++) {
		if (cont->idxs[i] < smallest && cont->idxs[i] != -1) {
			smallest = cont->idxs[i];
			id_of_s = i;
		}
	}
	// returns INT32_MAX for an empty cont
	return id_of_s;
}

int main(void) {
	FILE *f = fopen("input.txt", "r");
	int bufferlength = 255;
	char buffer[bufferlength];
	unsigned long sum = 0;

	f = fopen("input.txt", "r");
	Idx_container input;
	input.len = 0;

	while (fgets(buffer, bufferlength, f)) {
		sscanf(buffer, "%d", &input.idxs[input.len]);
		input.len++;
	}
	fclose(f);
	// print_container(&input);
	// printf("%d\n", (int)sizeof(input.idxs[0]));
	// printf("%d\n", input.idxs[input.len]);
	// printf("%d\n", contains(&input, 352));

	Idx_container counter;
	counter.len = 0;
	Idx_container unique_list;
	unique_list.len = 0;

	for (int i = 0; i < input.len; i++) {
		int idx = contains(&unique_list, input.idxs[i]);
		if (idx == -1) { // add new element
			unique_list.idxs[unique_list.len] = input.idxs[i];
			counter.idxs[unique_list.len] = 1;
			unique_list.len++;
			counter.len = unique_list.len;
		} else {
			counter.idxs[idx]++;
		}
	}
	// print_container(&counter);
	int big_three[3];
	int id_of_biggest;
	for (int i = 0; i < 3; i++) {
		id_of_biggest = max(&counter);
		big_three[i] = unique_list.idxs[id_of_biggest];
		counter.idxs[id_of_biggest] = -1;
	}
	int product = big_three[0] * big_three[1] * big_three[2];

	printf("idx: %d  %d  %d prod: %d\n", big_three[0], big_three[1], big_three[2], product);

	int small_three[3];
	int id_of_smallest;
	for (int i = 0; i < 3; i++) {
		id_of_smallest = min(&counter);
		small_three[i] = unique_list.idxs[id_of_smallest];
		counter.idxs[id_of_smallest] = INT32_MAX;
	}
	int s_product = small_three[0] * small_three[1] * small_three[2];

	printf("idx: %d  %d  %d prod: %d\n", small_three[0], small_three[1], small_three[2], s_product);
}
