#include <stdio.h>

int count_digits(char *s) {
	int count = 0;
	if (!s) return 0;
	for (char *p = s; *p; ++p) {
		if (*p >= '0' && *p <= '9')
			++count;
	}
	return count;
}

int main(int argc, char **argv) {
	if (argc < 2) {
		printf("Usage: %s <string>\n", argv[0]);
		return 0;
	}
	int n = count_digits(argv[1]);
	printf("Digits: %d\n", n);
	return 0;
}
