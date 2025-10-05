
struct Reg_lista {
    struct ListaGen *cabeca;
    struct ListaGen *cauda;
};

union Info_lista {
    char info[8];
    struct Reg_lista lista;
};

struct ListaGen {
    char terminal;
    union Info_lista  *no;
};
typedef struct ListaGen ListaGen;

void IniciarListaGen(ListaGen** listaGen); // Inicializar Lista Gen
ListaGen *CriaT(char *info); // Criar Atomo
char Nular(ListaGen* L); // Verificar se é Nula
char Atomo(ListaGen * L); // verificar se é uma atomo
ListaGen *Cons(struct Reg_lista *H, ListaGen *T); // Colocar o atomo ou lista


void IniciarListaGen(ListaGen **listaGen) {
    *listaGen = NULL;
}


ListaGen *CriaT(char *info) {
    ListaGen *L = (ListaGen*) malloc(sizeof(ListaGen));
    L->terminal = 0;
    strcpy(L->no->info,info);
    return L;
}
char Nula(ListaGen *L) {
    return L == NULL;
}
char Atomo(ListaGen *L) {
    return !Nula(L) && L->terminal;
}

ListaGen *Cons(struct ListaGen *H, ListaGen *T)
{
    if (Atomo(T))
    {
        printf("Cons: Segundo arqumento nao pode ser Atomo!");
        return NULL;
    }
    else
    {
        ListaGen *L = (ListaGen*)malloc(sizeof(ListaGen));
        L->terminal = 0;
        
        return L;
    }
}

void exibirListaGen(ListaGen *L) {
    if (Nula(L)) {
        printf("()");
    } else if (Atomo(L)) {
        printf("%s", L->no->info);
    } else {
        printf("(");
        exibirListaGen(L->no->lista.cabeca);
        ListaGen *cauda = L->no->lista.cauda;
        while (!Nula(cauda)) {
            printf(" ");
            exibirListaGen(cauda->no->lista.cabeca);
            cauda = cauda->no->lista.cauda;
        }
        printf(")");
    }
}





