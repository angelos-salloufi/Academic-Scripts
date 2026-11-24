#include "symtable.h"

int main(){
    char v1='a';int v2=2;
    SymTable_T a=SymTable_new();
    SymTable_put(a,"aa",&v1);
    SymTable_contains(a,"aa");
    SymTable_getLength(a);
    SymTable_get(a,"aa");
    SymTable_put(a,"bb",&v2);
    SymTable_map(a,pfApply("aa",&v1,&v2),&v2);
    SymTable_remove(a,"bb");
    SymTable_free(a);
    printf("DONE");
    return 0;
}
