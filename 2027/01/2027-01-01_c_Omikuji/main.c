#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct Omikuji {
    const char *fortune;
    int probability;
};

const char *drawFortune(struct Omikuji omikuji[], int count){
    int randomValue = rand() % 100;
    int cumulativeProbability = 0;

    for (int i = 0; i < count; i++) {
        cumulativeProbability += omikuji[i].probability;
        if (randomValue < cumulativeProbability) {
            return omikuji[i].fortune;
        }

    }

    return omikuji[count - 1].fortune;
}

int main(void){
    struct Omikuji omikuji[] = {
        {"大吉", 20},
        {"吉", 30},
        {"中吉", 30},
        {"小吉", 15},
        {"凶", 5}
    };

    srand((unsigned int)time(NULL));

    printf("Happy New Year 2027!\n");
    printf("Your fortune: %s\n", drawFortune(omikuji, 5));

    return 0;
}
