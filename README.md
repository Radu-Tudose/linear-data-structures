In header.h:

definesc structurile si functiile pe care le folosesc

In main.c:

initializez browserul si un vector de pagini ce retine paginile oferite la input

citesc linie cu linie, iau nr de pagini, dupa, pentru fiecare pagina, citesc id, url, si descriere, descriere pe care o citesc caracter cu caracter, pentru a avea dimensiunea corespunzatoare

citesc nr de comenzi, dupa fiecare comanda, verific ce comanda e si apelez functia corespunzatoare

eliberez memorie corespunztoare browserului si vectorului de pagini; inchid fisierele de intrare/iesire

In functii.c:

explicitez functiile definite in header

alocarePagina - imi creeaza un nou element de tip TVectorPagini, asemanatoare cu cea de la lab

distrugereVectorPagini - distruge lista de pagini, functie preluata de la curs/lab

Push/Pop - introduc un nou element/extrag ultimul element adaugat in stiva, functii din curs, modificate

DistrugeS - distruge stiva, functia ca la curs

InitListaTaburi - initializeaza lista de taburi, creeaza santinela si primul tab, seteaza pagina implicita pentru primul tab, face legaturile; seamana cu cea de la lab

InitBrowser - initializeaza browser->l ca lista de taburi, initializeaza tabul curent

NEW_TAB  - creeaza un nou tab, deschide pagina implicita, insereaza tabul in lista circulara dublu inlantuita, actualizeaza tabul curent

CLOSE - caut tabul curent in lista, il elimin din lista, asemanator cu functia din curs, eliberez memoria

OPEN - parcurg lista, daca exista tabul cu id-ul precizat, actualizez tabul curent; altfel afisez mesajul de eroare

NEXT - parcurg lista pana gasesc tabul curent, daca tabul curent este ultimul inainte de santinela, trebuie sa sar peste ea; altfel, tabul curent devine tabul urmator in lista

PREV - acelasi rationament ca la NEXT: daca tabul curent e primul din lista, sar peste santinela; altfel, tabul curent devine cel precedent

OPEN_PAGE - caut pagina cu id-ul precizat in vectorul de pagini; daca nu am pagini, afisez mesajul de eroare. actualizez stivele forward si backward, pun pagina curenta in backward, iar pagina curenta noua devine cea cu id-ul precizat, si golesc stiva forward

BACKWARD - daca stiva backward este goala, afisez eroare, altfel, folosesc push sa pun pagina curenta in stiva forward si pop sa actualizez noua pagina curenta, devenind ultimul element adaugat in backward

FORWARD - asemanator cu BACKWARD, daca stiva forward este goala, mesaj de eroare, altfel, mut pagina actuala in backward cu push, si actualizez noua pagina curenta cu pop din forward

PRINT - cauta in lista de taburi tabul actual; numar cate taburi am deschise, apoi parcurg de la tabul curent astfel: daca tabul e diferit de santinela si nu e ultimul tab, afisez id-ul si " " (spatiu), daca e ultimul  tab doar id-ul, apoi descrierea tabului actual

PRINT_HISTORY - caut tabul cu id-ul precizat, daca nu exista, afisez mesajul de eroare. pentru a afisa stiva forward de jos in sus, o inversez in aux, si parcurg de sus in jos folosing functia Pop, afisez pagina curenta, dupa, cu apeluri repetate de pop pentru stiva backward, afisez celelalte pagini

distrugeBrowser - elibereaza memorie listei de taburi, element cu element, asemanator cu functia de la curs