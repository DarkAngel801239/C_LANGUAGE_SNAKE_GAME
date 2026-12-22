
#include <stdio.h>

struct Player {
    int number;
    int score;
};

int main(void)
{
    struct Player players[3] = {
        {1, 10},
        {2, 25},
        {3, 15}
    };

    // Sort players by score (highest first)
    for (int i = 0; i < 3 - 1; i++) {
        for (int j = i + 1; j < 3; j++) {
            if (players[i].score < players[j].score) {
                struct Player temp = players[i];
                players[i] = players[j];
                players[j] = temp;
            }
        }
    }

    // Display leaderboard
    printf("\n--- LEADERBOARD ---\n");

    for (int i = 0; i < 3; i++) {
        printf("%d. Player %d - %d points\n",
               i + 1,
               players[i].number,
               players[i].score);
    }

    return 0;
}
