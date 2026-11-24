#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void mapg(int input){      /*αντιστοιχει καθε ελληνικο με αγγλικο*/
    if (input == 0xC1) {   /*εκτως των διφθογκων*/
        putchar('A');
    } else if (input == 0xC2) {
        putchar('V');
    } else if (input == 0xC3) {
        putchar('G');
    } else if (input == 0xC4) {
        putchar('D');
    } else if (input == 0xC5) {
        putchar('E');
    } else if (input == 0xC6) {
        putchar('Z');
    } else if (input == 0xC7) {
        putchar('H');
    } else if (input == 0xC8) {
        putchar('8');
    } else if (input == 0xC9) {
        putchar('I');
    } else if (input == 0xCA) {
        putchar('K');
    } else if (input == 0xCB) {
        putchar('L');
    } else if (input == 0xCC) {
        putchar('M');
    } else if (input == 0xCD) {
        putchar('N');
    } else if (input == 0xCE) {
        putchar('K');
        putchar('S');
    } else if (input == 0xCF) {
        putchar('O');
    } else if (input == 0xD0) {
        putchar('P');
    } else if (input == 0xD1) {
        putchar('R');
    } else if (input == 0xD3) {
        putchar('S');
    } else if (input == 0xD4) {
        putchar('T');
    } else if (input == 0xD5) {
        putchar('Y');
    } else if (input == 0xD6) {
        putchar('F');
    } else if (input == 0xD7) {
        putchar('X');
    } else if (input == 0xD8) {
        putchar('P');
        putchar('S');
    } else if (input == 0xD9) {
        putchar('W');
    } else if (input == 0xB6) {
        putchar('\'');
        putchar('A');
    } else if (input == 0xB8) {
        putchar('\'');
        putchar('E');
    } else if (input == 0xB9) {
        putchar('\'');
        putchar('H');
    } else if (input == 0xBA) {
        putchar('\'');
        putchar('I');
    } else if (input == 0xBC) {
        putchar('\'');
        putchar('O');
    } else if (input == 0xBF) {
        putchar('\'');
        putchar('W');
    } else if (input == 0xBE) {
        putchar('\'');
        putchar('Y');
    } else if (input == 0xDC) {
        putchar('a');
        putchar('\'');
    } else if (input == 0xDD) {
        putchar('e');
        putchar('\'');
    } else if (input == 0xDE) {
        putchar('h');
        putchar('\'');
    } else if (input == 0xDF) {
        putchar('i');
        putchar('\'');
    } else if (input == 0xFC) {
        putchar('o');
        putchar('\'');
    } else if (input == 0xFE) {
        putchar('w');
        putchar('\'');
    } else if (input == 0xFD) {
        putchar('y');
        putchar('\'');
    } else if (input == 0xFA) {
        putchar('i');
        putchar('"');
    } else if (input == 0xDA) {
        putchar('I');
        putchar('"');
    } else if (input == 0xC0) {
        putchar('i');
        putchar('"');
        putchar(162);
    } else if (input == 0xFB) {
        putchar('y');
        putchar('"');
    } else if (input == 0xDB) {
        putchar('Y');
        putchar('"');
    } else if (input == 0xE0) {
        putchar('y');
        putchar('"');
        putchar(162);
    } else if (input == 0xE1) {
        putchar('a');
    } else if (input == 0xE2) {
        putchar('v');
    } else if (input == 0xE3) {
        putchar('g');
    } else if (input == 0xE4) {
        putchar('d');
    } else if (input == 0xE5) {
        putchar('e');
    } else if (input == 0xE6) {
        putchar('z');
    } else if (input == 0xE7) {
        putchar('a');
    } else if (input == 0xE8) {
        putchar('8');
    } else if (input == 0xE9) {
        putchar('i');
    } else if (input == 0xEA) {
        putchar('k');
    } else if (input == 0xEB) {
        putchar('l');
    } else if (input == 0xEC) {
        putchar('m');
    } else if (input == 0xED) {
        putchar('n');
    } else if (input == 0xEE) {
        putchar('k');
        putchar('s');
    } else if (input == 0xEF) {
        putchar('o');
    } else if (input == 0xF0) {
        putchar('p');
    } else if (input == 0xF1) {
        putchar('r');
    } else if (input == 0xF2) {
        putchar('s');
    } else if (input == 0xF3) {
        putchar('s');
    } else if (input == 0xF4) {
        putchar('t');
    } else if (input == 0xF5) {
        putchar('y');
    } else if (input == 0xF6) {
        putchar('f');
    } else if (input == 0xF7) {
        putchar('x');
    } else if (input == 0xF8) {
        putchar('p');
        putchar('s');
    } else if (input == 0xF9) {
        putchar('w');
    } else {
        putchar(input);    /*για καθε αλλο συμβολο(που δε μεταφραζεται)*/
    }                      /*αστο οπως ειναι*/
}

int main(){
    int curr=getchar();
    while(curr!=EOF){   /*read file until the end*/
        if(curr==0xCC){ /*Μ+*/  /*Η if φτιαχνει τους διφθογκους και οι*/
            curr=getchar();    /*περιπτωσεις ειναι γραμμενες απο διπλα*/
            if(curr==0xD0){ /*Π*/     
                putchar('B');
            }else if(curr==0xF0){ /*π*/
                putchar('B');
            }else{
                putchar('M');
                mapg(curr);
            }
        }else if(curr==0xEC){  /*μ+*/
            curr=getchar();
            if(curr==0xD0){  /*Π*/
                putchar('b');
            }else if(curr==0xF0){  /*π*/
                putchar('b');
            }else{
                putchar('m');
                mapg(curr);
            }
        }else if(curr==0xCD){   /*N+*/
            curr=getchar();
            if(curr==0xD4){   /*T*/
                putchar('D');
            }else if(curr==0xF4){   /*τ*/
                putchar('D');
            }else{
                putchar('N');
                mapg(curr);
            }
        }else if(curr==0xED){  /*ν+*/
            curr=getchar();
            if(curr==0xD4){   /*T*/
                putchar('d');
            }else if(curr==0xF4){  /*τ*/
                putchar('d');
            }else{
                putchar('n');
                mapg(curr);
            }
        }else{
            mapg(curr);
        }
        curr=getchar();
    }
    return 0;  /*return 0 on success*/
}

