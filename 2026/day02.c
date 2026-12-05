// waypoints Red, Orange, Yellow, Green, Blue, Violet
// roygbv
#include <stdio.h>
int main() {
    unsigned int dist = 0;
    const unsigned char loop[6] = {'r','o','y','g','b','v'};

    FILE *f = fopen("day02input.txt", "r");
    if (f == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    // part1
    int current=0;
    int c;
    while ((c=fgetc(f)) != EOF) {
        if (c=='\n') continue;
        do {
            dist++;
            current++;
            if (current>=6) current=0;
        } while (loop[current] != c);
    }

    printf("part1: %d\n", dist);
    fclose(f);
    return 0;
}
