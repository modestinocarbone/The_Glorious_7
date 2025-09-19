/*
 * ================================================================
 *  File:        Quine.c
 *  Author:      Modestino Carbone
 *  Created on:  19/08/2025
 *  Last update: 03/09/2025
 *
 *  Description:
 *     Such a classical quine example.
 *
 * ================================================================
 */
#include <stdio.h>
int main(void){
char slash[] = "\\";
char vir[] = "\"";
char nl[] = "\n";
char str[] = "/*%s * ================================================================%s *  File:        Quine.c%s *  Author:      Modestino Carbone%s *  Created on:  19/08/2025%s *  Last update: 03/09/2025%s *%s *%s *  Description:%s *     Such a classical quine example.%s *%s * ================================================================%s */%s#include <stdio.h>%sint main(void){%schar slash[] = %s%s%s%s;%schar vir[] = %s%s%s%s;%schar nl[] = %s%sn%s;%schar str[] = %s%s%s;%sprintf(str, nl, nl, nl, nl, nl, nl, nl, nl, nl, nl, nl, nl, nl, nl, nl, vir, slash, slash, vir, nl, vir, slash, vir, vir, nl, vir, slash, vir, nl, vir, str , vir, nl, nl, nl);%s}%s";
printf(str, nl, nl, nl, nl, nl, nl, nl, nl, nl, nl, nl, nl, nl, nl, nl, vir, slash, slash, vir, nl, vir, slash, vir, vir, nl, vir, slash, vir, nl, vir, str , vir, nl, nl, nl);
}
