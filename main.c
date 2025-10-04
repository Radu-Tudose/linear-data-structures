//TUDOSE Radu-Mihai 313CB
#include "header.h"

int main () {
    int nrpages = 0, i = 0, nrcommands = 0, tab_id = 0;
    //initializez lista de taburi cu santinela + tab-ul cu id 0 ce are deschis apagina implicita
    TBrowser *browser = InitBrowser();
    FILE *input = fopen("tema1.in", "rt");
    FILE *output = fopen("tema1.out", "wt");
    if (!input) {
        printf("Eroare la deschiderea fișierului tema1.in\n");
        return 1;
    }
    if (!output) {
        printf("Eroare la deschiderea fișierului tema1.out\n");
        fclose(input);
        return 1;
    }
    fscanf(input, "%d\n", &nrpages);

    TVectorPagini pages = NULL, last = NULL;
    //citesc, pentru fiecare pagina, id, url, descriere, aloc un nou element din vectorul de pagini
    for (i = 0; i < nrpages; i++) {
        int id = 0;
        char url[MAX_URL_LENGTH] = "";
        fscanf(input, "%d\n", &id);
        fgets(url, MAX_URL_LENGTH, input);
        // char *temp = malloc(200 * sizeof(char));
        int l = 0;
        char c;
        // fgets(temp, 200, input);
        char *desc = NULL;
        //citesc descrierea caracter cu caracter, pana la newline, pentru ca dimensiunea sa fie exacta
        while ((c = fgetc(input)) != '\n' && c != EOF) {
            desc = realloc(desc, l + 2); //1 pentru c, 1 pentru '\0'
            desc[l] = c;
            l++;
        }
        if (desc) desc[l] = '\0';
        TVectorPagini new = alocarePagina(id, url, desc);
        free(desc);
        if (!new) {
            printf("eroare\n");
            free(desc);
            fclose(input);
            fclose(output);
            return 1;
        }
        if (!pages) {
            pages = new;
        } else {
            last->urm = new;
        }
        last = new;
    }
    fscanf(input, "%d\n", &nrcommands);
    char *command = malloc (100 * sizeof(char));
    //fgetc(input);
    for (i = 0; i < nrcommands; i++) {
        fgets(command, 20, input);
        command[strcspn(command, "\n")] = '\0';
        
        if (strcmp(command, "NEW_TAB") == 0) {
            NEW_TAB(browser, ++tab_id);
        } else if (strcmp(command, "PRINT") == 0) {
            PRINT(browser, output);
        } else if (strcmp(command, "CLOSE") == 0) {
            CLOSE(browser, output);
        } else if (strncmp(command, "OPEN", 4) == 0) {
            int id = atoi(command + 4);
            OPEN(browser, id, output);
        } else if (strcmp(command, "NEXT") == 0) {
            NEXT(browser);
        } else if (strcmp(command, "PREV") == 0) {
            PREV(browser);
        } else if (strncmp(command, "PAGE", 4) == 0) {
            int id = atoi (command + 4);
            OPEN_PAGE(browser, pages, id, output);
        } else if (strcmp(command, "BACKWARD") == 0) {
            BACKWARD(browser, output);
        } else if (strcmp(command, "FORWARD") == 0) {
            FORWARD(browser, output);
        } else if (strncmp(command, "PRINT_HISTORY", 13) == 0) {
            int id = atoi (command + 13);
            PRINT_HISTORY(browser, id, output);
        }
    }
    
    // for (TVectorPagini p = pages; p; p = p->urm) {
    //     printf("ID: %d\nURL: %s\nDescriere: %s\n", p->id, p->url, p->description);
    // }
    distrugeBrowser(&browser);
    free(command);
    distrugereVectorPagini(&pages);
    fclose(input);
    fclose(output);
    return 0;
}