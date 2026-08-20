/* Grigorescu Andrada */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//structura principala care retine informatiile fisierelor
struct file
{
    char *id;
    int scor;
    char **cuv_cheie;
    int nr_cuv;
};
//nod din lista de fisiere
struct file_node
{
    struct file *info;
    struct file_node *next;
    struct file_node *prev;
};
//structura care tine referinta la fisier din nodurile din arbore care reprezinta
//ultima litera dintr un cuvant din fisier
struct file_ref
{
    struct file_node *file_node;
    struct file_ref *next;
};
//strctura arborelui de cuvinte
struct cuv_tree
{
    int bun;
    struct cuv_tree *copii[27];
    struct file_ref *file_ref;
};

//functia de initializare a listei de fisiere
void init_file(struct file_node **Dlist)
{
    (*Dlist)=malloc(sizeof(struct file_node));
    (*Dlist)->info=NULL;
    (*Dlist)->next=*Dlist;
    (*Dlist)->prev=*Dlist;
}
//functia de initializare a arborelui (a unui nod)
void cuv_tree_init(struct cuv_tree **Arb)
{
    (*Arb)=malloc(sizeof(struct cuv_tree));
    (*Arb)->bun=0;
    (*Arb)->file_ref=NULL;
    for(int i=0; i<27; i++)
        (*Arb)->copii[i]=NULL;
}
//functia ADD_cuv care adauga cuvantul in tree litera cu litera
void ADD_cuv(struct cuv_tree *Arb, char *cuv, struct file_node *file)
{
    //parcurgem arborele pentru a verifica daca litera corespunzatoare
    //fiecarei pozitie din arbore corespunde cu cea din cuvant
    //incepem cu p din radacina
    struct cuv_tree *p=Arb;
    int i=0;
    while(cuv[i]!='\0')
    {
        //pentru a afla a cata litera e cuv[i] din alfabet scadem
        //codul ascii al literei 'a'
        int k=cuv[i]-97;
        //cazul in care litera cuvantului si cea din arbore corespund
        if(p->copii[k]!=NULL)
        {
            //ne mutam pe urmatorul nod
            p=p->copii[k];
            i++;
        }
        //cazul in care litera nu exista in drumul pe care
        //putem sa il parcurgem si trebuie adaugata
        else
        {
            //alocam memorie pentru un nod nou
            struct cuv_tree *nou=malloc(sizeof(struct cuv_tree));
            //initializam noul nod
            nou->bun=0;
            nou->file_ref=NULL;
            for(int j=0; j<27; j++)
                nou->copii[j]=NULL;
            //legam noul nod si ne mutam pe el
            p->copii[k]=nou;
            p=p->copii[k];
            i++;
        }
    }
    //am gasit finalul de cuvant
    p->bun=1;
    //salvam referinta la fisierul respectiv cuvantului actual
    struct file_ref *nou=malloc(sizeof(struct file_ref));
    nou->next=NULL;
    nou->file_node=file;
    if(p->file_ref==NULL)
    {
        p->file_ref=nou;
    }
    else
    {
        struct file_ref *q=p->file_ref;
        while(q->next!=NULL)
            {
                q=q->next;
            }
        q->next=nou;
    }
}
//functia ADD
void ADD(struct file_node *file, char *id, int scor, struct cuv_tree *Arb,
            int nr_cuv_total, char **cuv_cheie)
{
    //cautam fisierul caruia ii corespunde id-ul "id"
    struct file_node *p=file;
    while(p->next!=file)
    {
        //verificam daca fisierul cu id-ul respectiv exista sau nu
        //in lista de fisiere, in cazul in care nu exista, il vom adauga
        if(strcmp((p->next->info->id),id)==0)
        {
            printf("EXISTS\n");
            return;
        }
        p=p->next;
    }
    //cazul in care nu exista fisierul cautat
    //alocam memorie pentru un nod nou
    struct file_node *nou=malloc(sizeof(struct file_node));
    //alocarea info din nodul "nou"
    nou->info=malloc(sizeof(struct file));
    //initializare campuri pentru nodul "nou"
    nou->info->id=malloc(strlen(id)+1);
    strcpy(nou->info->id, id);
    nou->info->scor=scor;
    //alocare memorie pentru numarul total de cuvinte cheie
    nou->info->cuv_cheie=malloc(sizeof(char *)*nr_cuv_total);
    //initializam numarul de cuvinte cheie
    nou->info->nr_cuv=0;
    //compar fiecare cuvant cheie cu cele deja stocate in fisier
    for(int i=0; i<nr_cuv_total; i++)
    {
        int OK=0;
        for(int j=0; j<nou->info->nr_cuv; j++)
        {
            //compar cuvantul dat cu cele deja salvate
            if(strcmp(nou->info->cuv_cheie[j],cuv_cheie[i])==0)
                OK=1;
        }
        //daca cuvantul este diferit de cele deja stocate
        //il adaug si pe el in lista de fisiere
        if(OK==0)
        {
            int k;
            k=nou->info->nr_cuv;
            nou->info->cuv_cheie[k]=malloc(strlen(cuv_cheie[i])+1);
            strcpy(nou->info->cuv_cheie[k], cuv_cheie[i]);
            nou->info->nr_cuv++;
        }
    }
    //legarea nodului nou in lista
    nou->next=file;
    nou->prev=file->prev;
    file->prev->next=nou;
    file->prev=nou;
    for(int i=0; i<nou->info->nr_cuv; i++)
    {
        ADD_cuv(Arb,nou->info->cuv_cheie[i],nou);

    }
    printf("OK\n");
}
//functia ADDKW
void ADDKW(struct file_node *file, char *id, char *cuv, struct cuv_tree *Arb)
{
    //cautam fisierul caruia ii corespunde id-ul "id"
    struct file_node *p=file;
    struct file_node *gasit=NULL;
    int OK=0;
    while(p->next!=file)
    {
        //verificam daca fisierul cu id-ul respectiv exista sau nu
        if(strcmp((p->next->info->id),id)==0)
        {
            OK=1;
            gasit=p->next;
        }
        p=p->next;
    }
    //cazul in care fisierul nu exista
    if(OK==0)
    {
        printf("NOT FOUND\n");
        return;
    }
    //cazul in care fisierul exista
    else
    {
        p=gasit;
        //verificam daca cuvantul cheie este deja in fisier
        int OK=0;
        for(int i=0; i<p->info->nr_cuv && OK==0; i++)
        {
            if(strcmp(p->info->cuv_cheie[i],cuv)==0)
            {
                OK=1;
            }
        }
        //cazul in care cuvantul este deja in fisier
        if(OK==1)
        {
            printf("OK\n");
            return;
        }
        //cazul in care cuvantul trebuie adaugat in fisier
        else
        {
            int k=strlen(cuv);
            //marim vectorul cu o pozitie pentru a adauga noul cuvant
            p->info->cuv_cheie=realloc(p->info->cuv_cheie,sizeof(char *)
                                        *(p->info->nr_cuv+1));
            //alocam memorie pentru cuvant
            p->info->cuv_cheie[p->info->nr_cuv]=malloc(sizeof(char)*(k+1));
            strcpy(p->info->cuv_cheie[p->info->nr_cuv],cuv);
            p->info->nr_cuv++;
            //dupa ce am adaugat cuvantul in fisier, il adaugam si in arbore
            ADD_cuv(Arb,cuv,p);
            printf("OK\n");
        }
    }
}
//functia care sterge referinta fisierului de la cuvantul din arbore
void DEL_ref(struct cuv_tree *Arb, char *cuv, struct file_node *file)
{
    //parcurgem arborele pentru a verifica daca litera corespunzatoare
    //fiecarei pozitie din arbore corespunde cu cea din cuvant
    //incepem cu p din radacina
    struct cuv_tree *p=Arb;
    int i=0;
    int OK=1;
    while(cuv[i]!='\0')
    {
        //pentru a afla a cata litera e cuv[i] din alfabet scadem
        //codul ascii al literei 'a'
        int k=cuv[i]-97;
        //cazul in care litera cuvantului si cea din arbore nu corespund
        if(p->copii[k]==NULL)
        {
            OK=0;
            return;
        }
        p=p->copii[k];
        i++;
    }
    //cazul in care cuvantul exista in arbore si trebuie stearsa referinta
    if(OK==1)
    {
        struct file_ref *q=p->file_ref;
        int OK_ref=0;
        //cautam referinta
        while(q!=NULL && OK_ref==0)
        {
            if(q->file_node==file)
            {
                OK_ref=1;
            }
            else
            {
                q=q->next;
            }
        }
        //cazul in care nu a fost gasita referinta
        if(OK_ref==0)
        {
            return;
        }
        //verificam unde se afla in lista
        //daca e prima
        if(q==p->file_ref)
        {
            p->file_ref=q->next;
            //eliberam memoria nodului in care era referinta
            free(q);
        }
        //daca e ultima
        else if(q->next==NULL)
        {
            //facem un noi pointer de pozitie care se plaseaza pe
            //pozitia imediat anterioara lui q
            struct file_ref *q_anterior=p->file_ref;
            while(q_anterior->next!=q)
            {
                q_anterior=q_anterior->next;
            }
            q_anterior->next=NULL;
            //eliberam memoria nodului in care era referinta
            free(q);
        }
        //daca e la mijloc
        else
        {
            //facem un noi pointer de pozitie care se plaseaza pe
            //pozitia imediat anterioara lui q
            struct file_ref *q_anterior=p->file_ref;
            while(q_anterior->next!=q)
            {
                q_anterior=q_anterior->next;
            }
            q_anterior->next=q->next;
            //eliberam memoria nodului in care era referinta
            free(q);
        }
        //daca nu mai exista alta referinta la alt fisier pentru cuvant
        if(p->file_ref==NULL)
        {
            p->bun=0;
        }
    }
}
//functia care sterge efectiv cuvantul din arbore
void DEL_cuv(struct cuv_tree *Arb, char *cuv)
{
    //parcurgem arborele pentru a verifica daca litera corespunzatoare
    //fiecarei pozitie din arbore corespunde cu cea din cuvant
    //incepem cu p din radacina
    struct cuv_tree *p=Arb;
    //drum tine minte drumul parcurs prin arbore(prin ce noduri am trecut)
    struct cuv_tree *drum[101];
    drum[0]=Arb;
    int i=0;
    int poz[101];
    //parcurgem arborele
    while(cuv[i]!='\0')
    {
        //pentru a afla a cata litera e cuv[i] din alfabet scadem
        //codul ascii al literei 'a'
        int k=cuv[i]-97;
        //cazul in care litera cuvantului si cea din arbore nu corespund
        if(p->copii[k]==NULL)
        {
            return;
        }
        poz[i]=k;
        p=p->copii[k];
        i++;
        drum[i]=p;
    }
    //p se afla acum pe nodul terminal al cuvantului
    //drum[i] este nodul terminal si i lungimea cuvantului
    //o luam de la coada la cap, refacem traseul prectic pentru a vedea
    //ce noduri pot fi sterese din arbore
    while(i>0)
    {
        //Ok verifica daca are sau nu copii, presupunem ca nu are
        int OK=0;
        for(int j=0; j<27; j++)
        {
            if(drum[i]->copii[j]!=NULL)
            {
                OK=1;
            }
        }
        if(OK==0)
        {
            //in cazul in care nu are copii verificam sa nu aiba nici
            //referinta la un fisier
            if(drum[i]->bun==0 && drum[i]->file_ref==NULL)
            {
                //scapam de copil si eliberam spatiul ocupat de
                //nodul de pe pozitia noastra
                i--;
                drum[i]->copii[poz[i]]=NULL;
                free(drum[i+1]);
            }
            else
            {
                return;
            }
        }
        if(OK==1)
        {
            return;
        }
    }
}
//functia DEL
void DEL(struct file_node *file, char *id, struct cuv_tree *Arb)
{
    //cautam fisierul caruia ii corespunde id-ul "id"
    struct file_node *p=file;
    struct file_node *gasit=NULL;
    int OK=0;
    while(p->next!=file)
    {
        //verificam daca fisierul cu id-ul respectiv exista sau nu
        if(strcmp((p->next->info->id),id)==0)
        {
            OK=1;
            gasit=p->next;
        }
        p=p->next;
    }
    //cazul in care fisierul nu exista
    if(OK==0)
    {
        printf("NOT FOUND\n");
        return;
    }
    //cazul in care fisierul exista
    else
    {
        p=gasit;
        //scoatem referintele tuturor cuvintelor din fisier
        //si scoatem si toate cuvintele din arbore
        for(int i=0; i<p->info->nr_cuv; i++)
        {
            DEL_ref(Arb,p->info->cuv_cheie[i],p);
            DEL_cuv(Arb,p->info->cuv_cheie[i]);
        }
        //scoatem nodul cu fisierul respectiv din lista
        p->prev->next=p->next;
        p->next->prev=p->prev;
        printf("OK\n");
        //eliberam memoria
        for(int i=0; i<p->info->nr_cuv; i++)
        {
            free(p->info->cuv_cheie[i]);
        }
        free(p->info->cuv_cheie);
        free(p->info->id);
        free(p->info);
        free(p);
    }
}
//functia DELKW
void DELKW(struct file_node *file,char *id, char *cuv, struct cuv_tree *Arb)
{
    //cautam fisierul caruia ii corespunde id-ul "id"
    struct file_node *p=file;
    struct file_node *gasit=NULL;
    int OK=0;
    while(p->next!=file)
    {
        //verificam daca fisierul cu id-ul respectiv exista sau nu
        if(strcmp((p->next->info->id),id)==0)
        {
            OK=1;
            gasit=p->next;
        }
        p=p->next;
    }
    //cazul in care fisierul nu exista
    if(OK==0)
    {
        printf("NOT FOUND\n");
        return;
    }
    //cazul in care fisierul exista
    else
    {
        p=gasit;
        //salvam pozitia la care am gasit cuvantul care trebuie eliminat
        int poz_cuv=-1;
        //verificam daca cuvantul cheie este deja in fisier
        int OK=0;
        for(int i=0; i<p->info->nr_cuv && OK==0; i++)
        {
            if(strcmp(p->info->cuv_cheie[i],cuv)==0)
            {
                OK=1;
                poz_cuv=i;
            }
        }
        //cazul in care cuvantul nu exista
        if(OK==0)
        {
            printf("OK\n");
            return;
        }
        //in cazul in care cuvantul exista si trebuie eliminat
        else
        {
            //scoatem referinta la fisier si scoatem cuvantul din arbore
            DEL_ref(Arb,cuv,p);
            DEL_cuv(Arb,cuv);
            //eliberam memoria ocupata de cuvantul sters
            free(p->info->cuv_cheie[poz_cuv]);
            //scoatem cuvantul din vectorul de cuvinte din fisier
            for(int i=poz_cuv; i<p->info->nr_cuv-1; i++)
            {
                p->info->cuv_cheie[i]=p->info->cuv_cheie[i+1];
            }
            p->info->nr_cuv--;
            //daca nu mai sunt cuvinte cheie in fisier eleiminam fisierul
            if(p->info->nr_cuv==0)
            {
                p->prev->next=p->next;
                p->next->prev=p->prev;
                free(p->info->cuv_cheie);
                free(p->info->id);
                free(p->info);
                free(p);
            }
            printf("OK\n");
        }
    }
}
//functia FIND
void FIND(struct cuv_tree *Arb, char *cuv)
{
    //parcurgem arborele pentru a verifica daca litera corespunzatoare
    //fiecarei pozitie din arbore corespunde cu cea din cuvant
    //incepem cu p din radacina
    struct cuv_tree *p=Arb;
    int i=0;
    while(cuv[i]!='\0')
    {
        //pentru a afla a cata litera e cuv[i] din alfabet scadem
        //codul ascii al literei 'a'
        int k=cuv[i]-97;
        //cazul in care litera cuvantului si cea din arbore nu corespund
        if(p->copii[k]==NULL)
        {
            printf("EMPTY\n");
            return;
        }
        p=p->copii[k];
        i++;
    }
    //verificam daca cuvantul e valid
    if(p->bun==0 || p->file_ref==NULL)
    {
        printf("EMPTY\n");
        return;
    }
    //ordonam fisierele in ordine lexicografica si dupa le afisam
    //cautam cate fisiere avem unde apare cuv
    int nr=0;
    struct file_ref *q=p->file_ref;
    while(q!=NULL)
    {
        nr++;
        q=q->next;
    }
    //alocam un vector pentru a putea sorta lexicografic fisierele
    struct file_node **v;
    v=malloc(sizeof(struct file_node *)*nr);
    q=p->file_ref;
    int poz=0;
    //bagam in vector fisierele
    while(q!=NULL)
    {
        v[poz]=q->file_node;
        poz++;
        q=q->next;
    }
    //sortam lexicografic vectorul dupa id
    //Bubble-sort
    int OK2=1;
    do
    {
        OK2=1;
        for(int i=0; i<nr-1; i++)
        {
            struct file_node *aux=v[i];
            if(strcmp(v[i]->info->id,v[i+1]->info->id)>0)
            {
                OK2=0;
                aux=v[i];
                v[i]=v[i+1];
                v[i+1]=aux;
            }
        }
    }
    while(OK2==0);
    //afisam numarul de fisiere si id ul
    printf("%d",nr);
    for(int i=0; i<nr; i++)
    {
        printf(" %s",v[i]->info->id);
    }
    printf("\n");
    //eliberam vectorul auxiliar de sortare
    free(v);
}
//functia ajutatoare PRINT_rec care gaseste si afiseaza toate cuvintele
int PRINT_rec(struct cuv_tree *p, char *cuv, int nivel)
{
    //verificam daca nodul e final de cuvant si are referinta
    int nr_cuv_afisate=0;
    if(p->bun==1 && p->file_ref!=NULL)
    {
        //am gasit cel putin un cuvant
        nr_cuv_afisate=1;
        //numaram la cate fisiere are referinta cuvantul
        int nr=0;
        struct file_ref *q=p->file_ref;
        while(q!=NULL)
        {
            nr++;
            q=q->next;
        }
        ///alocam un vector pentru a putea sorta lexicografic fisierele
        struct file_node **v;
        v=malloc(sizeof(struct file_node *)*nr);
        q=p->file_ref;
        int poz=0;
        //bagam in vector fisierele
        while(q!=NULL)
        {
            v[poz]=q->file_node;
            poz++;
            q=q->next;
        }
        //sortam lexicografic vectorul dupa id
        //Bubble-sort
        int OK2=1;
        do
        {
            OK2=1;
            for(int i=0; i<nr-1; i++)
            {
                struct file_node *aux=v[i];
                if(strcmp(v[i]->info->id,v[i+1]->info->id)>0)
                {
                    OK2=0;
                    aux=v[i];
                    v[i]=v[i+1];
                    v[i+1]=aux;
                }
            }
        }
        while(OK2==0);
        //afisam cuvantul litera cu litera
        for(int i=0; i<nivel; i++)
        {
            printf("%c",cuv[i]);
        }
        //afisam numarul de fisiere
        printf(" %d",nr);
        //afisam id urile fisierelor
        for(int i=0; i<nr; i++)
        {
            printf(" %s",v[i]->info->id);
        }
        printf("\n");
        //eliberam memoria ocupata de vectorul v
        free(v);
    }
    //se parcurg copii in ordine alfabetica de la a la z
    for(int i=0; i<26; i++)
    {
        if(p->copii[i]!=NULL)
        {
            //punem litera din copil in cuvant
            cuv[nivel]=i+97;
            //coboram la copil si adunam numarul de cuvinte care
            //au fost afisate acolo si reapelam functia
            nr_cuv_afisate=nr_cuv_afisate+PRINT_rec(p->copii[i],cuv,nivel+1);
        }
    }
    return nr_cuv_afisate;
}
//functia PRINT
void PRINT(struct cuv_tree *Arb)
{
    //vectorul unde punem pe rand cuvintele
    char cuv[101];
    //in caz ca nu am gasit cuvant
    int nr=0;
    //apelam functia de gasire a tuturor cuvintelor
    nr=PRINT_rec(Arb,cuv,0);
    //daca nu am gasit cuvant afisam EMPTY
    if(nr==0)
    {
        printf("EMPTY\n");
    }
}
//functia ADDTOPK care adauga un fisier in heap
int ADDTOPK(struct file_node *file, struct file_node **heap, int nr)
{
    //crestem numarul de fisiere din heap cu 1
    nr++;
    heap[nr]=file;
    struct file_node *aux;
    int poz=nr;
    //punem file ul pe pozitia buna in heap incat sa respecte regula
    //care spune ca tatal trebuie sa fie mai bun decat fiul
    while(poz>1)
    {
        //salvam pozitia tatalui
        int tata=poz/2;
        //comparam scorul fisierului nostru cu scorul tatalui si in
        //cazul in care fisierul e mai mare decat tatal, interschimbam
        if(heap[poz]->info->scor>heap[tata]->info->scor)
        {
            aux=heap[poz];
            heap[poz]=heap[tata];
            heap[tata]=aux;
            poz=tata;
        }
        //in cazul in care scorurile sunt egale, comparam lexicografic
        else if(heap[poz]->info->scor==heap[tata]->info->scor)
        {
            if(strcmp(heap[poz]->info->id,heap[tata]->info->id)<0)
            {
                aux=heap[poz];
                heap[poz]=heap[tata];
                heap[tata]=aux;
                poz=tata;
            }
            else
            {
                return nr;
            }
        }
        else
        {
            return nr;
        }
    }
    //returnaml numarul de fisiere din heap
    return nr;
}
//functia TAKETOPK care ia nodul radacina (cel mai mare)
//si rearanjeaza heap ul incat urmatorul maxim sa fie radacina
int TAKETOPK(struct file_node **heap, int nr)
{
    //punem ultimul numar din heap in radacina pentru a nu lasa
    //radacina goala dupa ce extragem fisierul din ea
    heap[1]=heap[nr];
    //scadem numarul de fisiere din heap
    nr--;
    int poz=1;
    int OK=1;
    struct file_node *aux;
    //rearanjam heap ul in asa fel incat in radacina sa reajunga
    //noul cel mai bun fisier conform cerintelor
    while(OK==1)
    {
        int st=2*poz;
        int dr=2*poz+1;
        int bun=poz;
        //verificam daca exista copil in stanga si daca e mai bun
        //adica daca trebuie facuta schimbare
        if(st<=nr)
        {
            if(heap[st]->info->scor>heap[bun]->info->scor)
            {
                bun=st;
            }
            else if(heap[st]->info->scor==heap[bun]->info->scor)
            {
                if(strcmp(heap[st]->info->id,heap[bun]->info->id)<0)
                    {
                        bun=st;
                    }
            }
        }
        //verificam daca exista copil in dreapta si daca e mai bun
        //adica daca trebuie facuta schimbare
        if(dr<=nr)
        {
            if(heap[dr]->info->scor>heap[bun]->info->scor)
            {
                bun=dr;
            }
            else if(heap[dr]->info->scor==heap[bun]->info->scor)
            {
                if(strcmp(heap[dr]->info->id,heap[bun]->info->id)<0)
                    {
                        bun=dr;
                    }
            }
        }
        //daca deja ne aflam pe pozitia buna ne oprim
        if(bun==poz)
        {
            OK=0;
        }
        //cazul in care nu ne aflam, interschimbam fisierul cu fiul bun
        else
        {
            aux=heap[poz];
            heap[poz]=heap[bun];
            heap[bun]=aux;
            poz=bun;
        }
    }
    return nr;
}
//functia TOPK
void TOPK(struct cuv_tree *Arb, char *cuv, int k)
{
    //parcurgem arborele pentru a verifica daca litera corespunzatoare
    //fiecarei pozitie din arbore corespunde cu cea din cuvant
    //incepem cu p din radacina
    struct cuv_tree *p=Arb;
    int i=0;
    while(cuv[i]!='\0')
    {
        //pentru a afla a cata litera e cuv[i] din alfabet scadem
        //codul ascii al literei 'a'
        int k=cuv[i]-97;
        //cazul in care litera cuvantului si cea din arbore nu corespund
        if(p->copii[k]==NULL)
        {
            printf("EMPTY\n");
            return;
        }
        p=p->copii[k];
        i++;
    }
    //verificam daca cuvantul e valid
    if(p->bun==0 || p->file_ref==NULL)
    {
        printf("EMPTY\n");
        return;
    }
    //ordonam fisierele in ordine lexicografica si dupa le afisam
    //cautam cate fisiere avem unde apare cuv
    int nr=0;
    struct file_ref *q=p->file_ref;
    while(q!=NULL)
    {
        nr++;
        q=q->next;
    }
    //alocam mmemorie heap ului si il indexam de la 1
    struct file_node **heap;
    heap=malloc(sizeof(struct file_node *)*(nr+1));
    //bagam fisierele la care are referinta cuvantul in heap
    int nr2=0;
    q=p->file_ref;
    while(q!=NULL)
    {
        nr2=ADDTOPK(q->file_node,heap,nr2);
        q=q->next;
    }
    //cate fisiere trebuie afisate
    int afis=k;
    if(nr2<k)
    {
        afis=nr2;
    }
    //afisam numarul de fisiere de aafisat
    printf("%d",afis);
    //luam maximul (radacina) din heap pe rand
    for(int i=0; i<afis; i++)
    {
        struct file_node *de_scos;
        de_scos=heap[1];
        printf(" %s",de_scos->info->id);
        nr2=TAKETOPK(heap,nr2);
    }
    printf("\n");
    //eliberam memoria ocupata de heap
    free(heap);
}
//functia ajutatoare PREFIX_rec care gaseste toate cuvintele care incep
//cu prefixul dat
int PREFIX_rec(struct cuv_tree *p, struct file_node **v, int nr)
{
    //verificam daca nodul e final de cuvant si are referinta
    if(p->bun==1 && p->file_ref!=NULL)
    {
        //parcurgem lista de referinte a cuvantului
        struct file_ref *q=p->file_ref;
        while(q!=NULL)
        {
            //verificam daca am pus deja fisierul in vector
            int OK=0;
            for(int i=0; i<nr; i++)
            {
                if(v[i]==q->file_node)
                {
                    OK=1;
                }
            }
            //cazul in care fisierul nu a fost gasit, deci
            //trebuie adaugat
            if(OK==0)
            {
                v[nr]=q->file_node;
                nr++;
            }
            q=q->next;
        }
    }
    //se parcurg copii in ordine alfabetica de la a la z
    for(int i=0; i<26; i++)
    {
        if(p->copii[i]!=NULL)
        {
            //coboram la copil si adunam fisierele gasite acolo
            nr=PREFIX_rec(p->copii[i],v,nr);
        }
    }
    //nr de fisiere gasite
    return nr;
}
//functia PREFIX
void PREFIX(struct cuv_tree *Arb, struct file_node *files, char *pref)
{
    //parcurgem arborele pentru a verifica daca litera corespunzatoare
    //din arbore corespunde cu cea din prefix
    //incepem cu p din radacina
    struct cuv_tree *p=Arb;
    int i=0;
    while(pref[i]!='\0')
    {
        //pentru a afla a cata litera e pref[i] din alfabet scadem
        //codul ascii al literei 'a'
        int k=pref[i]-97;
        //cazul in care litera prefixului si cea din arbore nu corespund
        if(p->copii[k]==NULL)
        {
            printf("EMPTY\n");
            return;
        }
        p=p->copii[k];
        i++;
    }
    //numaram cate fisiere sunt in lista de fisiere sa stim cat alocam
    int aloc=0;
    struct file_node *q=files->next;
    while(q!=files)
    {
        aloc++;
        q=q->next;
    }
    //alocam un vector in care sa strangem fisierele gasite
    struct file_node **v;
    v=malloc(sizeof(struct file_node *)*aloc);
    int nr=0;
    //cautam cuvintele cu prefixul dat
    nr=PREFIX_rec(p,v,nr);
    //cazul in care nu am gasit fisier la care avea referinta
    //cuvantul cu prefixul pref
    if(nr==0)
    {
        printf("EMPTY\n");
        //eliberam memoria
        free(v);
        return;
    }
    //sortam lexicografic vectorul dupa id
    //Bubble-sort
    int OK2=1;
    do
    {
        OK2=1;
        for(int i=0; i<nr-1; i++)
        {
        struct file_node *aux=v[i];
            if(strcmp(v[i]->info->id,v[i+1]->info->id)>0)
            {
                OK2=0;
                aux=v[i];
                v[i]=v[i+1];
                v[i+1]=aux;
            }
        }
    }
    while(OK2==0);
    //afisam numarul de fisiere si fisierele
    printf("%d",nr);
    for(int i=0; i<nr; i++)
    {
        printf(" %s",v[i]->info->id);
    }
    printf("\n");
    //eliberam memoria
    free(v);
}
//functia FREEARB care elibereaza memoria arborelui
void FREEARB(struct cuv_tree *p)
{
    if(p==NULL)
    {
        return;
    }
    for(int i=0; i<26; i++)
    {
        FREEARB(p->copii[i]);
    }
    struct file_ref *q=p->file_ref;
    while(q!=NULL)
    {
        struct file_ref *urm=q->next;
        free(q);
        q=urm;
    }
    free(p);
}
int main()
{
    //facem iesireea si intrarea sa corspunda fisierelor
    //search_index.in si search_index.out
    freopen("indexare.in", "r", stdin);
    freopen("indexare.out", "w", stdout);
    //declarare structuri
    struct file_node *files;
    struct cuv_tree *Arb;
    //citire numar de files
    int n;
    scanf("%d",&n);
    //initializari
    init_file(&files);
    cuv_tree_init(&Arb);
    //declaram string pentru a citi operatiile
    char string[11];
    for(int i=0; i<n; i++)
    {
        //citim operatia
        scanf("%s", string);
        //verificam ce fel de operatie e
        if(strcmp(string,"ADD")==0)
        {
            char id[101];
            int scor;
            int nr_cuv_total;
            char **cuv_cheie;
            char cuv[101];
            scanf("%s",id);
            scanf("%d",&scor);
            scanf("%d",&nr_cuv_total);
            cuv_cheie=malloc(sizeof(char *)*nr_cuv_total);
            for(int j=0; j<nr_cuv_total; j++)
            {
                scanf("%s",cuv);
                cuv_cheie[j]=malloc(strlen(cuv)+1);
                strcpy(cuv_cheie[j],cuv);
            }
            ADD(files,id,scor,Arb,nr_cuv_total,cuv_cheie);
            //eliberam memoria
            for(int j=0; j<nr_cuv_total; j++)
            {
                free(cuv_cheie[j]);
            }
            free(cuv_cheie);
        }
        if(strcmp(string,"DEL")==0)
        {
            char id[101];
            scanf("%s",id);
            DEL(files,id,Arb);
        }
        if(strcmp(string,"ADDKW")==0)
        {
            char id[101];
            char cuv[101];
            scanf("%s",id);
            scanf("%s",cuv);
            ADDKW(files,id,cuv,Arb);
        }
        if(strcmp(string,"DELKW")==0)
        {
            char id[101];
            char cuv[101];
            scanf("%s",id);
            scanf("%s",cuv);
            DELKW(files,id,cuv,Arb);
        }
        if(strcmp(string,"FIND")==0)
        {
            char cuv[101];
            scanf("%s",cuv);
            FIND(Arb,cuv);
        }
        if(strcmp(string,"TOPK")==0)
        {
            char cuv[101];
            int k;
            scanf("%s",cuv);
            scanf("%d",&k);
            TOPK(Arb,cuv,k);
        }
        if(strcmp(string,"PRINT")==0)
        {
            PRINT(Arb);
        }
        if(strcmp(string,"PREFIX")==0)
        {
            char pref[101];
            scanf("%s",pref);
            PREFIX(Arb,files,pref);
        }
    }
    //eliberare memorie
    struct file_node *p=files->next;
    while(p!=files)
    {
        struct file_node *urm=p->next;
        for(int i=0; i<p->info->nr_cuv; i++)
        {
            free(p->info->cuv_cheie[i]);
        }
        free(p->info->cuv_cheie);
        free(p->info->id);
        free(p->info);
        free(p);
        p=urm;
    }
    free(files);
    FREEARB(Arb);
    return 0;
}
