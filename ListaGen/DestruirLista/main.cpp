#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TADs/TADLisGen.h"



int main (void) {
    ListaGen *L;
    L = NULL;
    L = Cons(CriaT("unico"), NULL);
    exibirListaGen(L);
    return 0;
}