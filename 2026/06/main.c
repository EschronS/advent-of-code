#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define TABLE_LEN (1567 * 2)

int node_cnt = 0;

typedef struct Node Node;
struct Node {
	int val;
	int neighbors;
	Node *neigh[4];
};

// node alloc mem and note address in lookup-table
Node *init_node(int in_val, Node **nlookup) {
	Node *node = calloc(1, sizeof(Node));
	node->val = in_val;
	node->neighbors = 0;
	nlookup[in_val] = node;
	for (int i = 0; i < 4; i++) {
		node->neigh[i] = NULL;
	}
	node_cnt++;
	return node;
}

// write addr to node2 into the neigh-store of node1
void insert_neigh(Node *node1, Node *node2) {
	assert(node1 != NULL && node2 != NULL);
	for (int i = 0; i < 4; i++) {
		if (node1->neigh[i] == node2) {
			return; // already known neigh
		}
		if (node1->neigh[i] == NULL) {
			node1->neigh[i] = node2;
			node1->neighbors++;
			// printf("number of neigh: %d\n", i + 1);
			return;
		}
	}
	printf("nodeval: %d\n", node1->val);
	printf("number of neigh: %d\n", 4 + 1);
	printf("insert_neigh(): tried to add 5th neighbor");
	exit(-1);
}

void conn_add(int from, int to, Node **nlookup) {
	if (nlookup[from] == NULL) { // origin doesn't exist yet
		nlookup[from] = init_node(from, nlookup);
	}
	if (nlookup[to] == NULL) { // target doesn't exist yet
		nlookup[to] = init_node(to, nlookup);
	}
	Node *f_node = nlookup[from];
	Node *t_node = nlookup[to];
	insert_neigh(f_node, t_node);
	insert_neigh(t_node, f_node);
}

void del_node(Node *node, Node **nlookup) {
	for (int i = 0; i < node->neighbors; i++) {
		Node *my_nei = node->neigh[i];
		// delete myself from my neighbors record
		for (int n = 0; n < my_nei->neighbors; n++) {
			if (my_nei->neigh[n] == node) {       // find myself
				if (n == my_nei->neighbors - 1) { // I'm last
					my_nei->neigh[n] = NULL;
					my_nei->neighbors--;
				} else { // swap me to the end
					my_nei->neigh[n] = my_nei->neigh[n + 1];
					my_nei->neigh[n + 1] = node;
				}
			}
		}
	}
	// del myself
	nlookup[node->val] = NULL;
	free(node);
	node_cnt--;
}

void parse_input05(FILE *f, Node **nlookup) {
	enum { FROM, FIRST, SECOND, THIRD, FORTH };
	int c = '\0';
	rewind(f);
	while (c != EOF) { // process file
		int names[5] = {0};
		int state = FROM;
		char buf[5] = {'\0'};           // buffer to read in nums str
		int i = 0;                      // buffer end
		while ((c = getc(f)) != EOF) {  // process line
			if (c >= '0' && c <= '9') { // number
				buf[i] = c;
				// printf("parse-c: %c\n", c);
				i++;
			} else if (c == '-' || c == ',' || c == '\n') {
				buf[i] = '\0';
				names[state] = (int)strtol(buf, NULL, 10);
				// printf("i: %d\n", i);
				// printf("buf: %s\n", buf);
				// printf("name: %d\n", names[state]);
				if (c == '\n') {
					// printf("ENDOFLINE\n");
					break;
				}
				state++;
				i = 0; // reset buffer
			} else {
				printf("parse_input05(): read illegal char");
				exit(-1);
			}
		}
		if (c == EOF) { // file ended, no new line
			break;
		}
		for (int k = FIRST; k <= state; k++) {
			conn_add(names[FROM], names[k], nlookup);
		}
	}
}

int main(int argc, char *argv[]) {
	FILE *file = fopen("input.txt", "r");
	Node *node_table[TABLE_LEN] = {NULL};
	parse_input05(file, node_table);
	fclose(file);
	printf("number of nodes: %d\n", node_cnt);
	int steps = (int)(sqrt((double)node_cnt) - 1) / 2;

	// search table for corner node
	Node *current;
	Node *last;
	for (int i = 0; i < TABLE_LEN; i++) {
		if (node_table[i] != NULL && node_table[i]->neighbors == 2) {
			current = node_table[i];
			last = node_table[i];
		}
	}
	printf("corner: %d\n", current->val);
	// step till middle
	for (int s = 0; s < steps; s++) {
		for (int i = 0; i < 4; i++) {
			if (current->neigh[i]->neighbors == 3 && current->neigh[i] != last) {
				last = current;
				current = current->neigh[i];
				printf("step to: %d\n", current->val);
				break;
			}
		}
	}
	printf("middle: %d\n", current->val);

	// PROBLEM: cant find center this way, multiple neighbors have
	// 4 neighbors if I try to move "down"
	// IDEA: delete whole corner at once till only one node is left
	Node *del_list[200] = {NULL};
	int delll = 0;

	int center_val = -1;
	while (center_val < 0) {
		for (int i = 0; i < TABLE_LEN; i++) {
			if (node_table[i] != NULL && node_table[i]->neighbors == 0) {
				printf("found center\n");
				center_val = node_table[i]->val;
				break;
			}
			if (node_table[i] != NULL && node_table[i]->neighbors <= 3) { // collect border
				// printf("found corner\n");
				del_list[delll] = node_table[i];
				delll++;
			}
		}
		// del all in del_list
		for (int i = 0; i < delll; i++) {
			// printf("del start\n");
			del_node(del_list[i], node_table);
			// printf("del succ\n");
		}
		delll = 0;
	}
	printf("%d\n", center_val);

	// free table
	for (int i = 0; i < TABLE_LEN; i++) {
		if (node_table[i] != NULL) {
			free(node_table[i]);
			node_cnt--;
		}
	}
	assert(node_cnt == 0); // check if all nodes have been freed
	return EXIT_SUCCESS;
}
