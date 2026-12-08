// 1 read in sequence as inputseq
// 2 put first/next instruction from inputseq into buffer
// 3 check wether repeating the buffer gives the desired barcode
// 3.1 to check wether a generated barcode is complient with the original
// get length of inputseq -> L
// create testsequence by repeating buffer L//len(buffer)+1 -times (keep ? as ?) -> testseq
// compare testseq and inputseq element by element
// 3.1.1 for ? in testseq check wether all elements in inputseq which are N away
// with N = len(buffer) are the same or ?
// 4 if they are complient add number of instr. to global instr. counter
// else jump to 2
//
// by stopping early I could reduce the runtime on the long input from 215ms to 145ms
// 1.48x faster
// tested with: sudo perf stat -v ./main

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define BUFLEN (21000)

int cnt_compare = 0;
int cnt_spaced = 0;
int cnt_caught_early = 0;

void print_arr(char *arr) {
	for (int i = 0; arr[i] != '\0'; i++) {
		putchar(arr[i]);
	}
	putchar('\n');
}

int read_line(FILE *f, char *buf) {
	int c = 'X';
	int pos = 0;
	while ((c = getc(f)) && c != '\n') {
		if (c == EOF)
			return EOF;
		if (pos >= BUFLEN - 1) {
			printf("read_line(): line too long, > %d", BUFLEN);
			exit(-1);
		}
		buf[pos] = c;
		pos++;
	}
	buf[pos] = '\0';
	return 1;
}

int get_line_len(char *chars) {
	int cnt = 0;
	while (cnt < BUFLEN) {
		if (chars[cnt] == '\0')
			return cnt;
		cnt++;
	}
	printf("get_line_len(): buffer didnt have 0-bit\n");
	exit(-1);
}

void transfer_one_char(char *inbuf, char *tbuf) {
	int in_len = get_line_len(inbuf);
	int t_len = get_line_len(tbuf);
	// printf("inlen: %d, t_len: %d\n", in_len, t_len + 1);
	if (in_len > t_len) {
		// printf("%d\n", t_len);
		tbuf[t_len] = inbuf[t_len];
		tbuf[t_len + 1] = '\0';
	} else {
		printf("transfer_one_char(): tried to transfer end of buffer, there isnt more to transfer!\n");
		exit(-1);
	}
}

// add check during extra to detect infeasable strings early
bool extrapolate(char *inbuf, char *tbuf, char *extrbuf) {
	int in_len = get_line_len(inbuf);
	int t_len = get_line_len(tbuf);
	int times = in_len / t_len + 1;
	for (int i = 0; i < times; i++) {
		for (int idx = 0; idx < t_len; idx++) {
			int extridx = i * t_len + idx;
			if (inbuf[extridx] == '\0') { // end of in-buffer
				extrbuf[extridx] = '\0';
				return true;
			}
			extrbuf[extridx] = tbuf[idx];
			if (extrbuf[extridx] != '?' && inbuf[extridx] != '?' && inbuf[extridx] != extrbuf[extridx]) { // stop early
				cnt_caught_early++;
				return false;
			}
		}
	}
	printf("extrapolate(): in-buf didnt have 0-bit when checking\n");
	exit(-1);
}

bool compare(char *inbuf, char *extrbuf, int t_len) {
	// redundant with early stopping in extrapolate
	for (int i = 0; inbuf[i] != '\0'; i++) {
		if (extrbuf[i] != '?' && inbuf[i] != '?' && inbuf[i] != extrbuf[i]) {
			cnt_compare++;
			return false;
		}
	}
	// check spaced in input holds
	int store_nonq = '-';
	int in_len = get_line_len(inbuf);
	for (int k = 0; k < t_len; k++) {
		store_nonq = '-';
		for (int p = 0; k + p < in_len; p += t_len) {
			// if (t_len == 5)
			// printf("k: %d, p: %d, store_nonq: %c\n", k, p, store_nonq);
			if (inbuf[k + p] != '?' && store_nonq == '-')
				store_nonq = inbuf[k + p];
			else if (inbuf[k + p] != '?' && inbuf[k + p] != store_nonq) {
				cnt_spaced++;
				return false;
			}
		}
	}
	return true;
}

int main(void) {
	FILE *file = fopen("input.txt", "r");
	char inbuf[BUFLEN];
	char testbuf[BUFLEN];
	testbuf[0] = '\0';
	char extrbuf[BUFLEN];
	extrbuf[0] = '\0';
	int instructs = 0;

	while (read_line(file, inbuf) != EOF) {
		transfer_one_char(inbuf, testbuf);
		extrapolate(inbuf, testbuf, extrbuf);
		int local_inst_cnt = 1;
		while (!compare(inbuf, extrbuf, local_inst_cnt)) {
			transfer_one_char(inbuf, testbuf);
			local_inst_cnt++;
			while (!extrapolate(inbuf, testbuf, extrbuf)) {
				transfer_one_char(inbuf, testbuf);
				local_inst_cnt++;
			}
		}
		instructs += local_inst_cnt;
		testbuf[0] = '\0';
		extrbuf[0] = '\0';
	}
	printf("instructions: %d\n", instructs);
	printf("compared exits: %d, spaced exits: %d, caught early: %d\n", cnt_compare, cnt_spaced, cnt_caught_early);
	fclose(file);
}
