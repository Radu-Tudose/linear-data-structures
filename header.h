//TUDOSE Radu-Mihai 313CB
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define MAX_URL_LENGTH 50

typedef struct pagina{
    int id;
    char url[MAX_URL_LENGTH];
    char *description;
    struct pagina *urm;
}TPagina, *TVectorPagini;

//implementarea stivei conform cursului
typedef struct stack {
    TVectorPagini pagina;
    struct stack *urm;
}TCelulaStiva, *TStiva;

typedef struct tab {
    int id;
    TPagina *currentpage;
    struct stack *backwardStack;
    struct stack *forwardStack;
}TTab;

typedef struct tabList {
    TTab tab;
    struct tabList *urm;
    struct tabList *pre;
}*TLista;

typedef struct browser {
    TTab *curr;
    TLista l;
}TBrowser;

TVectorPagini alocarePagina(int id, char *url, char *description);
void distrugereVectorPagini(TVectorPagini *al);
int Push(TStiva* vf, TVectorPagini p);
int Pop(TStiva* vf, TVectorPagini* p);
void DistrugeS(TStiva* vf);
TLista InitListaTaburi();
TBrowser* InitBrowser();
void NEW_TAB(TBrowser *browser, int new_id);
void CLOSE(TBrowser *browser, FILE *output);
void OPEN(TBrowser *browser, int id, FILE *output);
void NEXT(TBrowser *browser);
void PREV(TBrowser *browser);
void OPEN_PAGE(TBrowser *browser, TVectorPagini pages, int id, FILE *output);
void BACKWARD(TBrowser *browser, FILE *output);
void FORWARD(TBrowser *browser, FILE *output);
void PRINT(TBrowser *browser, FILE *output);
void PRINT_HISTORY(TBrowser *browser, int id, FILE *output);
void distrugeBrowser(TBrowser **browser);