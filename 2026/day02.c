// waypoints Red, Orange, Yellow, Green, Blue, Violet
// roygbv
#include <stdio.h>
int main() {
    unsigned int dist = 0;
    const unsigned char loop[6] = {'r','o','y','g','b','v'};
    unsigned int occurences[6] = {0,0,0,0,0,0};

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

        //add to counter
        for (int i=0;i<6;i++) {
            if (c == loop[i]) {
                occurences[i]++;
                break;
            }
        }

        //distance
        do {
            dist++;
            current++;
            if (current>=6) current=0;
        } while (loop[current] != c);
    }

    //part2
    unsigned int longDist = occurences[0]*6;
    for (int i=5;i>0;i--) {
        if (occurences[i]==0) {
            longDist--;
            continue;
        }
        longDist += 5;
        longDist += (occurences[i]-1)*6;
    }

    printf("part1: %d\npart2: %d\n", dist, longDist);
    fclose(f);
    return 0;
}
