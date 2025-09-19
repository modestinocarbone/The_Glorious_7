/*
 * ================================================================
 *  File:        Postfix.c
 *  Author:      Modestino Carbone
 *  Created on:  31/08/2025
 *  Last update: 03/09/2025
 *
 *  Description:
 *      Implementation of RPN, Reverse Polish Notation (aka postfix notation).
 *
 *
 *  TO DO:
 *      clean a bit this mess bro...
 *
 * ================================================================
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// struct of a FILO
typedef struct node {
    float val;
    struct node *next;
} node_t;

// Useless but usefull stucture
typedef enum boolean {False = 0, True = 1} boolean;

// Equation type
typedef struct eq{
    float value;
    boolean valid;
}eq_t;

// Print FILO
void print_list(node_t *head) {
    node_t *current = head->next;
    while (current != NULL) {
        printf("%f ", current->val);
        current = current->next;
    }
    printf("\n");
}

// Push FILO
void push(node_t *head, float val) {
    node_t *new_node = malloc(sizeof(node_t));
    if (!new_node) {
        fprintf(stderr, "Errore allocazione memoria\n");
        exit(1);
    }
    new_node->val = val;
    new_node->next = head->next;
    head->next = new_node;
}

// Pop FILO
float pop(node_t *head) {
    
    if (head->next == NULL) {
        fprintf(stderr, "Stack vuoto!\n");
        return -1;
    }

    node_t *tmp = head->next;
    float val = tmp->val;
    head->next = tmp->next;
    free(tmp);
    return val;
    
}

// Reverse Polish Notation (RPN)
eq_t postfix(char*  input){

    eq_t result;
    result.value = 0;
    result.valid = True;
    int i = 0; // Buffer string index
    int k = 0; // Number of operands per operations -> MAXIMUM IS 2
    char *buff= (char *)malloc(sizeof(char));
    float res;

    node_t * head = NULL;
    head = (node_t *) malloc(sizeof(node_t));
    boolean sign = False;
    
    while(input[0] != '\0'){
        i=0;
        char *buff = NULL;
        while(input[0] != ' ' && input[0] != '\0') {
            switch(input[0]){
                case '+':
                    if (k<2){ result.valid = False; return result;}
                        res = pop(head) + pop(head);
                        push(head,res);
                        sign = False;
                        k--;
                    break;
                case '-':
                    if (input[1] == ' ' || input[1] == '\0'){ //negative number check
                        if (k<2){ result.valid = False; return result;}
                        res = -(pop(head) - pop(head));
                        push(head,res);
                        sign = False;
                        k--;
                    }
                    break;
                case '*':
                    if (k<2){ result.valid = False; return result;}
                        res = pop(head) * pop(head);
                        push(head,res);
                        sign = False;
                        k--;
                    break;
                case '/':
                    if (k<2){ result.valid = False; return result;}
                        res = 1/(pop(head) / pop(head));
                        push(head,res);
                        sign = False;
                        k--;
                    break;
                default:
                    buff = realloc(buff, sizeof(char) * (i + 2));
                    buff[i++] = input[0];
                    buff[i] = '\0';
                    sign = True;
            }
           
            input++;
        }
 
        if (sign){
            push(head, strtof(buff, NULL));
            k++;
        }
        if(input[0] == ' ') input++;
        
    }
    
    free(buff);
    result.value = pop(head);
    return result;
    
}


// Main
int main(void) {
    
    // Array of 10 RPN expressions
    char test_cases[10][50] = {
        "20 5 / 2 3 * +",      // (20/5) + (2*3) = 10
        "3 4 +",               // 3 + 4 = 7
        "5 1 2 + 4 * + 3 -",   // 5 + ((1+2)*4) -3 = 14
        "6 2 / 3 -",           // (6/2)-3 = 0
        "2 3 4 * +",           // 2 + (3*4) = 14
        "7 2 3 * -",           // 7 - (2*3) = 1
        "10 2 / 5 +",          // (10/2)+5 = 10
        "8 4 2 * +",           // 8 + (4*2) = 16
        "9 3 / 1 +"            // (9/3) + 1 = 4
    };
    
    for(int i=0; i<9; i++) {
        char expr[50];
        strcpy(expr, test_cases[i]);
        eq_t res = postfix(expr);
        if(res.valid)
            printf("Expr %d: %s = %f\n", i+1, test_cases[i], res.value);
        else
            printf("invalid expr: %s\n", test_cases[i]);
    }
    
    return 0;
    
}
