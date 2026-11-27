#include <stdlib.h>
#include <string.h>
#include "collectionADT.h"

struct node {
    const char * elem;
    struct node * next;
};

struct collectionCDT {
    struct node * first;
    size_t size;
};

struct iteratorCDT {
    struct node * current;
};

static struct node * createNode(const char * elem, struct node * next) {
    struct node * newNode = malloc(sizeof(struct node));
    newNode->elem = strdup(elem);
    newNode->next = next;
    return newNode;
}

collectionADT newCollection(void) {
    return calloc(1, sizeof(struct collectionCDT));
}

void insert(collectionADT collection, const char * element) {
    collection->first = createNode(element, collection->first);
    (collection->size)++;
}

int addBefore(collectionADT collection, unsigned pos, const char * newElem) {
    // addBefore es lo mismo que addAfter del nodo anterior, pero si la posicion es
    // cero, es un insert. Ahora bien, addBefore debiera fallar cuando esta vacia la coleccion
    if (pos == 0) {
        if (isEmpty(collection)) {
            return 0;
        }
        insert(collection, newElem);
        return 1;
    }
    return addAfter(collection, pos - 1, newElem);
}

static struct node * seekNode(collectionADT collection, unsigned pos) {
    struct node * current = collection->first;
    while (pos > 0) {
        current = current->next;
        pos --;
    }
    return current;
}

int addAfter(collectionADT collection, unsigned pos, const char * newElem) {
    if (pos >= collection->size) {
        return 0;
    }
    struct node * target = seekNode(collection, pos);
    target->next = createNode(newElem, target->next);
    return 1;
}

/* Retorna distinto de cero si la colección está vacía. */ 
int isEmpty(const collectionADT collection) {
    return collection->size == 0;
}

static int belongsRecursive(struct node * list, const char * element) {
    if (list == NULL || strcmp(list->elem, element) == 0) {
        return list != NULL;
    }
    return belongsRecursive(list->next, element);
}

/* Retorna distinto de cero si el elemento pertenece a la colección. */ 
int belongs(const collectionADT collection, const char * element) {
    return belongsRecursive(collection->first, element);
}

void freeListRecursive(struct node * l) {
    if (l == NULL) {
        return;
    }
    freeListRecursive(l->next);
    free((void *) l->elem);      // Eliminar el string strdupeado
    free(l);
}

void freeCollection(collectionADT collection) {
    freeListRecursive(collection->first);
    free(collection);
}

Iterator newIterator(const collectionADT collection) {
    Iterator it = malloc(sizeof(struct iteratorCDT));
    it->current = collection->first;
    return it;
}

int hasNext(const Iterator it) {
    return it->current != NULL;
}

char * next(Iterator it) {
    // Aborta si hasNext() hubiera devuelto cero
    if (it->current == NULL) {
        exit(1);
    }

    // Sino, duplica el actual, avanza y devuelve
    char * aux = strdup(it->current->elem);
    it->current = it->current->next;
    return aux;
}

void freeIterator(Iterator it) {
    free(it);
}
