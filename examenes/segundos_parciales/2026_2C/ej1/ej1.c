#include <stdio.h>
#include <assert.h>

#define LEN 6

int verificaLen(const char * s) {
    // Caso Base: string vacio o llegue al final
    if (*s == '\0') {
        return LEN; 
    }

    // Primero voy hasta el final
    int res = verificaLen(s + 1);

    // 1. Si res es negativo, hay un error, propago el error
    if (res < 0) {
        return res;
    }

    // 2. Si el caracter actual es una coma, solo es un caso valido cuando
    //    el contador (res) es cero, sino, se encontro una palabra mas corta de
    //    lo esperado y es un error
    if (*s == ',') {
        return res == 0 ? LEN : -1;
    }

    // 3. Si el actual es una letra, resto y retorno. Si el contador era cero, la
    //    anterior invocacion da error. Si no era cero, sigo en el caso feliz
    return res - 1;
}

int main() {
    assert(verificaLen("perros,gatos,arboles") != 0);
    assert(verificaLen("") != 0);
    assert(verificaLen("perros,gatito,loro") != 0); 
    assert(verificaLen("perros,gatito,camino") == 0);
    assert(verificaLen("perros,gatito,,lorito") != 0); 
    assert(verificaLen("lorito") == 0);
    assert(verificaLen(",lorito") != 0); 
    assert(verificaLen("lorito,") != 0); 
    assert(verificaLen(",") != 0);

    puts("OK!");
    return 0;
}
