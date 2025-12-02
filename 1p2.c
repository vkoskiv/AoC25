#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

struct dial {
	int8_t pos;
	uint8_t n_pos;
};

// Returns 1 if dial == 0
int rotate(struct dial *d, char in[static 16]) {
	int rot = in[0] == 'L' ? -atoi(in + 1) : atoi(in + 1);

	int new_pos = d->pos;
	int zeroes = 0;
	// Already using a dumb loop, so just count the zeroes
	while (rot) {
		int step = rot < 0 ? -1 : 1;
		new_pos += step;
		if (new_pos > d->n_pos)
			new_pos = 0;
		if (new_pos < 0)
			new_pos = d->n_pos;
		if (!new_pos)
			zeroes++;
		rot = rot < 0 ? rot + 1 : rot - 1;
	}
	fprintf(stderr, "%s: %d -> %d\n", in, d->pos, new_pos);
	d->pos = new_pos;
	return zeroes;
}

int main(void) {
	struct dial dial = { .pos = 50, .n_pos = 99 };
	int zeroes = 0;
	FILE *input = fopen("1.txt", "r");
	char line[16] = { 0 };
	while (fgets(line, 16, input)) {
		if (line[0] == '\n')
			continue;
		char *nl = strchr(line, '\n');
		if (nl)
			*nl = '\0';
		zeroes += rotate(&dial, line);
	}
	fprintf(stdout, "result: %d\n", zeroes);
	return 0;
}
