#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main(void)
{
    char from[16], to[16], choice[16];
    const char *names[] = {"King", "Queen", "Rook", "Bishop", "Knight"};

    puts("1 - King, 2 - Queen, 3 - Rook, 4 - Bishop, 5 - Knight");
    puts("Enter two squares and a piece number (example: e2 e4 5):");

    if (scanf("%15s %15s %15s", from, to, choice) != 3 ||
        strlen(from) != 2 || strlen(to) != 2 ||
        strlen(choice) != 1 || choice[0] < '1' || choice[0] > '5') {
        puts("Invalid input.");
        return 1;
    }

    from[0] = (char)tolower((unsigned char)from[0]);
    to[0] = (char)tolower((unsigned char)to[0]);

    if (from[0] < 'a' || from[0] > 'h' || from[1] < '1' || from[1] > '8' ||
        to[0] < 'a' || to[0] > 'h' || to[1] < '1' || to[1] > '8' ||
        strcmp(from, to) == 0) {
        puts("Enter two different squares from a1 to h8.");
        return 1;
    }

    int dx = abs(to[0] - from[0]);
    int dy = abs(to[1] - from[1]);
    int straight = (dx == 0 || dy == 0);
    int diagonal = (dx == dy);

    int can_move[] = {
        dx <= 1 && dy <= 1,                          // King
        straight || diagonal,                      // Queen
        straight,                                  // Rook
        diagonal,                                  // Bishop
        (dx == 1 && dy == 2) || (dx == 2 && dy == 1)  // Knight
    };

    int piece = choice[0] - '1';

    if (can_move[piece]) {
        printf("Yes. %s can move from %s to %s.\n", names[piece], from, to);
    } else {
        printf("No. %s cannot move from %s to %s.\n", names[piece], from, to);

        int found = 0;
        for (int i = 0; i < 5; i++) {
            if (i != piece && can_move[i]) {
                printf("%s%s", found ? ", " : "Other pieces: ", names[i]);
                found = 1;
            }
        }

        if (found) {
            putchar('\n');
        } else {
            puts("No other piece can make this move.");
        }
    }

    return 0;
}