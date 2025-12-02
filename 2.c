#define _POSIX_C_SOURCE 200112L
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>

static inline uint64_t powi(int v, int p) {
	uint64_t ret = v;
	while (p--) {
		ret *= 10;
	}
	return ret;
}
// idx 0 == ones, 1 == tens, etc.
uint64_t digit(uint64_t v, int idx) {
	return ((v % powi(1, idx + 1)) - (v % powi(1, idx))) / powi(1, idx);
}

uint64_t pat_num(uint64_t v, int len, int off) {
	int ret = 0;
	for (int i = 0; i < len; ++i)
		ret += powi(1, i) * digit(v, i + off);
	return ret;
}

int scan_repeats(uint64_t v, int digits, int seqlen) {
	int pat_slots = digits / seqlen;
	uint64_t initial = pat_num(v, seqlen, 0);
	int offset = seqlen;
	pat_slots--;
	for (int i = 0; i < pat_slots; ++i) {
		if (pat_num(v, seqlen, offset) != initial)
			return 0;
		offset += seqlen;
	}
	return 1;
}

uint64_t check_value(uint64_t v) {
	uint64_t divisor = 1;
	int digits = 0;
	while (v / divisor) {
		digits++;
		divisor *= 10;
	}
	// Since we're looking for sequences repeated twice, we can rule out numbers
	// with odd number of digits
	if (digits & 1)
		return 0;
	for (int seqlen = digits/2; seqlen > 0; seqlen /= 2) {
		if (scan_repeats(v, digits, seqlen)) {
			// fprintf(stderr, "%lu: NOK\n", v);
			return 1;
		} else {
			return 0;
		}
	}
		
	return 0;
}

uint64_t sum_range(uint64_t beg, uint64_t end) {
	uint64_t sum = 0;
	for (uint64_t val = beg; val <= end; ++val)
		sum += check_value(val) ? val : 0;
	return sum;
}

int count_range(uint64_t beg, uint64_t end) {
	int invalid = 0;
	for (uint64_t val = beg; val <= end; ++val)
		invalid += check_value(val);
	return invalid;
}

int main(int argc, char *argv[]) {
	if (argc == 2) {
		uint64_t val = atoll(argv[1]);
		fprintf(stderr, "%lu: %s\n", val, check_value(val) ? "NOK": "OK ");
		return 0;
	}
	int fd = open("2.txt", O_RDONLY);
	if (fd < 0) {
		perror("open");
		return 1;
	}
	struct stat sb;
	fstat(fd, &sb);
	char *input = mmap(NULL, sb.st_size, PROT_READ | PROT_WRITE, MAP_PRIVATE, fd, 0);
	if (input == MAP_FAILED) {
		perror("mmap");
		return 1;
	}
	close(fd);

	uint64_t sum = 0;
	char *range_ctx;
	char *range = strtok_r(input, ",", &range_ctx);
	do {
		char *inner_ctx;
		char *beg = strtok_r(range, "-", &inner_ctx);
		char *end = strtok_r(NULL, "-", &inner_ctx);
		sum += sum_range(atol(beg), atol(end));
	} while ((range = strtok_r(NULL, ",", &range_ctx)));
	
	munmap(input, sb.st_size);
	fprintf(stdout, "result: %zu\n", sum);
	return 0;
}
