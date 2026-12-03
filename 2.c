/*
Question 2:
Connect-3 is a two-player deterministic, zero-sum, turn-based game played on a 4 x 4
vertical grid. Player 1 (MAX, symbol 'X') and Player 2 (MIN, symbol 'O') take turns dropping
their pieces into one of the 4 columns. A piece falls to the lowest available empty row in
the chosen column. The first player to align 3 of their pieces horizontally, vertically, or
diagonally wins. If all 16 cells are filled with no winner, the game is a draw.
*/
#include <stdio.h>
#include <limits.h>

#define ROWS 4
#define COLS 4
#define MAX_DEPTH 8

static void init_board(char b[ROWS][COLS]) {
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            b[r][c] = '.';
}

static void print_board(char b[ROWS][COLS]) {
    printf("\n");
    for (int r = 0; r < ROWS; r++) {
        printf("  | ");
        for (int c = 0; c < COLS; c++)
            printf("%c ", b[r][c]);
        printf("|\n");
    }
    printf("  +---------+\n    1 2 3 4\n");
}

static int drop_piece(char b[ROWS][COLS], int col, char sym) {
    if (col < 0 || col >= COLS) return -1;
    for (int r = ROWS - 1; r >= 0; r--) {
        if (b[r][col] == '.') {
            b[r][col] = sym;
            return r;
        }
    }
    return -1;
}

static void undo_piece(char b[ROWS][COLS], int row, int col) {
    b[row][col] = '.';
}

static int check_win(char b[ROWS][COLS], char sym) {
    int dr[4] = {0, 1, 1, 1};
    int dc[4] = {1, 0, 1, -1};
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (b[r][c] != sym) continue;
            for (int d = 0; d < 4; d++) {
                int r1 = r + dr[d], c1 = c + dc[d];
                int r2 = r + 2 * dr[d], c2 = c + 2 * dc[d];
                if (r2 >= 0 && r2 < ROWS && c2 >= 0 && c2 < COLS &&
                    b[r1][c1] == sym && b[r2][c2] == sym)
                    return 1;
            }
        }
    }
    return 0;
}

static int is_full(char b[ROWS][COLS]) {
    for (int c = 0; c < COLS; c++)
        if (b[0][c] == '.') return 0;
    return 1;
}

static int evaluate(char b[ROWS][COLS]) {
    int score = 0;
    int dr[4] = {0, 1, 1, 1};
    int dc[4] = {1, 0, 1, -1};
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            for (int d = 0; d < 4; d++) {
                int r2 = r + 2 * dr[d], c2 = c + 2 * dc[d];
                if (r2 < 0 || r2 >= ROWS || c2 < 0 || c2 >= COLS) continue;
                int x_cnt = 0, o_cnt = 0;
                for (int k = 0; k < 3; k++) {
                    char ch = b[r + k * dr[d]][c + k * dc[d]];
                    if (ch == 'X') x_cnt++;
                    else if (ch == 'O') o_cnt++;
                }
                if (x_cnt > 0 && o_cnt == 0) score += (x_cnt == 2) ? 10 : 2;
                else if (o_cnt > 0 && x_cnt == 0) score -= (o_cnt == 2) ? 10 : 2;
            }
        }
    }
    return score;
}

static int minimax(char b[ROWS][COLS], int depth, int is_max, int alpha, int beta) {
    if (check_win(b, 'X')) return 1000 + depth;
    if (check_win(b, 'O')) return -1000 - depth;
    if (is_full(b) || depth == 0) return evaluate(b);

    int order[COLS] = {1, 2, 0, 3};
    if (is_max) {
        int best = INT_MIN;
        for (int i = 0; i < COLS; i++) {
            int col = order[i];
            int row = drop_piece(b, col, 'X');
            if (row == -1) continue;
            int val = minimax(b, depth - 1, 0, alpha, beta);
            undo_piece(b, row, col);
            if (val > best) best = val;
            if (best > alpha) alpha = best;
            if (alpha >= beta) break;
        }
        return best;
    } else {
        int best = INT_MAX;
        for (int i = 0; i < COLS; i++) {
            int col = order[i];
            int row = drop_piece(b, col, 'O');
            if (row == -1) continue;
            int val = minimax(b, depth - 1, 1, alpha, beta);
            undo_piece(b, row, col);
            if (val < best) best = val;
            if (best < beta) beta = best;
            if (alpha >= beta) break;
        }
        return best;
    }
}

static int best_ai_move(char b[ROWS][COLS], char sym) {
    int is_max = (sym == 'X');
    int best_col = -1;
    int best_val = is_max ? INT_MIN : INT_MAX;
    int order[COLS] = {1, 2, 0, 3};

    for (int i = 0; i < COLS; i++) {
        int col = order[i];
        int row = drop_piece(b, col, sym);
        if (row == -1) continue;
        int val = minimax(b, MAX_DEPTH - 1, !is_max, INT_MIN, INT_MAX);
        undo_piece(b, row, col);
        if ((is_max && val > best_val) || (!is_max && val < best_val)) {
            best_val = val;
            best_col = col;
        }
    }
    return best_col;
}

int main(void) {
    char board[ROWS][COLS];
    init_board(board);
    int mode = 1;

    printf("=== Q2: Connect-3 (4x4 Grid, MAX='X', MIN='O') ===\n");
    printf("Select mode (1 = Human vs AI, 2 = AI vs AI): ");
    if (scanf("%d", &mode) != 1) mode = 2;

    int turn = 0; /* 0 -> Player 1 (MAX 'X'), 1 -> Player 2 (MIN 'O') */
    print_board(board);

    while (1) {
        char sym = (turn == 0) ? 'X' : 'O';
        int col = -1;

        if (mode == 1 && turn == 1) {
            printf("Player 2 ('O') - Enter column (1-4): ");
            if (scanf("%d", &col) != 1) {
                col = best_ai_move(board, sym);
                printf("(auto-selected column %d)\n", col + 1);
            } else {
                col -= 1;
            }
            if (drop_piece(board, col, sym) == -1) {
                printf("Invalid or full column. Try again.\n");
                continue;
            }
        } else {
            col = best_ai_move(board, sym);
            drop_piece(board, col, sym);
            printf("AI Player %d ('%c') drops in column %d\n", turn + 1, sym, col + 1);
        }

        print_board(board);

        if (check_win(board, sym)) {
            printf("Player %d ('%c') WINS!\n", turn + 1, sym);
            break;
        }
        if (is_full(board)) {
            printf("Game is a DRAW!\n");
            break;
        }
        turn = 1 - turn;
    }
    return 0;
}