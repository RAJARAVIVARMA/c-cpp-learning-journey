#include <stdio.h>
#include <ctype.h>

#define SIZE 6
#define TARGET_BATTERIES 3
#define MAX_MOVES 26

typedef struct 
{
    int row;
    int col;
    int moves_left;
    int batteries;
} Rover;

void draw_map(char map[SIZE][SIZE + 1], Rover rover) {
    printf("\n=== ROVER BATTERY QUEST ===\n");

    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            char symbol =
                (row == rover.row && col == rover.col)
                ? 'R' : map[row][col];

            printf("%c ", symbol);
        }
        putchar('\n');
    }

    printf("Batteries: %d/%d | Moves left: %d\n",
           rover.batteries, TARGET_BATTERIES,
           rover.moves_left);
}

int main(void) {
    char map[SIZE][SIZE + 1] = {
        ".....B",
        ".##...",
        "...#..",
        ".#..B.",
        "....#.",
        ".....B"
    };

    Rover rover = {0, 0, MAX_MOVES, 0};
    char input[32];

    puts("Collect all three batteries!");
    puts("R = rover, B = battery, # = wall");
    puts("W/A/S/D to move, Q to quit.");

    while (rover.moves_left > 0 &&
           rover.batteries < TARGET_BATTERIES) {

        draw_map(map, rover);
        printf("Your move: ");

        if (fgets(input, sizeof input, stdin) == NULL) {
            puts("\nInput ended. Goodbye!");
            return 0;
        }

        char command =
            (char)tolower((unsigned char)input[0]);

        int new_row = rover.row;
        int new_col = rover.col;

        switch (command) {
            case 'w': new_row--; break;
            case 's': new_row++; break;
            case 'a': new_col--; break;
            case 'd': new_col++; break;
            case 'q':
                puts("Mission abandoned.");
                return 0;
            default:
                puts("Use W, A, S, D or Q.");
                continue;
        }

        if (new_row < 0 || new_row >= SIZE ||
            new_col < 0 || new_col >= SIZE) {
            puts("You cannot leave the map!");
            continue;
        }

        if (map[new_row][new_col] == '#') {
            puts("Wall ahead!");
            continue;
        }

        rover.row = new_row;
        rover.col = new_col;
        rover.moves_left--;

        if (map[new_row][new_col] == 'B') {
            rover.batteries++;
            map[new_row][new_col] = '.';
            puts("Battery collected!");
        }
    }

    draw_map(map, rover);

    if (rover.batteries == TARGET_BATTERIES) {
        puts("MISSION COMPLETE!");
    } else {
        puts("Out of moves. Mission failed!");
    }

    return 0;
}
