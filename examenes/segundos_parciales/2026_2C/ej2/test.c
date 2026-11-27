#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "collectionADT.h"

int main(void) { 
    collectionADT c = newCollection(); 
    
    assert(isEmpty(c)); 
    assert(!belongs(c, "Freddy")); 
    assert(addBefore(c, 0, "xxx")==0); 
    assert(addAfter(c, 0, "xxx")==0); 
    
    insert(c, "Freddy"); 
    insert(c, "Roger"); 
    insert(c, "Brian"); 
    insert(c, "John"); 
    
    assert(belongs(c, "Freddy"));  // Pertenece 
    assert(!belongs(c, "FREDDY")); // No pertenece 
    assert(!isEmpty(c)); 
    
    Iterator it1 = newIterator(c); 
    Iterator it2 = newIterator(c); 
    
    char * aux = next(it1); 
    assert(strcmp(aux, "John")==0); 
    free(aux); 
    aux = next(it1); 
    assert(strcmp(aux, "Brian")==0); 
    free(aux); 
    
    aux = next(it2); 
    assert(strcmp(aux, "John")==0); 
    free(aux); 
    
    aux = next(it1); 
    assert(strcmp(aux, "Roger")==0); 
    free(aux); 
    
    freeIterator(it1); 
    freeIterator(it2); 

    char v[100]; 
    strcpy(v, "Felix"); 
    assert(addBefore(c, 0, v)==1); // Felix antes de John 
    strcpy(v, "Luna"); 
    assert(addAfter(c, 1, v)==1); // Luna entre John y Brian 

    assert(addAfter(c, 7, v)==0); // No hay tantos elementos 

    freeCollection(c); 
    puts("OK!"); 
    return 0; 
}