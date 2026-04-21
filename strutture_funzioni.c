#include "colori.h"
#include "strutture_funzioni.h"

void stampaIniziale(){
    printf(CYN" _   _                            _ _ _   _   _             _             _            _       \n"
              "| | | | __ _ _ __  _ __  _   _   | (_) |_| |_| | ___    ___| |_ _   _  __| | ___ _ __ | |_ ___ \n"
              "| |_| |/ _` | '_ \\| '_ \\| | | |  | | | __| __| |/ _ \\  / __| __| | | |/ _` |/ _ \\ '_ \\| __/ __|\n"
              "|  _  | (_| | |_) | |_) | |_| |  | | | |_| |_| |  __/  \\__ \\ |_| |_| | (_| |  __/ | | | |_\\__ \\\n"
              "|_| |_|\\__,_| .__/| .__/ \\__, |  |_|_|\\__|\\__|_|\\___|  |___/\\__|\\__,_|\\__,_|\\___|_| |_|\\__|___/\n"
              "            |_|   |_|    |___/                                                                 "RESET);
}

nodo_personaggio *creaNodoPersonaggio(Personaggio d) {
    nodo_personaggio *n = (nodo_personaggio *) malloc(sizeof(nodo_personaggio ));
    n->datipersonaggio = d;
    n->next = NULL;
    return n;
}

// Creazione di una lista vuota
listaPersonaggi *creaListaPersonaggi() {
    listaPersonaggi*l = (listaPersonaggi*) malloc(sizeof(listaPersonaggi ));
    l->head = NULL;
    l->tail = NULL;

    return l;
}

// Inserimento in testa
void inserisciInTestaPersonaggio(listaPersonaggi *l, nodo_personaggio *n) {
    if (l->head == NULL) {
        l->head = n;
        l->tail = n;
    } else{
        n->next = l->head;
        l->head = n;
    }
}

void leggiDataPersonaggio(FILE *fp, listaPersonaggi *l) {
    Personaggio * d = (Personaggio *) malloc(sizeof (Personaggio));

    fscanf( fp,"%d %d %d %d %s", &d->n_tipostacolo[0], &d->n_tipostacolo[1],
            &d->n_tipostacolo[2], &d->n_tipostacolo[3], d->nome);


    nodo_personaggio * n = creaNodoPersonaggio(*d);
    inserisciInTestaPersonaggio(l,n);
}

// Lettura tutte le parole da file e inserimento in testa alla lista
void leggiParoleFilePersonaggio(FILE *fp, listaPersonaggi *l) {
    for (int i = 0; i < MAX_GIOCATORI; ++i) {
        leggiDataPersonaggio( fp, l);
    }
}

nodocfu *creaNodoCFU(CartaCFU d) {
    nodocfu *n = (nodocfu *) malloc(sizeof(nodocfu));
    n->daticfu = d;
    n->nextcfu = NULL;
    return n;
}

listaCFU *creaListaCarteCFU() {
    listaCFU *l = (listaCFU *) malloc(sizeof(listaCFU ));
    l->head = NULL;
    l->tail = NULL;

    return l;
}

void inserisciInTestaCarteCFU(listaCFU *l, nodocfu *n) {
    if (l->head == NULL) {
        l->head = n;
        l->tail = n;
    } else{
        n->nextcfu = l->head;
        l->head = n;
    }
}

void leggiDataCarte(FILE *fp, listaCFU *l) {
    int n_carte;
    effettoCarta effetocarta;
    int cfu;
    char nome[NOME];

    fscanf( fp, "%d %d %d %[^\r]s ", &n_carte, &effetocarta, &cfu, nome);

    for (int i = INIZIO; i < n_carte; ++i) { //n carte = numero di carte da creare per riga
        CartaCFU *d = (CartaCFU *) malloc(sizeof(CartaCFU)); //creo la variabile

        d->effetocarta = effetocarta; //inserimento valore delle variabili all'interno del nodo
        d->CFU = cfu;
        strcpy(d->nomeCartaCFU, nome);

        nodocfu *n = creaNodoCFU(*d);
        inserisciInTestaCarteCFU(l, n);
    }

}

void leggiParoleFileCarteCFU(FILE *fp, listaCFU *l) {

    for (int i = INIZIO; i < CARTE_CFU; ++i) {
        leggiDataCarte( fp, l);
    }
}

void stampaListaCarteCFU(listaCFU *l) {
    nodocfu *aux = l->head;
    while (aux != NULL){
        printf("\n  %d %d %s ", aux->daticfu.effetocarta, aux->daticfu.CFU, aux->daticfu.nomeCartaCFU);
        aux = aux->nextcfu;
    }
}

nodo_ostacolo *creaNodoOstacolo(CarteOstacolo d){
    nodo_ostacolo *n = (nodo_ostacolo *) malloc(sizeof(nodo_ostacolo));
    n->datiostacolo = d;
    n->nexostacolo = NULL;
    return n;
}

listaOstacoli *creaListaOstacoli() {
    listaOstacoli *l = (listaOstacoli *) malloc(sizeof(listaOstacoli ));
    l->head = NULL;
    l->tail = NULL;

    return l;
}

void inserisciInTestaOstacoli(listaOstacoli *l, nodo_ostacolo *n) {
    if (l->head == NULL) {
        l->head = n;
        l->tail = n;
    } else{
        n->nexostacolo = l->head;
        l->head = n;
    }
}

void inserisciInCodaOstacoli(listaOstacoli *l, nodo_ostacolo *n) {
    if (l->head == NULL) {
        l->head = n;
        l->tail = n;
    } else {
        l->tail->nexostacolo = n;
        l->tail = n;
    }
}

nodo_ostacolo *rimuoviOstacoloInTesta(listaOstacoli *mazzo_ostacoli){
    nodo_ostacolo *p = NULL;
    p = mazzo_ostacoli->head;
    mazzo_ostacoli->head = mazzo_ostacoli->head->nexostacolo;
    p->nexostacolo = NULL;

    return p;
}

void leggiDataOstacoli(FILE *fp, listaOstacoli *l){
    TipoOstacolo enum_ostacolo[TIPO_STACOLI] = {STUDIO, SOPRAVVIVENZA, SOCIALE, ESAME};
    int n_carte;
    char trash;

    for (int j = INIZIO; j < TIPO_STACOLI ; ++j) {
        fscanf(fp, "%d", &n_carte);
        for (int i = INIZIO; i < n_carte; ++i) {
            CarteOstacolo *d = (CarteOstacolo *) malloc(sizeof(CarteOstacolo));
            //fscanf(fp, "%c", &trash); //legge \r presente nel file
            fscanf(fp, "%c", &trash); //legge \n presente nel file
            fscanf(fp, "%[^\n]s ", d->nomeCartaOstcolo); //legge la stringa fino allo \r(escluso)
            //fscanf(fp, "%c ", &trash);
            fscanf(fp, "%c ", &trash);
            fscanf(fp, "%[^\n]s ", d->descrizione);
            d->tipoostacolo = enum_ostacolo[j];
            inserisciInTestaOstacoli(l, creaNodoOstacolo(*d));
        }
    }
}

Giocatore *allocaGiocatore(int n_giocatori){

    Giocatore *giocatori = NULL;

    giocatori = (Giocatore *) calloc(n_giocatori, sizeof (Giocatore));

    if(giocatori == NULL){
        exit(-EXIT_FAILURE);
    }

    return giocatori;
}

/**inserisco i dati del giocatore all'interno del puntatore creato con la funzione "allocagiocatore".
 * con la variabile "len" conto la lunghezza della stringa.*/
void acquisisciGiocatore(Giocatore* giocatore, listaPersonaggi * listagiocatori){
    printf("\nInserimento nuovo giocatore\n");

    do {
        printf("\nInserisci nome: ");

        scanf(" %32[^\n]s", giocatore->nome);
    } while (strlen(giocatore->nome) == INIZIO);

    int len = INIZIO;
    nodo_personaggio * it = listagiocatori->head; //iteratore che si sposta per calcolare la lunghezza della lista
    while (it != NULL) {
        ++len;
        it = it->next;
    }

    int i_personaggio = rand() % len;
    nodo_personaggio * prev = NULL;
    it = listagiocatori->head;
    for (int i = INIZIO; i < i_personaggio; i++) {
        prev = it;
        it = it->next;
    }

    if (prev == NULL) {
        listagiocatori->head = it->next;
    } else
        prev->next = it->next;
    it->next = NULL;

    giocatore->personaggio = it->datipersonaggio;

    giocatore->CFUaccomulati = INIZIO;
    giocatore->listaCFU = creaListaCarteCFU();
    giocatore->listaistantanee = creaListaCarteCFU();
    giocatore->listaostacolo = creaListaOstacoli();
}

void stampaGiocatore(Giocatore giocatore){

    printf("\nNome giocatore: %s\n", giocatore.nome);
    printf("Personaggio assegnato: %s\n", giocatore.personaggio.nome);
}

int lunghezzaListaCFU(listaCFU *deck){
    int len = INIZIO;
    nodocfu *iteratore = deck->head;
    while (iteratore != NULL) {
        ++len;
        iteratore = iteratore->nextcfu;
    }

    return len;
}

/** creo una lista vuota dove all'intrno andranno le carte messe in ordine casuale, prese dalla lista del file di carte CFU.
 * con la variabile "len" calcolo la lunghezza della lista che contiene le carte CFU, genere un numero casuale entro i limiti
 * della lunghezza della lista. Il puntatore "it" si sposterà in base al numero generato casualmente e punterà  alla carta
 * da rimuovere, la carta verrà isolata, rimossa, e inserita nella testa della nuova lista.*/
void mischiaCarteCfu(listaCFU *deck){

    listaCFU *newdeck = creaListaCarteCFU();
    int len = lunghezzaListaCFU(deck);
    nodocfu * it = NULL;

    while (len > INIZIO) {
        int i_carta = rand() % len;
        nodocfu *prev = NULL;
        it = deck->head;
        for (int i = 0; i < i_carta; i++) {
            prev = it;
            it = it->nextcfu;
        }

        if (prev == NULL) {
            deck->head = it->nextcfu;
        } else
            prev->nextcfu = it->nextcfu;
        it->nextcfu = NULL;

        inserisciInTestaCarteCFU(newdeck, it);

        len --;
    }

    deck->head = newdeck->head;
    deck->tail = newdeck->tail;
    free(newdeck);
}

void mischiaCarteOstacolo(listaOstacoli *deck){
    listaOstacoli *newdeck = creaListaOstacoli();

    int len = INIZIO;
    nodo_ostacolo * it = deck->head; //iteratore che si sposta per calcolare la lunghezza della lista
    while (it != deck->tail) {
        ++len;
        it = it->nexostacolo;
    }
    while (len > INIZIO) {
        int i_carta = rand() % len; //genero l'indice della carta da rimuovere
        nodo_ostacolo *prev = NULL;
        it = deck->head;
        for (int i = INIZIO; i < i_carta; i++) {
            prev = it; //puntatore alla carta prima di rimuovere
            it = it->nexostacolo; //muovo il cursore fino alla carta da rimuovere
        }

        if (prev == NULL) { //modifico la testa, rimuovi la prima carta
            deck->head = it->nexostacolo;
        } else //modifico il next che va nel prossimo elemento della lista
            prev->nexostacolo = it->nexostacolo;
        it->nexostacolo = NULL;

        inserisciInTestaOstacoli(newdeck, it);

        len --;
    }

    deck->head = newdeck->head;
    deck->tail = newdeck->tail;
    free(newdeck);
}

nodocfu *pescaCFU(listaCFU *deck){
    nodocfu *it = deck ->head;
    deck->head = deck->head->nextcfu;

    it->nextcfu = NULL;

    return it;
}

/**pesco la carta, verifico se il nome appartiene alle carte istantanee e la assegno
     * alla mano nella listacarteistantanee altrimenti sempre nella mano listacfu */
void pescaCarte2(listaCFU *listaCarteCFU, Giocatore *giocatori, int n_giocatori){
    for (int i = INIZIO; i < n_giocatori; ++i) {
        for (int j = INIZIO; j < MANO; ++j) {
            nodocfu *cartapescata = pescaCFU(listaCarteCFU);
            if (verificacartaistantanea(cartapescata->daticfu.nomeCartaCFU)){
                inserisciInTestaCarteCFU(giocatori[i].listaistantanee, cartapescata);
            } else {
                inserisciInTestaCarteCFU(giocatori[i].listaCFU, cartapescata);
            }
        }
    }
}

const char *stringOfOstacolo(TipoOstacolo tipoOstacolo){

    switch (tipoOstacolo) { //stampo l'enumeraziione
        case STUDIO:
            return "STUDIO";
        case SOPRAVVIVENZA:
            return "SOPRAVVIVENZA";
        case SOCIALE:
            return "SOCIALE";
        case ESAME:
            return "ESAME";
    }
};

void stampaOstacolo(CarteOstacolo carta){

    printf("\n%s \n%s \n%s" , carta.nomeCartaOstcolo, carta.descrizione, stringOfOstacolo(carta.tipoostacolo) ); //stampo la carta
}

/**tolgo le carte dalla lista mano e le inserisce nella pila degli scarti**/
void scartaMano(listaCFU *mano, listaCFU *scarti){
    mano->tail->nextcfu = scarti->head;
    scarti->head = mano->head;

    mano->head = NULL;
    mano->tail = NULL;

}


/**Prima di giocare la carta verifico che il giocatore possiede almeno una carta punto da giocare grazie al ciclo while,
 * altrimenti metto le carte della mano nella lista scarti e ripesco fin quando il giocatore non ha almeno una carta punto,
 * se il mazzo è vuoto, cambio l'indirizzo di memoria della pila degli scarti con quelo del mazzo.
 * Calcolo la lunghezza della lista, faccio scegliere al giocatore un numero che sarà la carta scelta all'interno della lista "mano".
 * Punto alla carta da rimuovere, con "prev" punto alla carta scelta, se prev sarà NULL, sposto il puntatore della testa,
 * altrimenti modifico il next che va nel prossimo elemento della lista.*/
nodocfu *giocaCarte(listaCFU *manopunto, listaCFU *manoistantanee, listaCFU *mazzo, listaCFU *scarti){
    int len = lunghezzaListaCFU(manopunto);
    nodocfu *it = NULL; //iteratore che si sposta
    int n_cartascelta;
    listaCFU *prov;

    while (manopunto->head == NULL) {
        scartaMano(manoistantanee, scarti);

        if (mazzo->head == NULL) {
            prov = mazzo;
            mazzo = scarti;
            scarti = prov;
        }
        for (int j = INIZIO; j < MANO; ++j) {
            nodocfu *cartapescata = pescaCFU(mazzo);
            if (verificacartaistantanea(cartapescata->daticfu.nomeCartaCFU)){
                inserisciInTestaCarteCFU(manoistantanee, cartapescata);
            } else {
                inserisciInTestaCarteCFU(manopunto, cartapescata);
            }
        }

    }

    stampaListaCarteCFU(manopunto);

    len = lunghezzaListaCFU(manopunto);

    do {
        printf("\nQuale carta vuoi giocare: da 1 a %d", len);
        scanf("%d", &n_cartascelta);
    } while (n_cartascelta < EXIT_FAILURE || n_cartascelta > len);

    nodocfu *prev = NULL;
    it = manopunto->head;
    for (int i = INIZIO; i < n_cartascelta-EXIT_FAILURE; i++) { //faccio -1 altrimenti mi calcola la lista da 0 a 4
        prev = it; //puntatore alla carta prima di rimuovere
        it = it->nextcfu; //muovo il cursore fino alla carta da rimuovere
    }

    if (prev == NULL) { //modifico la testa, rimuovi la prima carta
        manopunto->head = it->nextcfu;
    } else //modifico il next che va nel prossimo elemento della lista
        prev->nextcfu = it->nextcfu;
    it->nextcfu = NULL;

    return it;
}

int lunghezzaListaOstacoli(listaOstacoli *l){
    int len = INIZIO;
    nodo_ostacolo *iteratore = l->head;
    while (iteratore != NULL) {
        ++len;
        iteratore = iteratore->nexostacolo;
    }

    return len;
}

void stampaOstacoliGiocatore(listaOstacoli *l){
    int len = lunghezzaListaOstacoli(l);

    nodo_ostacolo *temp = l->head;

    for (int i = INIZIO; i < len; ++i) {
        printf("\nCarte ostacolo: %s\n %d",temp->datiostacolo.nomeCartaOstcolo, temp->datiostacolo.tipoostacolo);

        temp = temp->nexostacolo;
    }
}

void stampaGiocatoreV2(Giocatore giocatore){

    printf("\n\nNome giocatore: %s", giocatore.nome);
    printf("\nPersonaggio: %s", giocatore.personaggio.nome);
    printf("\nCFU accomulati: %d", giocatore.CFUaccomulati);
    //stampaListaOstacoli(giocatore.listaostacolo);
    stampaOstacoliGiocatore(giocatore.listaostacolo);
}

/**verifico il nome della mano ritorna true se istantanea false se non lo e'**/
_Bool verificacartaistantanea (const char *nomecarta){
    return (strcmp("Usa ChatGPT", nomecarta) == INIZIO ||
            strcmp("Copia dal collega", nomecarta) == INIZIO ||
            strcmp("Scambio di esame", nomecarta) == INIZIO ||
            strcmp("Esame di recupero", nomecarta) == INIZIO ||
            strcmp("Snitcha il collega", nomecarta) == INIZIO);
}

nodocfu *giocaIstantanee(listaCFU *manoistantanee){
    int tasto = INIZIO;
    int len = lunghezzaListaCFU(manoistantanee);
    nodocfu *it = NULL; //iteratore che si sposta
    int n_cartascelta;

    if (manoistantanee->head != NULL){
        do {
            printf("\nVuoi giocare una carta istantanea? 1: SI, 2: NO");
            scanf("%d", &tasto);
        }while (tasto < EXIT_FAILURE || tasto > MIN_GIOCATORI);

        switch (tasto) {
            case EXIT_FAILURE:
                stampaListaCarteCFU(manoistantanee);

                do {
                    printf("\nQuale carta vuoi giocare: da 1 a %d", len);
                    scanf("%d", &n_cartascelta);
                } while (n_cartascelta < EXIT_FAILURE || n_cartascelta > len);

                nodocfu *prev = NULL;
                it = manoistantanee->head;
                for (int i = INIZIO; i < n_cartascelta-EXIT_FAILURE; i++) { //faccio -1 altrimenti mi calcola la lista da 0 a 4
                    prev = it; //puntatore alla carta prima di rimuovere
                    it = it->nextcfu; //muovo il cursore fino alla carta da rimuovere
                }

                if (prev == NULL) { //modifico la testa, rimuovi la prima carta
                    manoistantanee->head = it->nextcfu;
                } else //modifico il next che va nel prossimo elemento della lista
                    prev->nextcfu = it->nextcfu;
                it->nextcfu = NULL;
                break;

            case MIN_GIOCATORI:
                return NULL;
        }
    } else{
        printf("\nNon hai carte istantanee");
        return NULL;
    }
    return it;
}

int trovaPunteggioMin(nodocfu **cartagiocata, int n_giocatori){
    int min = cartagiocata[0]->daticfu.CFU;
    int i;
    for ( i = 1; i < n_giocatori; ++i) {
        if (cartagiocata[i]->daticfu.CFU < min){
            min = cartagiocata[i]->daticfu.CFU;
        }
    }
    return min;
}


int calcolaPunteggioGiocatore(nodocfu **cartagiocata) {
    int punteggio = 0;
    for (int i = 0; i < MANO; ++i) {
        punteggio += cartagiocata[i]->daticfu.CFU; // Aggiunge il punteggio della carta al punteggio totale
    }
    return punteggio;
}

int trovaPerdenteTurno(Giocatore *giocatori, int n_giocatori, nodocfu **cartagiocata, listaCFU *listaCarteCFU, listaCFU *deck_scarti) {
    if (giocatori == NULL || cartagiocata == NULL || listaCarteCFU == NULL || deck_scarti == NULL) {
        printf("Errore: puntatori non validi.\n");
        return -1;
    }

    int mincfu = trovaPunteggioMin(cartagiocata, n_giocatori);
    int conta = 0;
    _Bool perdenti[MAX_GIOCATORI] = {0};

    // Identifica i giocatori con il punteggio minimo
    for (int i = 0; i < n_giocatori; ++i) {
        if (cartagiocata[i]->daticfu.CFU == mincfu) {
            perdenti[i] = 1;
            conta++;
        }
    }

    // Se c'è un solo perdente, lo ritorna
    if (conta == 1) {
        for (int i = 0; i < n_giocatori; ++i) {
            if (perdenti[i]) {
                return i;
            }
        }
    }

    if (conta == n_giocatori) {
        printf(BRED"\nNon ci sono ne perdenti ne vincitori.\n"RESET);
        return -1;
    } else {
        // Logica dello spareggio per più perdenti
        int giocatori_senza_carte = 0;

        do {
            giocatori_senza_carte = 0;
            // Giocatori che partecipano allo spareggio
            for (int i = 0; i < n_giocatori; ++i) {
                if (perdenti[i]) {
                    if (giocatori[i].listaCFU != NULL && giocatori[i].listaCFU->head != NULL) { // Se il giocatore può giocare
                        printf("\nInizio dello spareggio per giocatore %d:\n", i);
                        stampaGiocatore(giocatori[i]);
                        cartagiocata[i] = giocaCarte(giocatori[i].listaCFU, giocatori[i].listaistantanee, listaCarteCFU, deck_scarti);
                        if (giocatori[i].listaCFU->head == NULL) { // Se il giocatore ha finito le carte
                            perdenti[i] = 0;
                            conta--;
                        }
                    } else {
                        giocatori_senza_carte++;
                    }
                }
            }

            // Controlla se ci sono più giocatori con lo stesso punteggio
            int nuovo_mincfu = trovaPunteggioMin(cartagiocata, n_giocatori);
            conta = 0;
            for (int i = 0; i < n_giocatori; ++i) {
                if (cartagiocata[i]->daticfu.CFU == nuovo_mincfu) {
                    perdenti[i] = 1;
                    conta++;
                } else {
                    perdenti[i] = 0;
                }
            }

            // Controlla se ci sono tre giocatori e due di loro hanno lo stesso punteggio più basso
            if (conta == 3) {
                int punteggio_giocatori[3] = {0};
                for (int i = 0; i < 3; ++i) {
                    punteggio_giocatori[i] = calcolaPunteggioGiocatore((nodocfu **) cartagiocata[i]);
                }
                if (punteggio_giocatori[0] == punteggio_giocatori[1] && punteggio_giocatori[1] == punteggio_giocatori[2]) {
                    perdenti[0] = 0;
                    perdenti[1] = 0;
                    perdenti[2] = 1;
                    conta = 1;
                }
            }
        } while (conta > 1 && giocatori_senza_carte < conta);

        // Dopo lo spareggio, identifica il nuovo perdente
        for (int i = 0; i < n_giocatori; ++i) {
            if (perdenti[i]) {
                return i; // Ritorna l'indice del perdente
            }
        }
    }
    return -1;
}



int trovaPunteggioMax(nodocfu **cartagiocata, int n_giocatori) {
    int max = cartagiocata[0]->daticfu.CFU;
    int i;
    for ( i = 1; i < n_giocatori; ++i) {
        if (cartagiocata[i]->daticfu.CFU > max){
            max = cartagiocata[i]->daticfu.CFU;
        }
    }
    return max;
}

void trovaVincitoreTurno(Giocatore *giocatori, int  n_giocatori, nodocfu **cartagiocata){
    int maxCFU = trovaPunteggioMax(cartagiocata, n_giocatori);

    for (int i = INIZIO; i < n_giocatori; ++i) {
        if (cartagiocata[i]->daticfu.CFU == maxCFU){
            giocatori[i].CFUaccomulati += maxCFU;
            stampaGiocatore(giocatori[i]);
        }
    }
}

/** funzione per assegnare i CFU ad ogni giocatore in base a quante carte ostacolo hanno accomulato, calcolo la lunghezza
 * della lista e assegno ai CFU accomulati*/
void contaCarteOstacolo(Giocatore *giocatori, int n_giocatori){
    int len = INIZIO;
    for (int i = INIZIO; i < n_giocatori; ++i) {
        len = lunghezzaListaOstacoli(giocatori[i].listaostacolo);
        giocatori[i].CFUaccomulati += len;
    }

}


void pescaCartePerRaggiungereCinque(listaCFU *mazzo, Giocatore *giocatori, int n_giocatori) {
    for (int i = INIZIO; i < n_giocatori; i++) {
        int totaleCarte = lunghezzaListaCFU(giocatori[i].listaCFU) + lunghezzaListaCFU(giocatori[i].listaistantanee);
        int carteDaPescare = MANO - totaleCarte; // Calcola quante carte mancano per arrivare a 5

        for (int j = INIZIO; j < carteDaPescare; j++) {

            nodocfu *cartaPescata = pescaCFU(mazzo); // Pesca la carta in cima al mazzo

            if (cartaPescata->daticfu.CFU > INIZIO) {
                // Se la carta pescata è una carta CFU, la aggiunge alla lista CFU del giocatore
                inserisciInTestaCarteCFU(giocatori[i].listaCFU, cartaPescata);
            } else {
                // Se la carta pescata è una carta istantanea, la aggiunge alla lista istantanee del giocatore
                inserisciInTestaCarteCFU(giocatori[i].listaistantanee, cartaPescata);
            }
        }
    }
}

/**Viene inizializzato un array contaTipologie per tenere traccia delle occorrenze di ogni tipo di ostacolo.
La funzione scorre la lista di ostacoli del giocatore e incrementa il contatore corrispondente al tipo di ogni ostacolo trovato.
Stampa il conteggio di occorrenze per ciascun tipo di ostacolo.
Viene inizializzata una variabile tipiDiversi per tenere traccia dei tipi diversi di ostacoli posseduti.
Viene controllato se ci sono tre tipi diversi di ostacoli, per determinare se il giocatore può rinunciare agli studi.
Viene anche considerata la presenza di eventuali carte jolly (tipo ESAME) nel calcolo.
Se il giocatore ha almeno tre tipi diversi di ostacoli o ha un numero sufficiente di jolly,
 la funzione restituisce true, altrimenti restituisce false.*/
bool rinunciaStudi(Giocatore giocatore) {
    int contaTipologie[TIPO_STACOLI] = {0};  // Array per contare le occorrenze di ogni TipoOstacolo
    nodo_ostacolo * carta = (nodo_ostacolo *) giocatore.listaostacolo->head;

    while (carta != NULL) {
        contaTipologie[carta->datiostacolo.tipoostacolo]++;
        carta = carta->nexostacolo;
    }

    for (int i = INIZIO; i < TIPO_STACOLI; i++)
        printf("%d ", contaTipologie[i]);
    printf("\n");

    int tipiDiversi = INIZIO, jolly = contaTipologie[ESAME];

    // Contiamo i tipi diversi e verifichiamo se ci sono tre uguali
    for (int i = 0; i < TIPO_STACOLI; ++i) {
        if (contaTipologie[i] > INIZIO) {
            tipiDiversi++;
            if (tipiDiversi == TIPI_DIVERSI)
                return true;
        }

        if (contaTipologie[i] + jolly >= TIPI_DIVERSI) {
            return true; // Abbiamo trovato tre carte uguali, non serve continuare
        }
    }


    return false;
}

void RimuoviGiocatori(Giocatore giocatori[], int *n_giocatori) {
    int i = INIZIO;
    while (i < *n_giocatori) {
        if (rinunciaStudi(giocatori[i])) {

            // Libera la memoria delle carte ostacolo del giocatore rimosso
            nodo_ostacolo * carta = (nodo_ostacolo *) giocatori[i].listaostacolo;
            while (carta != NULL) {
                nodo_ostacolo * temp = carta;
                carta = carta->nexostacolo;
                free(temp);
            }

            // Rimozione del giocatore spostando gli elementi successivi
            for (int j = i; j < *n_giocatori - EXIT_FAILURE; j++) {
                giocatori[j] = giocatori[j + EXIT_FAILURE];
            }
            (*n_giocatori)--;  // Decremento del numero dei giocatori
        } else {
            i++;
        }
    }
    if (*n_giocatori < MIN_GIOCATORI){
        for (int i = INIZIO; i < *n_giocatori; ++i) {
            printf(BHGRN"\nVincitore della partita:\t%s"RESET, giocatori[i].nome);
            exit(-EXIT_FAILURE);
        }

    }
}


void SalvaPartita(Giocatore *giocatori, int n_giocatori) {
    FILE *file = fopen("savegame.sav", "wb");
    if (!file) {
        perror("Errore nell'apertura del file");
        return;
    }

    // Scrive il numero di giocatori nel file
    fwrite(&n_giocatori, sizeof(int), 1, file);

    for (int i = 0; i < n_giocatori; i++) {
        // Salva il nome del giocatore
        fwrite(giocatori[i].nome, sizeof(giocatori[i].nome), 1, file);

        // Salva i CFU accumulati
        fwrite(&giocatori[i].CFUaccomulati, sizeof(giocatori[i].CFUaccomulati), 1, file);

        // Salva i dettagli del personaggio
        fwrite(&giocatori[i].personaggio, sizeof(giocatori[i].personaggio), 1, file);

        // Salva le liste degli ostacoli
        int lunghezzaListaOstacoli = 0;
        nodo_ostacolo *currentOstacolo = giocatori[i].listaostacolo->head;
        while (currentOstacolo) {
            lunghezzaListaOstacoli++;
            currentOstacolo = currentOstacolo->nexostacolo;
        }
        fwrite(&lunghezzaListaOstacoli, sizeof(int), 1, file);
        currentOstacolo = giocatori[i].listaostacolo->head;
        while (currentOstacolo) {
            fwrite(&currentOstacolo->datiostacolo, sizeof(CarteOstacolo), 1, file);
            currentOstacolo = currentOstacolo->nexostacolo;
        }
    }

    fclose(file);
}

void CaricaPartita(Giocatore **giocatori, int *n_giocatori) {
    FILE *file = fopen("savegame.sav", "rb");
    if (!file) {
        perror("Errore nell'apertura del file");
        return;
    }

    // Legge il numero di giocatori
    fread(n_giocatori, sizeof(int), 1, file);
    printf("Numero di giocatori caricati: %d\n", *n_giocatori); // Stampa di debug

    *giocatori = (Giocatore*)malloc(sizeof(Giocatore) * (*n_giocatori));
    if (*giocatori == NULL) {
        perror("Errore di allocazione memoria per i giocatori");
        fclose(file);
        return;
    }

    for (int i = 0; i < *n_giocatori; i++) {
        fread((*giocatori)[i].nome, sizeof((*giocatori)[i].nome), 1, file);
        printf("Giocatore %d: Nome: %s\n", i + 1, (*giocatori)[i].nome); // Stampa di debug

        fread(&((*giocatori)[i].CFUaccomulati), sizeof((*giocatori)[i].CFUaccomulati), 1, file);
        printf("Giocatore %d: CFU accumulati: %d\n", i + 1, (*giocatori)[i].CFUaccomulati); // Stampa di debug

        fread(&((*giocatori)[i].personaggio), sizeof((*giocatori)[i].personaggio), 1, file);

        int lunghezzaListaOstacoli;
        fread(&lunghezzaListaOstacoli, sizeof(int), 1, file);
        printf("Giocatore %d: Numero di ostacoli: %d\n", i + 1, lunghezzaListaOstacoli); // Stampa di debug

        (*giocatori)[i].listaostacolo = malloc(sizeof(listaOstacoli));
        (*giocatori)[i].listaostacolo->head = NULL;
        nodo_ostacolo *ultimoOstacolo = NULL;

        for (int j = 0; j < lunghezzaListaOstacoli; j++) {
            nodo_ostacolo *nuovoOstacolo = malloc(sizeof(nodo_ostacolo));
            fread(&(nuovoOstacolo->datiostacolo), sizeof(CarteOstacolo), 1, file);
            nuovoOstacolo->nexostacolo = NULL;

            if (j == 0) {
                (*giocatori)[i].listaostacolo->head = nuovoOstacolo;
                printf("Giocatore %d: Ostacolo %d: %s\n", i + 1, j + 1, nuovoOstacolo->datiostacolo.nomeCartaOstcolo); // Stampa di debug
            } else {
                ultimoOstacolo->nexostacolo = nuovoOstacolo;
            }
            ultimoOstacolo = nuovoOstacolo;
        }
        (*giocatori)[i].listaostacolo->tail = ultimoOstacolo;
    }

    fclose(file);
}

