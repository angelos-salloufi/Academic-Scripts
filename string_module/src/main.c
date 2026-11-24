#include <stdio.h>
#include "mystring.h"

/*h main elegxei an trexoun swsta h synarthseis*/
int main(){
    char str1[50]="hello";
    char str2[50];
    char str3[50];
    size_t len=ms_length(str1);/*5 char*/
    printf("%d",(int)len);
    ms_copy(str2,str1);/*str2=hello*/
    printf("\ncopy= %s",str2);
    ms_ncopy(str3,str1,2);/*str3=he*/
    printf("\ncopyn= %s",str3);
    printf("\nconcat= %s",ms_concat(str3,str1));/*hehello*/
    printf("\nnconcat= %s",ms_nconcat(str3,str1,3));/*str3=hehellohel*/
    printf("\ncompare:\n%d %d %d\n",ms_compare("he",str1),ms_compare(str1,str1),ms_compare(str1,"z"));/*str1=hello,d<0,d=0,d>0*/
    printf("ncompare:\n %d %d",ms_ncompare("helloz",str1,6),ms_ncompare("he",str2,1));/*d>0,d=0*/
    printf("\nsearch res= %s",ms_search(str1,"llo"));/*llo+*/
    printf("\nDONE");
    return 0;
}
