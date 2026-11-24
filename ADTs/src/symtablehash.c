#include "symtable.h"

#define HASH_MULTIPLIER 65599

/*to hashtable exei ena antikeimeno symtable pou exei ton arithmo 
steixeion kai to table,opou to table array apo hashnodes*/

struct hashnodes{
    char *key;
	void *value;
    struct hashnodes *next;
};

struct SymTable{
    struct hashnodes*table[509];
    unsigned int numElem;
};

/*epistrefei to index tou pinaka analoga to binding*/

static unsigned int SymTable_hash(const char *pcKey){
	unsigned int h=0;
    unsigned char *p;
    for(p=(unsigned char*) pcKey;*p != '\0'; p++)
    h = HASH_MULTIPLIER * h + *p;
    return h % 509;
}

/*ftiaxnei ena kenourio table kanontas tis aparetites arxikopoihseis*/

SymTable_T SymTable_new(void){
    int i;
    SymTable_T hn=malloc(sizeof(struct SymTable));
    hn->numElem=0;
    for(i=0;i<509;i++)hn->table[i]=NULL;
    return hn;
}

/*apodesmevei th mnhmh pou kaname allocate gia to hashtable*/

void SymTable_free(SymTable_T oSymTable){
    int i;
    if(oSymTable==NULL)return;
    for(i=0;i<509;i++){
        struct hashnodes *curr = oSymTable->table[i];
        while (curr != NULL) {
            struct hashnodes *prev = curr;
            curr=curr->next;
            free(prev->key);
            free(prev);
        }
    }
    free(oSymTable->table);
}

/*epistrefei ton arithmo ton bindings tou table elegxontas oti yparxei table*/

unsigned int SymTable_getLength(SymTable_T oSymTable){
    assert(oSymTable!=NULL);
    return oSymTable->numElem;
}

/*vazei to binding me to value tou sto hashtable epistrefontas 1 an den
yparxei hdh,an yparxei omos epistrefei 0 xoris na kanei tipota.
Episeis elegxei oti yparxoun ta table,binding*/

int SymTable_put(SymTable_T oSymTable, const char *pcKey, const void *pvValue){
    unsigned int hashValue=SymTable_hash(pcKey);
    struct hashnodes *curr = oSymTable->table[hashValue];
    struct hashnodes *fnew=malloc(sizeof(struct hashnodes));
    assert(oSymTable!=NULL);
    assert(pcKey!=NULL);
    if(SymTable_contains(oSymTable,pcKey))return 0;
    fnew->next=curr;
    oSymTable->table[hashValue]=fnew;
    fnew->key=malloc(sizeof(char*));
    strcpy(fnew->key,pcKey);
    fnew->value=(void *)pvValue;
    oSymTable->numElem++;
    return 1;
}

/*an yparxei to dosmeno binding to aferei epistrefontas 1 allios
epistrefei 0 xoris na kanei tipota.Elegxei oti yparxoun ta table,binding*/

int SymTable_remove(SymTable_T oSymTable, const char *pcKey){
    int i;
    assert(oSymTable!=NULL);
    assert(pcKey!=NULL);
    for(i=0;i<509;i++){
        struct hashnodes *curr = oSymTable->table[i];
        struct hashnodes *prev;
        if(oSymTable->table[i]!=NULL){
            if(strcmp(curr->key,pcKey)==0){
                prev=curr->next;
                free(curr);
                oSymTable->table[i]=prev;
                return 1;
            }else{
                while(curr!=NULL){
                    if(strcmp(curr->key,pcKey)==0){
                        prev->next=curr->next;
                        free(curr);
                        return 1;
                    }
                    prev=curr;
                    curr=curr->next;
                }
            } 
        }
    }
    return 0;
}

/*an yparxei to dosmeno binding epistrefei 1 allios 0.
Epipleon elegxei oti yparxoun ta table,binding*/

int SymTable_contains(SymTable_T oSymTable, const char *pcKey){
    int i;
    assert(oSymTable!=NULL);
    assert(pcKey!=NULL);
    for(i=0;i<509;i++){
        struct hashnodes *curr = oSymTable->table[i];
        while(curr!=NULL){
            if(strcmp(curr->key,pcKey)==0)return 1;
            curr=curr->next;
        }
    }
    return 0;
}

/*psaxnei kai epistrefei to value tou dosmenou binding,
allios null.Elegxei oti yparxoun ta table,binding*/

void *SymTable_get(SymTable_T oSymTable, const char *pcKey){
    int i;
    assert(oSymTable!=NULL);
    assert(pcKey!=NULL);
    for(i=0;i<509;i++){
        struct hashnodes *curr = oSymTable->table[i];
        while(curr!=NULL){
            if(strcmp(curr->key,pcKey)==0){
                return curr->value;
            }
            curr=curr->next;
        }
    }
    return NULL;
}

/*efarmozei thn *pfapply se kathe binding,elegxei oti yparxoun 
table kai pfapply*/

void SymTable_map(SymTable_T oSymTable, void (*pfApply)(const char *pcKey, void *pvValue, void *pvExtra),const void *pvExtra){
    int i;
    assert(oSymTable!=NULL);   
    assert(pfApply!=NULL);
    for(i = 0; i < 509; i++){
        struct hashnodes *curr = oSymTable->table[i];
        while(curr!=NULL){
            (*pfApply)((char*)(curr->key), (void*)(curr->value), (void *)pvExtra);
            curr=curr->next;
        }
    }
} 

/*apla elegxei an oi parametroi den einai null kai printarei ena mhnhma*/

void *pfApply(const char *pcKey, void *pvValue, void *pvExtra){
    if(pcKey!=NULL&&pvValue!=NULL&&pvExtra!=NULL)printf("\npfApply Valid\n");
    return 0;
}
