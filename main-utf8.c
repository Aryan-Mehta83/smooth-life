#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100

//char level[] = " .-=coaA@#";
char *level[] = { " ", "░", "▒", "▓", "█" };
#define LEVEL_COUNT (sizeof(level)/sizeof(level[0]))

float grid[HEIGHT][WIDTH] = {0}; //this is float as "life" is continuous btw 0 and 1 (smooooooooth)
float grid_diff[HEIGHT][WIDTH] = {0}; 
float ra = 9; //outer dia
float alpha = 0.028; //[?] alph is the abruptness of the change of the sigmod [this is alph n according to the paper]
float alpha_n = 0.028;
float alpha_m = 0.147;
float b1 = 0.278;
float b2 = 0.365;
float d1 = 0.267;
float d2 = 0.445;
float dt = 0.05f;


void clear_screen(void) {
    printf("\033[H\033[J");
}


float rand_float (){
    return (float)rand()/(float)RAND_MAX;
}

int emod(int a, int b){
    return ((a%b) + b) % b;
}

void clamp(float *x, float l, float h){
    if(*x < l) *x = l;
    if(*x > h) *x = h;
}

float sigma1(float x, float a)
{
    return 1.0f/(1.0f + expf(-(x - a)*4/alpha));
}

float sigma2(float x, float a, float b)
{
    return sigma1(x, a)*(1 - sigma1(x, b));
}

float sigma_m(float x, float y, float m)
{
    return x*(1 - sigma1(m, 0.5f)) + y*sigma1(m, 0.5f);
}

float s(float n, float m)
{
    return sigma2(n, sigma_m(b1, d1, m), sigma_m(b2, d2, m));
}

void compute_grid_diff(void)
{
    for (int cy = 0; cy < HEIGHT; ++cy) {
        for (int cx = 0; cx < WIDTH; ++cx) {
            float m = 0, M = 0;
            float n = 0, N = 0;
            float ri = ra/3;

            for (int dy = -(ra - 1); dy <= (ra - 1); ++dy) {
                for (int dx = -(ra - 1); dx <= (ra - 1); ++dx) {
                    int x = emod(cx + dx, WIDTH);
                    int y = emod(cy + dy, HEIGHT);
                    if (dx*dx + dy*dy <= ri*ri) {
                        m += grid[y][x];
                        M += 1;
                    } else if (dx*dx + dy*dy <= ra*ra) {
                        n += grid[y][x];
                        N += 1;
                    }
                }
            }
            m /= M;
            n /= N;
            float q = s(n, m);
            grid_diff[cy][cx] = 2*q - 1; //change the range from [0,1] to [-1,1] using formulla [s(n,m) = 2s(n,m) - 1]
        }
    }
}

void init_grid(void){
    size_t w = WIDTH/3;
    size_t h = HEIGHT/3;
    for (size_t dy = 0; dy < h; ++dy) {
        for (size_t dx = 0; dx < w; ++dx) {
            size_t x = dx + WIDTH/2 - w/2;
            size_t y = dy + HEIGHT/2 - h/2;
            grid[y][x] = rand_float();
        }
    }
}

void display_grid(float grid[HEIGHT][WIDTH]){
    for(int i = 0; i < HEIGHT; i++){
        for(int j = 0; j < WIDTH; j++){
            char *c = level[(int)(grid[i][j] * (LEVEL_COUNT - 1))];
            printf("%s", c); 
            printf("%s", c);
        }
        printf("\n");
    }
}

int main(void){

    srand(time(0));
    init_grid();

    display_grid(grid);

    for(; ;){
        clear_screen();
        compute_grid_diff();
        for(int i = 0; i < HEIGHT; i++){
            for(int j = 0; j < WIDTH; j++){
                grid[i][j] += dt*grid_diff[i][j];
                clamp(&grid[i][j], 0, 1);
            }
        }
        display_grid(grid);
        //struct timespec ts = {0, 100000000}; // 100 ms
        //nanosleep(&ts, NULL);
    }
    return 0;

}

