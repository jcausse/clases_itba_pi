#ifndef COLLECTIONADT_H_ 
#define COLLECTIONADT_H_

typedef struct collectionCDT * collectionADT; 

typedef struct iteratorCDT * Iterator; 

/* Crea una nueva colección */ 
collectionADT newCollection(void); 

/* Inserta un elemento al principio. Se permiten elementos repetidos. */ 
void insert(collectionADT collection, const char * element); 

/*  Inserta newElem antes del elemento que está en la posición pos 
    (el primero está en la posición cero).  
    Si no hay elemento en la posición pos no lo inserta. 
    Retorna 1 si lo agregó, 0 en caso contrario. */ 
int addBefore(collectionADT collection, unsigned pos, const char * newElem); 

/*  Inserta newElem después del elemento que está en la posición pos  
    (el primero está en la posición cero).  
    Si no hay elemento en la posición pos no lo inserta. 
    Retorna 1 si lo agregó, 0 en caso contrario. */ 
int addAfter(collectionADT collection, unsigned pos, const char * newElem); 

/* Retorna distinto de cero si la colección está vacía. */ 
int isEmpty(const collectionADT collection); 

/* Retorna distinto de cero si el elemento pertenece a la colección. */ 
int belongs(const collectionADT collection, const char * element); 

/* Libera todos los recursos asociados a la colección. */ 
void freeCollection(collectionADT collection); 

/* Crea un nuevo iterador independiente, ubicado al comienzo de la colección. */ 
Iterator newIterator(const collectionADT collection); 

/* Retorna distinto de cero si quedan elementos por recorrer. */ 
int hasNext(const Iterator it); 

/* Retorna una copia del siguiente elemento del recorrido. 
   Si no hay siguiente, aborta */ 
char * next(Iterator it); 

/* Libera los recursos asociados al iterador. */ 
void freeIterator(Iterator it); 

#endif
