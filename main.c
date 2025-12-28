#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>
#include <stdlib.h>

typedef struct
{
    int x;
    int y;
} coordinates;

typedef struct
{
    coordinates coordinates;
} player;

typedef enum
{
    UP = 'w',
    DOWN = 's',
    LEFT = 'a',
    RIGHT = 'd',
    EXIT = 'e'
} Command;

// Functions
void draw_board(char board[30][30], const player *player);
void display_instructions();
bool is_player_touching_boundary(const char board[30][30], const coordinates *next_move);
bool next_move_coordinates(const player *player, const char move, coordinates *out);
void move_player(player *player, const coordinates *next_move);
void handle_invalid_move();
void handle_boundary_hit();
void handle_end_game();
int prompt_to_start_game();

int main(void)
{
    printf("Welcome to Branko's first prompt game in C language. Hope you find it interesting.\n");
    printf("By Branko Pualic-Radujko\n\n");

    // Introduction
    display_instructions();

    // Start or exit game
    if (prompt_to_start_game())
        return 0;

    // Initialize game state
    char board[30][30];
    player player;
    player.coordinates.x = 30 / 2;
    player.coordinates.y = 30 / 2;

    // Draw board
    draw_board(board, &player);

    // Game loop
    while (true)
    {
        // Clear any previous buffered characters or new lines
        getchar();
        char keyword;
        printf("Do: ");
        scanf("%c%*[^\n]", &keyword);

        keyword = tolower(keyword);

        if (keyword == EXIT)
        {
            handle_end_game();
            break;
        }

        // Validate move
        coordinates next;
        if (!next_move_coordinates(&player, keyword, &next))
        {
            handle_invalid_move();
            continue;
        }

        bool is_boundary_hit = is_player_touching_boundary(board, &next);
        if (is_boundary_hit)
        {
            handle_boundary_hit();
            continue;
        }

        move_player(&player, &next);
        draw_board(board, &player);
    }

    return 0;
}

void draw_board(char board[30][30], const player *player)
{
    system("clear");
    for (int i = 0; i < 30; i++)
    {
        for (int j = 0; j < 30; j++)
        {
            // Make boundaries
            if (i == 0 || i == 30 - 1)
            {
                printf("# ");
                board[i][j] = '#';
                continue;
            }
            if (j == 0)
            {
                printf("# ");
                board[i][j] = '#';
                continue;
            }
            else if (j == 30 - 1)
            {
                printf("# ");
                board[i][j] = '#';
                continue;
            }

            // Draw player and space
            if (i == player->coordinates.y && j == player->coordinates.x)
            {
                board[i][j] = 'p';
                printf("p ");
            }
            else
            {
                board[i][j] = ' ';
                printf("  ");
            }
        }

        printf("\n");
    }
}

void display_instructions()
{
    printf("Game rules:\n");
    printf("When prompt, you can use these keywords: w, a, s, d, e\n");
    printf("w => up\n");
    printf("a => left\n");
    printf("s => down\n");
    printf("d => right\n");
    printf("e => end the game\n");
}

bool is_player_touching_boundary(const char board[30][30], const coordinates *next_move)
{
    return board[next_move->x][next_move->y] == '#';
}

/// @return true if move is handled. false if not a valid move.
bool next_move_coordinates(const player *player, const char move, coordinates *out)
{
    *out = player->coordinates;

    switch (move)
    {
    case UP:
        out->y--;
        break;
    case DOWN:
        out->y++;
        break;
    case LEFT:
        out->x--;
        break;
    case RIGHT:
        out->x++;
        break;
    default:
        return false;
    }

    return true;
}

void move_player(player *player, const coordinates *next_move)
{
    player->coordinates.x = next_move->x;
    player->coordinates.y = next_move->y;
}

void handle_invalid_move()
{
    display_instructions();

    // Clear any previous buffered characters or new lines
    getchar();
    char c;
    printf("Enter key to continue: ");
    scanf("%c%*[^\n]", &c);
}

void handle_boundary_hit()
{
    printf("You've hit boundary of the game.\n");
}

void handle_end_game()
{
    printf("Game ended!");
}

/// @return 0 if yes, 1 if no
int prompt_to_start_game()
{
    char agree;
    while (true)
    {
        printf("Start game (y/n): ");
        scanf("%c%*[^\n]", &agree);
        agree = tolower(agree);

        if (agree == 'y')
            return 0;
        else if (agree == 'n')
            return 1;
    }
}