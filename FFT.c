/*
 * ================================================================
 *  File:        FFT.c
 *  Author:      Modestino Carbone
 *  Created on:  07/09/2025
 *  Last update: 13/09/2025
 *
 *  Description:
 *      A functional 8 sample FFT
 *
 * ================================================================
 */
#include <stdio.h>
#include <string.h>
#include <math.h>
#define PI 3.14159265358979323846

// Definition of a complex number
typedef struct complex {
    float re;
    float im;
} complex_t;

// Butterfly input and output
typedef struct in_BF {
    complex_t in1;
    complex_t in2;
} in_BF_t;

// Data structure for the 8 sample vector
typedef struct {
    complex_t data[8];
} complex_block8;
// Useless but usefull stucture
typedef enum boolean {False = 0, True = 1} boolean;

/*
 *
 *      UTILITY
 *
 */
// Probably useless functions in this project but how knows...
float modulus(complex_t num){return sqrt(num.re*num.re + num.im*num.im);}
float phase(complex_t num){return atan2(num.im, num.re);}

// Product between two complex number
complex_t prod(complex_t n1, complex_t n2){
    complex_t output;
    output.re = n1.re*n2.re - n1.im*n2.im;
    output.im = n1.im*n2.re + n2.im*n1.re;
    return output;
}

// Print complex_vec16 variable
// If rapr == True   ->  output: Real    +  Immaginary
// If rapr == False  ->  output: Modulus +  Phase
void print_complex_t(complex_block8 input, boolean rapr) {
        if (rapr) {
            printf("\n");
            printf("\tREAL\t\tIMAGINARY\n"); // Real and immaginary part
            for (int i = 0; i < 8; i++) {
                printf("%2d\t%f\t%f\n", i, input.data[i].re, input.data[i].im);
            }
        } else {
            printf("\n");
            printf("\tMODULUS\t\tPHASE\n"); // Modulus and phase
            for (int i = 0; i < 8; i++) {
                printf("%2d\t%f\t%f\n", i, modulus(input.data[i]), phase(input.data[i]));
            }
        }
}

/*
 *
 *      FFT
 *
 */
// Butterfly block = 2 sample - FFT
in_BF_t butterfly(in_BF_t input, int N, int exp){
    in_BF_t output;
    complex_t W;
    W.re = cos((2*exp*PI)/N);
    W.im = -sin((2*exp*PI)/N);
    complex_t t = prod(W, input.in2);
    output.in1.re = input.in1.re + t.re;
    output.in1.im = input.in1.im + t.im;
    output.in2.re = input.in1.re - t.re;
    output.in2.im = input.in1.im - t.im;
    return output;
}

// Butterfly extended block = 8 sample - FFT
complex_block8 butterfly_8(complex_block8 in){
    
    // Why hand-routing?
    // It is crude but self-explanatory
    complex_block8 out;
    in_BF_t bf[4];
    bf[0].in1 = in.data[0];
    bf[0].in2 = in.data[4];
    bf[1].in1 = in.data[2];
    bf[1].in2 = in.data[6];
    bf[2].in1 = in.data[1];
    bf[2].in2 = in.data[5];
    bf[3].in1 = in.data[3];
    bf[3].in2 = in.data[7];
    
    //Stage 1
    in_BF_t bf1[4];
    for(int i=0; i<4; i++){
        bf1[i] = butterfly(bf[i],2,0);
    }
    
    in_BF_t bf2[4];
    bf2[0].in1 = bf1[0].in1;
    bf2[1].in1 = bf1[0].in2;
    bf2[0].in2 = bf1[1].in1;
    bf2[1].in2 = bf1[1].in2;
    bf2[2].in1 = bf1[2].in1;
    bf2[3].in1 = bf1[2].in2;
    bf2[2].in2 = bf1[3].in1;
    bf2[3].in2 = bf1[3].in2;
    
    // Stage 2
    in_BF_t bf3[4];
    for(int i=0; i<2; i++){
        bf3[i*2] = butterfly(bf[i*2],4,0);
        bf3[i*2+1] = butterfly(bf2[i*2+1],4,1);
    }
    
    in_BF_t bf4[4];
    bf4[0].in1 = bf3[0].in1;
    bf4[1].in1 = bf3[1].in1;
    bf4[0].in2 = bf3[2].in1;
    bf4[1].in2 = bf3[3].in1;
    bf4[2].in1 = bf3[0].in2;
    bf4[3].in1 = bf3[1].in2;
    bf4[2].in2 = bf3[2].in2;
    bf4[3].in2 = bf3[3].in2;

    // Stage 3
    in_BF_t bf5[4];
    for(int i=0; i<4; i++){
        bf5[i] = butterfly(bf4[i],8,i);
    }
    
    out.data[0] = bf5[0].in1;
    out.data[1] = bf5[1].in1;
    out.data[2] = bf5[2].in1;
    out.data[3] = bf5[3].in1;
    out.data[4] = bf5[0].in2;
    out.data[5] = bf5[1].in2;
    out.data[6] = bf5[2].in2;
    out.data[7] = bf5[3].in2;
    
    return out;
    
 }


// Main
int main(void){
    
    complex_block8 input;
    
    // Create a sinusoidal signal
    for (int i = 0; i < 8; i++) {
        //input.data[i].re = sin(2*PI*i/8);   // Sine example
        input.data[i].re = 1;                   // Constant value example
        input.data[i].im = 0;
    }
    
    print_complex_t(input, True);
    complex_block8 output = butterfly_8(input);
    print_complex_t(output, False);
    
}
