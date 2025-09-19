/*
 * ================================================================
 *  File:        Cell_aut.c
 *  Author:      Modestino Carbone
 *  Created on:  04/09/2025
 *  Last update: 04/09/2025
 *
 *  Description:
 *      A cellular automata.
 *
 * ================================================================
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// definition
#define COLS 60
#define ROWS 30

// rule 30, i love rule 30
int rule[8] = {0, 1, 1, 1, 1, 0, 0, 0};

// The function that prints the new automata line
void print_line(int line[COLS]){
    
    for(int i = 0; i<COLS; i++){
        // balck = '#'
        if(line[i]==1)printf("#");
        // white = ' '
        if(line[i]==0)printf(" ");
    }
    printf("\n");
    
}

// Main
int main(void) {
    
    int line[COLS] = {0};
    line[(int)COLS/2] = 1;
    int line2[COLS] = {0};
    // Loop of the rows
    for (int j=0; j<ROWS; j++){
        // Print the new line of the automata
        print_line(line);
        for(int i = 1; i<COLS-1; i++){
            // computation of the new line
            line2[i] = rule[line[i-1]*4+line[i]*2+line[i+1]];
        }
        for(int i = 1; i<COLS-1; i++){
            // copy back the line
            line[i] = line2[i];
        }
    }
    
}
