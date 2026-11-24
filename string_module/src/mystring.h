#ifndef STRING_MY_STRING_ENTER
#define STRING_MY_STRING_ENTER
/**
 * h ms_length epistreuei to megethos se xarakthres elegxontas oti to str den einai null
 * param pcStr
*/
size_t ms_length(const char *pcStr);
/**
 * h ms_copy antigrafei to 2o string(elegxontas oti den einai null) sto proto
 * kai meta epistreuei to proto string
 * param to,from
*/
char *ms_copy(char *to, const char *from);
/**
 * h ms_ncopy kanei to idio me th ms_copy alla ews ton n-osto xarakthra
 * epipleon elegxei to n na einai megalhtero tou mhdenos
 * param to,from,n
*/
char *ms_ncopy(char *to, const char *from, size_t n);
/**
 * h ms_concat enwnei to second me to first sto second epistreuontas to.
 * Episeis elegxei gia first kai second na nai diaforetika tou null
 * param second first
*/
char *ms_concat(char *second,const char *first);
/**
 * h ms_nconcat kanei to idio me th ms_concat alla ws to n-osto xarakthra
 * episeis elegxei th phgh(from) na mhn einai null kai 0<n<mhkous ths phghs
 * param to from
*/
char *ms_nconcat(char *to, const char *from, size_t n);
/**
 * h ms_compare sygkrinei to 1o me to 2o string kai epistreuei 0 an einai isa, <0 an
 * an second>first kai >0 an first>second.Elegxei episeis ta string na mhn einai null
 * (shmhosei protistos sygkrinei size meta letter)
 * param first second
*/
int ms_compare(const char *first, const char *second);
/**
 * h ms_ncompare kanei oti kanei kai h ms_compare alla ews to n-osto
 * xarakthra elegxontas ta string na mhn einai null, to n>0
 * kai n mikrotero(se xarakthres) kai twn 2 string
 * param first second n
*/
int ms_ncompare(const char *first, const char *second, size_t n);
/**
 * h ms_search psaxnei to sub-string key sto string words kai otan to vriskei
 * epistreuei pou to vrhke.Elegxei to words kai key na mhn einai null
 * param words key 
*/
char *ms_search(const char *words, const char *key);
#endif 
