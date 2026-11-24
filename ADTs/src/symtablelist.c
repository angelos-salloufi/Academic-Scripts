#include "symtable.h"

/*h lista doulevei me antikeimena symatable nodes to ena meta to allo*/

struct Bindings { 
    char *key;
    void *value;
    struct Bindings *next;
};

struct SymTable{
	struct Bindings* head;
	unsigned int size;
};

/*epistrefei ena adeio node pou o xrhsteis tha valei ta keys kai 
values alla kai tha ta enosei metaxy tous*/

SymTable_T SymTable_new(void){
    SymTable_T node=malloc(sizeof(struct SymTable));
    node->head=NULL;
    node->size=0;
    return node;
}

/*kanei free olh th lista*/

void SymTable_free(SymTable_T oSymTable){
    struct Bindings* tmp;
    while(oSymTable->head!=NULL){
        tmp=oSymTable->head;
        oSymTable->head=oSymTable->head->next;
	free(tmp->key);
        free(tmp);
    }
    free(oSymTable);
}

/*epistrefei to megethos ths listas elegxontas oti yparxei table*/

unsigned int SymTable_getLength(SymTable_T oSymTable){
	assert(oSymTable!=NULL);
	return oSymTable->size;
}

/*an den yparxei to binding to vazei sth lista mazi me value 
epistrefontas 1 allios epistrefei 0 xoris na kenei tipota.Elegxei
oti yparxoun table kai binding*/

int SymTable_put(SymTable_T oSymTable, const char *pcKey, const void *pvValue) {
    struct Bindings*new;
    assert(oSymTable!=NULL);
    assert(pcKey!=NULL);
    if(SymTable_contains(oSymTable,pcKey))return 0;
    new=malloc(sizeof(struct Bindings));
    new->next=oSymTable->head;
    oSymTable->head=new;
    new->key=malloc(strlen(pcKey) + 1);
    new->key=strcpy(oSymTable->head->key, pcKey);
    new->value=(void *)pvValue;
    oSymTable->size++;
    return 1;
}

/*aferei to komvo me to dosmeno binding epistrefontas 1 allios 
epistrefei 0 xwris na kanei tipota.Elegxei oti yparxei table kai binding*/

int SymTable_remove(SymTable_T oSymTable, const char *pcKey){
    int exist=0;
    struct Bindings*prev;
    struct Bindings*curr;
    assert(oSymTable!=NULL);
    assert(pcKey!=NULL);
    curr=oSymTable->head;
    prev=curr;
    if(strcmp(curr->key,pcKey)==0){
	    oSymTable->head=curr->next;
	    free(curr->key);
	    free(curr);
	    oSymTable->size--;
	    return 1;
    }
    while(curr!=NULL){
        if(strcmp(curr->key,pcKey)==0){
            exist=1;
            prev->next=curr->next;
	    free(curr->key);
            free(curr);
            break;
        }
        prev=curr;
        curr=curr->next;
    }
    oSymTable->size--;
    return exist;
}

/*psaxnei an yparxei komvos me to dosmeno binding kai epistrefei 1
an ton vrei,0 an oxi kai elegxei oti yparxoun table kai binding*/

int SymTable_contains(SymTable_T oSymTable, const char *pcKey){
    struct Bindings*curr;
    assert(oSymTable!=NULL);
    assert(pcKey!=NULL);
    curr=oSymTable->head;
    while(curr!=NULL){
        if(strcmp(curr->key,pcKey)==0)return 1;
        curr=curr->next;
    }
    return 0;
}

/*psaxnei to dosmeno binding kai an to vrei epistrefei to value tou,
an oxi epistredei null.Elegxei oti yparxoun table kai binding*/

void *SymTable_get(SymTable_T oSymTable, const char *pcKey){
    struct Bindings*curr;
    assert(oSymTable!=NULL);
    assert(pcKey!=NULL);
    curr=oSymTable->head;
    while(curr!=NULL){
        if(strcmp(curr->key,pcKey)==0)return curr->value;
        curr=curr->next;
    }
    return NULL;
}

/*efarmozei mia synarthsh *pfapply se kathe binding elegxontas oti
table kai pfapply yparxoun*/

void SymTable_map(SymTable_T oSymTable, void (*pfApply)(const char *pcKey, void *pvValue, void *pvExtra),const void *pvExtra){
    struct Bindings*curr;
    assert(oSymTable!=NULL);   
    assert(pfApply!=NULL);
    curr=oSymTable->head;
    while(curr!=NULL){
        (*pfApply)(curr->key,curr->value,(void *)pvExtra);
        curr=curr->next;
    }
} 

/*apla elegxei an oi parametroi den einai null kai printarei ena mhnhma*/

void* pfApply(const char *pcKey, void *pvValue, void *pvExtra){
    if(pcKey!=NULL&&pvValue!=NULL&&pvExtra!=NULL)printf("\npfApply Valid\n");
    return 0;
}
