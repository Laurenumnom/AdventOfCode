#include <stdio.h>
#include <limits.h>

int main() {
	FILE *f = fopen("day01input.txt", "r");
	if (f == NULL) {
		printf("Can't open day1input.txt");
		return 1;
	}

	const unsigned int ARRSIZE=1024;
	unsigned int n;
	unsigned int occurences[ARRSIZE];
	for (int i=0;i<ARRSIZE; i++)
		occurences[i] = 0;

	while(fscanf(f, "%d", &n) == 1)
		occurences[n] ++;

	unsigned int topThree[3][2] = { {0,0}, {0,0}, {0,0} };
	unsigned int botThree[3][2] = { {0,INT_MAX}, {0,INT_MAX}, {0,INT_MAX} };

	for (int i=0;i<ARRSIZE;i++) {
		// topThree
		if (occurences[i] > topThree[0][1]) {
			topThree[2][0] = topThree[1][0];
			topThree[2][1] = topThree[1][1];
			topThree[1][0] = topThree[0][0];
			topThree[1][1] = topThree[0][1];
			topThree[0][0] = i;
			topThree[0][1] = occurences[i];
		} else if (occurences[i] > topThree[1][1]) {
			topThree[2][0] = topThree[1][0];
			topThree[2][1] = topThree[1][1];
			topThree[1][0] = i;
			topThree[1][1] = occurences[i];
		} else if (occurences[i] > topThree[2][1]) {
			topThree[2][0] = i;
			topThree[2][1] = occurences[i];
		}

		// botThree
		if (occurences[i]==0) continue;
		if (occurences[i] < botThree[0][1]) {
			botThree[2][0] = botThree[1][0];
			botThree[2][1] = botThree[1][1];
			botThree[1][0] = botThree[0][0];
			botThree[1][1] = botThree[0][1];
			botThree[0][0] = i;
			botThree[0][1] = occurences[i];
		} else if (occurences[i] < botThree[1][1]) {
			botThree[2][0] = botThree[1][0];
			botThree[2][1] = botThree[1][1];
			botThree[1][0] = i;
			botThree[1][1] = occurences[i];
		} else if (occurences[i] < botThree[2][1]) {
			botThree[2][0] = i;
			botThree[2][1] = occurences[i];
		}

	}

	unsigned int topTotal = topThree[0][0] * topThree[1][0] * topThree[2][0];
	unsigned int botTotal = botThree[0][0] * botThree[1][0] * botThree[2][0];
	printf("top %d %d %d\n", topThree[0][0], topThree[1][0], topThree[2][0]);
	printf("bot %d %d %d\n", botThree[0][0], botThree[1][0], botThree[2][0]);
	printf("topThree a*b*c = %d\nbotThree a*b*c = %d\n", topTotal, botTotal);

	fclose(f);
	return 0;
}
