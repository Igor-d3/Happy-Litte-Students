#include "strutture_funzioni.h"
#include "colori.h"

int main() {
    srand(time(NULL));
    FILE *file_personaggio = NULL;
    FILE *file_carteostacolo = NULL;
    FILE *fileCarteCFU = NULL;
    int scelta;
    listaPersonaggi *lista_personaggi = creaListaPersonaggi();
    listaCFU *listaCarteCFU = creaListaCarteCFU();
    listaOstacoli *lista_ostacoli = creaListaOstacoli();
    int n_giocatori;
    Giocatore *giocatori=NULL;
    nodo_ostacolo  *board = NULL;
    int turni = INIZIO;
    int interrupt = EXIT_FAILURE;
    int tasto = INIZIO;
    nodocfu *cartegiocate[MAX_GIOCATORI];
    listaCFU *deck_scarti = creaListaCarteCFU();
    int perdente = INIZIO;
    int contaVincitori = INIZIO;

    stampaIniziale();

    file_personaggio = fopen("personaggi.txt", "r");
    if (file_personaggio == NULL) {
        printf("\nErrore nell'apertura del file");
        exit(EXIT_FAILURE);
    }

    fileCarteCFU = fopen("carte.txt", "r");
    if (fileCarteCFU == NULL) {
        printf("\nErrore nell'apertura del file");
        exit(EXIT_FAILURE);
    }

    file_carteostacolo = fopen("ostacoli.txt", "r");
    if (file_carteostacolo == NULL) {
        printf("\nErrore nell'apertura del file");
        exit(EXIT_FAILURE);
    }

    leggiParoleFilePersonaggio(file_personaggio, lista_personaggi);
    fclose(file_personaggio);

    leggiParoleFileCarteCFU(fileCarteCFU, listaCarteCFU);
    fclose(fileCarteCFU);

    leggiDataOstacoli(file_carteostacolo, lista_ostacoli);
    fclose(file_carteostacolo);

    do {
        printf(BLU"\n[1] Inizia nuova partita\n[2] Carica partita\n[3] Chiudi gioco\n"RESET);
        scanf("%d", &scelta);
    }while(scelta < 1 || scelta > 3);

    switch(scelta){
        case 1:
            do {
                printf("\n\nInserisci numero di giocatori da 2 a 4: ");
                scanf("%d", &n_giocatori);
            } while (n_giocatori < MIN_GIOCATORI || n_giocatori > MAX_GIOCATORI);

            giocatori = allocaGiocatore(n_giocatori);

            for (int i = INIZIO; i < n_giocatori; ++i) {
                acquisisciGiocatore(&giocatori[i], lista_personaggi);
                stampaGiocatore(giocatori[i]);
            }
            mischiaCarteCfu(listaCarteCFU);

            mischiaCarteOstacolo(lista_ostacoli);

            pescaCarte2(listaCarteCFU, giocatori, n_giocatori);
            break;
        case 2:
            mischiaCarteCfu(listaCarteCFU);

            CaricaPartita(&giocatori,&n_giocatori);
            for (int i = INIZIO; i < n_giocatori; ++i) {
                giocatori[i].listaCFU = creaListaCarteCFU();
                giocatori[i].listaistantanee = creaListaCarteCFU();
                stampaGiocatore(giocatori[i]);
            }
            pescaCarte2(listaCarteCFU, giocatori, n_giocatori);
            break;
        case 3:
            exit(-EXIT_FAILURE);
    }


    //creo il ciclo di gioco
    while (interrupt != INIZIO || contaVincitori > INIZIO) {
        SalvaPartita(giocatori,n_giocatori);
        board = rimuoviOstacoloInTesta(lista_ostacoli);

        turni++;
        printf("\nTurno: %d", turni);

        stampaOstacolo(board->datiostacolo);

        for (int i = INIZIO; i < n_giocatori && interrupt != INIZIO; ++i) {

            stampaGiocatoreV2(giocatori[i]);

            do {
                printf("\n\nScegli cosa fare: \n1 gioca carta CFU\n2 Controlla stato giocatori\n0 Esci dalla partita\n");
                scanf("%d", &tasto);
            } while (tasto < INIZIO || tasto > MIN_GIOCATORI);

            switch (tasto) {
                case MIN_GIOCATORI:
                    for (int j = INIZIO; j < n_giocatori; ++j) {
                        if (j != i) {
                            printf("\nDati giocatore:\t%s", giocatori[j].nome);
                            printf("\nStampa CFU:\t%d", giocatori[j].CFUaccomulati);
                            stampaOstacoliGiocatore(giocatori[j].listaostacolo);

                        }

                    }
                case EXIT_FAILURE:
                    cartegiocate[i] = giocaCarte(giocatori[i].listaCFU, giocatori[i].listaistantanee, listaCarteCFU, deck_scarti ); //visualizzo solo le carte CFU

                    break;
                case INIZIO:
                    interrupt = tasto;
            }
        }

        if (interrupt == EXIT_FAILURE) {

            for (int i = INIZIO; i < n_giocatori; ++i) {
                stampaGiocatore(giocatori[i]);
                giocaIstantanee(giocatori[i].listaistantanee);
            }

            printf(BGRN"\nil vincitore del %d turno:" RESET, turni);
            trovaVincitoreTurno(giocatori, n_giocatori, cartegiocate);

            perdente = trovaPerdenteTurno(giocatori, n_giocatori, cartegiocate, listaCarteCFU, deck_scarti);

            if (perdente >= INIZIO) {

                nodo_ostacolo *provv = board;
                board = NULL;
                inserisciInTestaOstacoli(giocatori[perdente].listaostacolo, provv);

                printf(BRED"\nil perdente del %d turno:"RESET, turni);
                stampaGiocatore(giocatori[perdente]);

            } else {
                inserisciInCodaOstacoli(lista_ostacoli, board);
            }

            contaCarteOstacolo(giocatori, n_giocatori);

            pescaCartePerRaggiungereCinque(listaCarteCFU, giocatori, n_giocatori);

            RimuoviGiocatori(giocatori, &n_giocatori);

            for (int i = INIZIO; i < n_giocatori; ++i) {
                if (giocatori[i].CFUaccomulati >= MAX_CFU){
                    contaVincitori++;
                    printf(BHGRN"\n%d vincitore della partita:\t%s"RESET, i+EXIT_FAILURE, giocatori[i].nome);
                }
            }
        }
    }
    return INIZIO;
}

