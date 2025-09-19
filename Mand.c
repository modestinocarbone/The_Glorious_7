/*
 * ================================================================
 *  File:        Mand.c
 *  Author:      Modestino Carbone
 *  Created on:  08/04/2025
 *  Last update: 03/09/2025
 *
 *  Description:
 *     Just a Mandelbrot fractal implementation in ASCII art
 *
 * ================================================================
 */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>

// Define colors
#define RED   "\x1B[34m"
#define RESET "\x1B[0m"

// Number of rows and columns of the terminal
// A different version of this program can get these parameter from user input
// main (int argc,char *argv[])
int rws = 30;
int clm = 70;

// Intensity shade
char a[] = ".:-=+*U#%@";

// fill the screen with a bit of ASCII art
void fillscreen(int x, int y, int intensity){
    printf("\033[%d;%dH", y, x);
    int index = (int)(intensity / 9);
    // avoid out of borders
    if (index >= (int)sizeof(a) - 1) index = sizeof(a) - 2;
    printf(RED "%c" RESET, a[index]);
    fflush(stdout);
}

// Map in a specific range
double map(double x, double x_min, double x_max, double y_min, double y_max) {
    return y_min + ((x - x_min) * (y_max - y_min)) / (x_max - x_min);
}

// Draw mandelbrot function
void draw_mand(int intensity[clm][rws]) {
    for (int i = 0; i < clm; i++) {
        for (int j = 0; j < rws; j++) {
            fillscreen(i, j, intensity[i][j]);
        }
    }
}

// Main
int main(void) {

    // Initialize
    int intensity[clm][rws];
    
    // Clear terminal
    fflush(stdout);
    system("clear");
    fflush(stdout);
    
    // Calculate mandelbrot set point
    for (int i = 0; i < clm; i++) {
        for (int j = 0; j < rws; j++) {
            intensity[i][j] = 0;
            float x0 = map(i, 0, clm, -2.00, 0.47);
            float y0 = map(j, 0, rws, -1.12, 1.12);
            float x = 0;
            float y = 0;
            while (x * x + y * y < 4 && intensity[i][j] < 1000) {
                float temp = x * x - y * y + x0;
                y = 2 * x * y + y0;
                x = temp;
                intensity[i][j]++;
            }
        }
    }

    // Find the max value of intensity
    int tmp = 0;
    for (int i = 0; i < clm; i++) {
        for (int j = 0; j < rws; j++) {
            if (tmp < intensity[i][j]) tmp = intensity[i][j];
        }
    }

    // Map intensity in the range: [0, 254]
    for (int i = 0; i < clm; i++) {
        for (int j = 0; j < rws; j++) {
            intensity[i][j] = (int)map(intensity[i][j], 0, tmp, 0, 254);
        }
    }

    // Draw Mandelbrot
    draw_mand(intensity);
    printf("\n");
    fflush(stdout);
    return 0;
}
