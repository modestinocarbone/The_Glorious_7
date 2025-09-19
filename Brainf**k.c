/*
 * ================================================================
 *  File:        Brainf**k.c
 *  Author:      Modestino Carbone
 *  Created on:  08/09/2025
 *  Last update: 09/09/2025
 *
 *  Description:
 *      A Brainfuck interpreter.
 *      The 'p' instruction prints memory, and 'q' quits the REPL.
 *      Implemented as a simple REPL loop.
 *
 * ================================================================
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <editline/readline.h>

#define ROWS 32
#define COLUMNS 16

// Print full memory
void print_mem(char mem[ROWS*COLUMNS]){
    printf("  ");
    for(int i =0; i<COLUMNS; i++){
        printf(" %02hhX", i);
    }
    printf("\n   ");
    for(int i =0; i<COLUMNS; i++){
        printf("-- ");
    }
    printf("\n");
    for(int j =0; j<ROWS; j++){
        printf("%02hhX|", j);
        for(int i =0; i<COLUMNS; i++){
            printf("%02hhX ",mem[j * COLUMNS + i]);
        }
        printf("\n");
    }
}

// Interpreter
void interpreter(char* input_bar){
    
    // Memory
    char mem[ROWS*COLUMNS] = {0};
    // print_mem(mem); <- debugging option
    
    int pnr = 0;
    int len =  strlen(input_bar);
    
    for(int i = 0; i<len ; i++){
        // Move data pointer right
        if(input_bar[i] == '>' && pnr < ROWS*COLUMNS) pnr++;
        // Move data pointer left
        if(input_bar[i] == '<' && pnr > 0 ) pnr--;
        // Increment data value of current memory address
        if(input_bar[i] == '+') mem[pnr]++;
        // Decrement data value of current memory address
        if(input_bar[i] == '-') mem[pnr]--;
        // Print data value of current memory address in ASCII
        if(input_bar[i] == '.') printf("%c", mem[pnr]);
        // Store input character in the current memory cell
        if(input_bar[i] == ',') mem[pnr] =  getchar();
        
        // Loop instructions
        if(input_bar[i] == '['){
            if(mem[pnr] == 0){ while(input_bar[i] != ']') i++; }
        }
        if(input_bar[i] == ']'){
            if(mem[pnr] != 0){ while(input_bar[i] != '[') i--; }
        }
        if(input_bar[i] == 'p'){
            // Print data memory
            print_mem(mem);
        }
        // Flush output
        fflush(stdout);
    }
    
}

// Main
int main(void){
    
    // REPL loop
    while(1){
        
        // input bar
        char* input_bar = readline("//:");
        
        // Quit instruction
        if(strcmp(input_bar,"q")==0){
            
                // free the input bar pointer
                free(input_bar);
                return 0;
        }else{
            
            // Interpreter
            interpreter(input_bar);
        }
        
    }
    
}

/*
 
Initialized memory of a Brainf**k interpreter
 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
 
*/
