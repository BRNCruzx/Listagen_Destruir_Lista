

struct caracter
{
    char Letra;
    struct caracter *Prox, *Ant;
};

typedef struct caracter Caracter;

struct linha
{
    int Nro;
    Caracter *InicioL;
    struct linha *Top, *Botton;
};

typedef struct linha Linha;

struct cursor
{
    Linha *Linha;
    Caracter *Caracter;
    int X, Y;
    char Insert;
};

typedef struct cursor Cursor;

struct descritor
{
    Linha *Inicio, *Fim;
};

typedef struct descritor Descritor;

void Init(Descritor *D)
{
    (*D).Inicio = NULL;
    (*D).Fim = NULL;
}

void InitCursor(Descritor D, Cursor *C)
{
    (*C).Linha = D.Inicio;
    (*C).Caracter = D.Inicio->InicioL;
    (*C).X = 0;
    (*C).Y = 2;
    (*C).Insert = 'F';
}

Caracter* InsereCaracter(Linha **L, char Carac, Cursor *Cursor)
{
    Caracter *Novo, *Aux;
    Novo = (Caracter*)malloc(sizeof(Caracter));
    Novo->Ant = NULL;
    Novo->Prox = NULL;
    Novo->Letra = Carac;
    if (Cursor!=NULL)
    {
        
    }
    else
    {
        if ((*L)->InicioL==NULL)
        {
            (*L)->InicioL = Novo;
            Aux = Novo;
        }
        else if ((*L)->InicioL->Letra=='\0')
        {
            Novo->Prox = (*L)->InicioL;
            (*L)->InicioL->Ant = Novo;
            (*L)->InicioL = Novo;
            Aux = Novo->Prox;
            (*L)->Nro++;
        }
        else
        {
            Aux = (*L)->InicioL;
            while (Aux->Prox!=NULL)
                Aux = Aux->Prox;
            Novo->Prox = Aux;
            Novo->Ant = Aux->Ant;
            Aux->Ant->Prox = Novo;
            Aux->Ant = Novo;
            if (Carac!=21)
                (*L)->Nro++;
        }
    }
    return Aux;
}

void InsereLinhaVazia(Descritor *D, Cursor *Cursor)
{
    Linha *Nova;
    Nova = (Linha*) malloc(sizeof(Linha));
    Nova->InicioL = NULL;
    Nova->InicioL = InsereCaracter(&Nova, '\0', NULL);
    Nova->Botton = NULL;
    Nova->Top = NULL;
    Nova->Nro = 0;
    if (Cursor!=NULL)
    {
        
    }
    else
    {
        if ((*D).Inicio==NULL)
        {
            (*D).Inicio = Nova;
            (*D).Fim = Nova;
        }
        else
        {
            (*D).Fim->Botton = Nova;
            Nova->Top = (*D).Fim;
            (*D).Fim = Nova;
        }
    }
}


void MoveCursor(Cursor *C, char Dir)
{
    Caracter *Aux;
    int i;
    switch (Dir)
    {
        case 'C':
                if ((*C).Linha->Top!=NULL)
                {
                    (*C).Linha = (*C).Linha->Top;
                    Aux = (*C).Linha->InicioL;
                    if ((*C).X<=(*C).Linha->Nro)
                    {
                        for (i=0; i<(*C).X; i++)
                            Aux = Aux->Prox;
                    }
                    else
                    {
                        for (i=0; Aux->Prox!=NULL; i++)
                            Aux = Aux->Prox;
                    }
                    if (Aux->Letra==21)
                        Aux = Aux->Prox;
                    (*C).Caracter = Aux;
                    (*C).Y--;
                    (*C).X = i;
                }
                break;

        case 'B':
                if ((*C).Linha->Botton!=NULL)
                {
                    (*C).Linha = (*C).Linha->Botton;
                    Aux = (*C).Linha->InicioL;
                    if ((*C).X<=(*C).Linha->Nro)
                    {
                        for (i=0; i<(*C).X; i++)
                            Aux = Aux->Prox;                        
                    }
                    else
                    {
                        for (i=0; Aux->Prox!=NULL; i++)
                            Aux = Aux->Prox;
                    }
                    (*C).Caracter = Aux;
                    (*C).Y++;
                    (*C).X = i;
                }
                break;

        case 'E':
                if ((*C).Caracter->Ant!=NULL)
                {
                    (*C).Caracter = (*C).Caracter->Ant;
                    (*C).X--;
                }
                else if ((*C).Linha->Top!=NULL)
                {
                    (*C).Linha = (*C).Linha->Top;
                    Aux = (*C).Linha->InicioL;
                    for (i=0; Aux->Prox!=NULL; i++)
                        Aux = Aux->Prox;
                    (*C).Caracter = Aux;
                    (*C).Y--;
                    (*C).X = i;
                }
                break;

        case 'D':
                if ((*C).Caracter->Prox!=NULL)
                {
                    (*C).Caracter = (*C).Caracter->Prox;
                    (*C).X++;
                }
                else if ((*C).Linha->Botton!=NULL)
                {
                    (*C).Linha = (*C).Linha->Botton;
                    (*C).Caracter = (*C).Linha->InicioL;
                    (*C).Y++;
                    (*C).X = 0;
                }
                break;
    }
}

void DestruirLetras(Caracter **Caracter)
{
	if (*Caracter!=NULL)
    {
		DestruirLetras(&(*Caracter)->Prox);
		free(*Caracter);
		*Caracter = NULL;
	}
}

void DestruirEditor(Descritor *D, Cursor *C)
{
    Linha *Linha = (*D).Inicio;
    if (Linha->InicioL->Letra!='\0')
    {
        while (Linha->Botton!=NULL)
            Linha = Linha->Botton;
        while (Linha->Top!=NULL)
        {
            DestruirLetras(&(*Linha).InicioL);
            Linha = Linha->Top;
            free(Linha->Botton);
        }
        free(Linha);
        Init(&*D);
        InsereLinhaVazia(&*D, NULL);
        InitCursor(*D, &*C);
    }
}




