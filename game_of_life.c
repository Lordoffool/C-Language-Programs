#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define GENERATIONS 100

typedef struct {
    int grid[HEIGHT][WIDTH];
    int next_grid[HEIGHT][WIDTH];
} Universe;

int count_neighbors(Universe *u, int row, int col) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            int nr = (row + i + HEIGHT) % HEIGHT;
            int nc = (col + j + WIDTH) % WIDTH;
            count += u->grid[nr][nc];
        }
    }
    return count;
}

void update_generation(Universe *u) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(u, i, j);
            int alive = u->grid[i][j];
            
            if (alive && (neighbors == 2 || neighbors == 3)) {
                u->next_grid[i][j] = 1;
            } else if (!alive && neighbors == 3) {
                u->next_grid[i][j] = 1;
            } else {
                u->next_grid[i][j] = 0;
            }
        }
    }
    memcpy(u->grid, u->next_grid, sizeof(u->grid));
}

void display(Universe *u, int generation) {
    printf("\033[2J\033[H"); // Clear screen
    printf("Generation: %d\n", generation);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", u->grid[i][j] ? '█' : '·');
        }
        printf("\n");
    }
}

int main() {
    Universe u = {0};
    
    // Initialize with a glider pattern
    u.grid[1][2] = 1;
    u.grid[2][3] = 1;
    u.grid[3][1] = u.grid[3][2] = u.grid[3][3] = 1;
    
    for (int gen = 0; gen < GENERATIONS; gen++) {
        display(&u, gen);
        update_generation(&u);
        usleep(200000); // 200ms delay
    }
    
    return 0;
}
