//TUDOSE Radu-Mihai 313CB
#include "header.h"

//functie de alocare asemanatoare cu cea de la laborator
TVectorPagini alocarePagina(int id, char *url, char *description) {
    TVectorPagini aux = (TVectorPagini) malloc(sizeof(TPagina));
    if (!aux) return NULL;
    if (aux) {
        aux->id = id;
        //elimin '\n'
        strncpy(aux->url, url, strlen(url));
        aux->url[strlen(url) - 1] = '\0';
        if (description) {
            aux->description = malloc(strlen(description) + 1);
            if (!aux->description) {
                free(aux);
                return NULL;
            }
            strcpy(aux->description, description);
        } else {
            aux->description = NULL;
        }
        strcpy(aux->description, description);
        aux->urm = NULL;
    }
    return aux;
}

void distrugereVectorPagini (TVectorPagini *aL) {
    TVectorPagini aux;
    while (*aL) {
        aux = *aL;
        *aL = (*aL)->urm;
        free(aux->description);
        free(aux);
    }
}

//functiile push, pop, DistrugereS sunt luate din cursul 2
int Push(TStiva* vf, TVectorPagini p) {
    TStiva aux = (TStiva) malloc(sizeof(TCelulaStiva));
    if(!aux) return 0;
    aux->pagina = p;
    aux->urm = *vf;
    *vf = aux;
    return 1;
}

int Pop(TStiva* vf, TVectorPagini* p) {
    TStiva aux;
    if (*vf == NULL) return 0;
    *p = (*vf)->pagina;
    aux = *vf;
    *vf = aux->urm;
    free(aux);
    return 1;
}

void DistrugeS(TStiva* vf) {
    TStiva aux;
    while(*vf) {
        aux = *vf;
        *vf = (*vf)->urm;
        free(aux);
    }
}

TLista InitListaTaburi() {
    TLista santinela = (TLista) malloc(sizeof(struct tabList));
    if (!santinela) return NULL;
    santinela->urm = santinela;
    santinela->pre = santinela;
    TLista primTab = (TLista) malloc(sizeof(struct tabList));
    if (!primTab) {
        free(santinela);
        return NULL;
    }
    //initializarea cu pagina implicita 
    primTab->tab.id = 0;
    primTab->tab.currentpage = alocarePagina(0, "https://acs.pub.ro/\n", "Computer Science");
    primTab->tab.backwardStack = NULL;
    primTab->tab.forwardStack = NULL;
    //legauri
    primTab->urm = santinela;
    primTab->pre = santinela;
    santinela->urm = primTab;
    santinela->pre = primTab;

    return santinela;
}

TBrowser* InitBrowser() {
    TBrowser* browser = (TBrowser*) malloc(sizeof(TBrowser));
    if (!browser) return NULL;
    //browser->l este lista de taburi, o initializez folosind functia de mai sus
    browser->l = InitListaTaburi();
    if (!browser->l) {
        free(browser);
        return NULL;
    }
    //setez tab-ul curent ca fiind urmatorul element dupa santinela
    browser->curr = &(browser->l->urm->tab);
    return browser;
}

void NEW_TAB(TBrowser *browser, int new_id) {
    if (!browser || !browser->l) return;
    TLista santinela = browser->l;
    TLista ultim = browser->l->pre;
    TLista nou = (TLista) malloc(sizeof(struct tabList));
    if (!nou) return;
    nou->tab.id = new_id;
    nou->tab.currentpage = alocarePagina(0, "https://acs.pub.ro/\n", "Computer Science");
    if (!nou->tab.currentpage) {
        free(nou);
        return;
    }
    nou->tab.backwardStack = NULL;
    nou->tab.forwardStack = NULL;
    //legaturi
    nou->urm = santinela;
    nou->pre = ultim;
    ultim->urm = nou;
    santinela->pre = nou;
    //setare tab curent
    browser->curr = &(nou->tab);
}

void CLOSE(TBrowser *browser, FILE *output) {
    if (!browser || !browser->curr) return;
    // FILE *output = fopen("tema1.out", "wt");
    TLista santinela = browser->l;
    TLista p = santinela->urm;
    while (p != santinela) {
        if (&(p->tab) == browser->curr) break;
        p = p->urm;
    }
    if (p == santinela || p->tab.id == 0) {
        fprintf(output, "403 Forbidden\n");
        // fclose(output);
        return;
    }
    //legaturi
    p->pre->urm = p->urm;
    p->urm->pre = p->pre;
    browser->curr = &(p->pre->tab);
    //eliberam memoria
    free(p->tab.currentpage->description);
    free(p->tab.currentpage);
    DistrugeS(&(p->tab.forwardStack));
    DistrugeS(&(p->tab.backwardStack));
    free(p);
    // fclose(output);
}

void OPEN(TBrowser *browser, int id, FILE *output) {
    if (!browser || !browser->curr) return;
    TLista p = browser->l->urm;
    while (p != browser->l) {
        //cautam tab-ul cu id-ul specificat
        if (p->tab.id == id) {
            browser->curr = &(p->tab);
            return;
        }
        p = p->urm;
    }
    fprintf(output, "403 Forbidden\n");
}

void NEXT(TBrowser *browser) {
    if (!browser || !browser->curr || !browser->l) return;
    TLista p = browser->l->urm;
    while (p != browser->l) {
        //daca tab-ul curent este ultimul, urmatorul element este cel de dupa santinela
        if (&(p->tab) == browser->curr) {
            if (p->urm != browser->l) {
                browser->curr = &(p->urm->tab);
            } else {
                browser->curr = &(browser->l->urm->tab);
            }
            return;
        }
        p = p->urm;
    }
}

void PREV(TBrowser *browser) {
    if (!browser || !browser->curr || !browser->l) return;
    TLista p = browser->l->urm;
    while (p != browser->l) {
        if (&(p->tab) == browser->curr) {
            if (p->pre != browser->l) {
                browser->curr = &(p->pre->tab);
            } else {
                browser->curr = &(browser->l->pre->tab);
            }
            return;
        }
        p = p->urm;
    }
}

void OPEN_PAGE(TBrowser *browser, TVectorPagini pages, int id, FILE *output) {
    if (!browser || !browser->curr) return;
    TVectorPagini p = pages;
    while (p != NULL) { //caut pagina cu id-ul egal cu id
        if (p->id == id) break;
        p = p->urm;
    }
    if (p == NULL) {
        fprintf(output, "403 Forbidden\n");
        return;
    }
    TTab* tab = browser->curr;
    if (!Push(&(tab->backwardStack), tab->currentpage)) return;
    DistrugeS(&(tab->forwardStack));//golesc forwardStack
    browser->curr->currentpage = p;
}

void BACKWARD(TBrowser *browser, FILE *output) {
    if (!browser || !browser->curr) return;
    TTab* tab = browser->curr;
    if (tab->backwardStack == NULL) {
        fprintf(output, "403 Forbidden\n");
        return;
    }
    if (!Push(&(tab->forwardStack), tab->currentpage)) return;
    if (!Pop(&(tab->backwardStack), &(tab->currentpage))) return;
}

void FORWARD(TBrowser *browser, FILE *output) {
    if (!browser || !browser->curr) return;
    TTab* tab = browser->curr;
    if (tab->forwardStack == NULL) {
        fprintf(output, "403 Forbidden\n");
        return;
    }
    if (!Push(&(tab->backwardStack), tab->currentpage)) return;
    if (!Pop(&(tab->forwardStack), &(tab->currentpage))) return;
}

void PRINT(TBrowser *browser, FILE *output) {
    if (!browser || !browser->curr || !browser->l) return;
    // FILE *output = fopen("tema1.out", "wt");
    TLista start = browser->l->urm;
    TLista current_tab = start;
    while (current_tab != browser->l && &(current_tab->tab) != browser->curr) current_tab = current_tab->urm;
    if (current_tab == browser->l) return;
    TLista p = current_tab;
    TLista temp = browser->l->urm;
    int contor = 0, i = 0;
    while (temp != browser->l) {
        contor++;
        temp = temp->urm;
    }
    while (i < contor) {
        if (p != browser->l) {
            fprintf(output, "%d", p->tab.id);
            i++;
        }
        if (p != browser->l && i < contor)
            fprintf(output, " ");
        p = p->urm;
    }
    fprintf(output, "\n");
    // if (p->urm == browser->l && p->pre == browser->l) {
    //     fprintf(output, "%d\n", p->tab.id);
    // } else {
    //     do {
    //         if (p != browser->l) fprintf(output, "%d", p->tab.id);
    //         if (p->urm != browser->l) fprintf(output, " ");
    //         p = p->urm;
    //     } while (p != current_tab);
    //     fprintf(output, "\n");
    // }
    fprintf(output, "%s\n", browser->curr->currentpage->description);
    // fclose(output);
}

void PRINT_HISTORY(TBrowser *browser, int id, FILE *output) {
    if (!browser || !browser->l) return;
    TLista p = browser->l->urm;
    while (p != browser->l) {
        if (p->tab.id == id) break;
        p = p->urm;
    }
    if (p == browser->l) {
        fprintf(output, "403 Forbidden\n");
        return;
    }
    //pentru a afisa lista ForwardStack de jos in sus, o inversez in aux, si parcurg de sus in jos folosing functia Pop()
    TLista tab = p;
    TStiva temp = tab->tab.forwardStack;
    TStiva aux = NULL;
    TVectorPagini page = NULL;
    while (temp != NULL) {
        if (!Push(&aux, temp->pagina)) return;
        temp = temp->urm;
    }
    //folosesc Pop() pentru a goli stiva auxiliara aux
    while (aux != NULL) {
        if (!Pop(&aux, &page)) return;
        fprintf(output, "%s\n", page->url);
    }
    fprintf(output, "%s\n", p->tab.currentpage->url);
    temp = tab->tab.backwardStack;
    while (temp != NULL) {
        fprintf(output, "%s\n", temp->pagina->url);
        temp = temp->urm;
    }
}

void distrugeBrowser(TBrowser **browser) {
    if (!browser || !(*browser)) return;
    TLista start = (*browser)->l;
    TLista curr = start->urm;
    while (curr != start) {
        TLista ant = curr;
        curr = curr->urm;
        //eliberam memoria pentru fiecare elem
        DistrugeS(&ant->tab.backwardStack);
        DistrugeS(&ant->tab.forwardStack);
        // if (ant->tab.currentpage) {
        //     free(ant->tab.currentpage->description);
        //     free(ant->tab.currentpage);
        // }
        ant->tab.currentpage = NULL;
        free(ant);
    }
    //eliberam si santinela
    if (start) free(start);
    free(*browser);
}
