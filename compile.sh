#!/bin/bash
rm -r build
mkdir build
gcc  -o ./build/post ./Postfix.c -Wall -W -pedantic -std=c99
gcc  -o ./build/quine ./Quine.c -Wall -W -pedantic -std=c99
gcc  -o ./build/mand ./Mand.c -Wall -W -pedantic -std=c99
gcc  -o ./build/cell ./Cell_aut.c -Wall -W -pedantic -std=c99
gcc  -o ./build/fft ./FFT.c -Wall -W -pedantic -std=c99
gcc  -o ./build/bf Brainf\*\*k.c -Wall -ledit -W -pedantic -std=c99
gcc  -o ./build/shaper Shaper.c -Wall -ledit -W -pedantic -std=c99
