#include <stdio.h>
#include <assert.h>
#include <stddef.h>
#include "mystring.h"

/*h ms_length epistreuei to megethos se xarakthres elegxontas oti to str den einai null*/
size_t ms_length(const char *str){
    const char *strE = str;
    assert(str != NULL);
    while (*strE != '\0')strE++;
    return strE - str;
}


/*h ms_copy antigrafei to 2o string(elegxontas oti den einai null) sto proto*/
/*kai meta epistreuei to proto string*/
char *ms_copy(char *to, const char *from){
    const char *start = to;
    assert(from != NULL);
    while(*from!='\0'){
        *to=*from;
        to++;
        from++;
    }
    *to = '\0';
    return (char *)start;
}


/*h ms_ncopy kanei to idio me th ms_copy alla ews ton n-osto xarakthra*/
/*epipleon elegxei to n na einai megalhtero tou mhdenos*/
char *ms_ncopy(char *to, const char *from, size_t n){
    size_t j;
    const char *start = to;
    assert(from != NULL);
    for(j=0U;j<n&&*from!='\0';j++){
        *to=*from;
        to++;
        from++;
    }
    *to = '\0';
    return (char *)start;
}


/*h ms_concat enwnei to second me to first sto second epistreuontas to.*/
/*Episeis elegxei gia first kai second na nai diaforetika tou null*/
char *ms_concat(char *second,const char *first){
    const char *start = second;
    assert(first != NULL);
    while(*second!='\0')second++;
    while(*first!='\0'){
        *second=*first;
        first++;
        second++;
    }
    *second='\0';
    return (char *)start;
}


/*h ms_nconcat kanei to idio me th ms_concat alla ws to n-osto xarakthra*/
/*episeis elegxei th phgh(from) na mhn einai null kai 0<n<mhkous ths phghs*/
char *ms_nconcat(char *to, const char *from, size_t n){
    int putEnd=1;
    size_t j;
    const char *start = to;
    assert(from != NULL);
    while(*to!='\0')to++;
    for(j=0U;j<n;j++){
        *to=*from;
        if(*from!='\0'){
            to++;
            from++;
        }else{
            putEnd=0;
            break;
        }
    }
    if(putEnd)*to = '\0';
    return (char *)start;
}


/*h ms_compare sygkrinei to 1o me to 2o string kai epistreuei 0 an einai isa, <0 an*/
/*an second>first kai >0 an first>second.Elegxei episeis ta string na mhn einai null*/
int ms_compare(const char *first, const char *second){
    const size_t length_first=ms_length(first);
    const size_t length_second=ms_length(second);
    assert(first != NULL);
    assert(second != NULL);
    if(length_first!=length_second)return (int)(length_first-length_second);
    while(*first!='\0'){
        if(*first!=*second)return (int)(*first-*second);
        first++;
        second++;
    }
    return 0;
}


/*h ms_ncompare kanei oti kanei kai h ms_compare alla ews to n-osto*/
/*xarakthra elegxontas ta string na mhn einai null, to n>0*/
/*kai n mikrotero(se xarakthres) kai twn 2 string*/
int ms_ncompare(const char *first, const char *second, size_t n){
    size_t j;
    assert(first != NULL);
    assert(second != NULL);
    for(j=0U;j<n;j++){
        if(*first!=*second)return (int)(*first-*second);
        first++;
        second++;
    }
    return 0;
}


/*h ms_search psaxnei to sub-string key sto string words kai otan to vriskei*/
/*epistreuei pou to vrhke.Elegxei to words kai key na mhn einai null*/
char *ms_search(const char *words, const char *key){
    const size_t key_length=ms_length(key);
    const char *char1 = key;
    assert(words != NULL);
    assert(key != NULL);
    while(*words!='\0'){
        if(*words==*char1){
            const char *sub_position = words;
            int equals=1;
            size_t j;
            for(j=0U;j<key_length;j++){
                if(*words!=*key)equals=0;
                words++;
                key++;
            }
            if(equals){
                return (char *)sub_position;
            }else{
                key=char1;
                words=sub_position;
            }
        }
        words++;
    }
    return NULL;
}
