#ifndef IGOR_DEROSAS_66474_STRUTTURE_FUNZIONI_H
#define IGOR_DEROSAS_66474_STRUTTURE_FUNZIONI_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "colori.h"
#include <stdbool.h>

#define MAX_GIOCATORI 4
#define MIN_GIOCATORI 2
#define NOME 32
#define DESCRIZIONE_CARTA 128
#define TIPO_STACOLI 4
#define TIPI_DIVERSI 3
#define CARTE_CFU 24
#define MANO 5
#define MAX_CFU 60
#define INIZIO 0

typedef enum {NESSUNO, SCARTAP, RUBA, SCAMBIADS, SCARTAE, SCARTAC, SCAMBIAP, DOPPIONE, SBIRCIA,
    SCAMBIAC, ANNULLA, AUMENTA, DIMINUISCI, INVERTI, SALVA, DIROTTA} effettoCarta;

/**Definizione della struttura per una carta CFU*/
typedef struct {
    char nomeCartaCFU[NOME];
    effettoCarta effetocarta;
    int CFU;
} CartaCFU;

struct NodoCFU {
    CartaCFU daticfu;
    struct NodoCFU* nextcfu;
};

typedef struct NodoCFU nodocfu;

typedef struct {
    nodocfu *head;
    nodocfu *tail;
} listaCFU;

typedef enum {STUDIO, SOPRAVVIVENZA, SOCIALE, ESAME} TipoOstacolo;

/**Definizione della struttura per una carta Ostacolo*/
typedef struct {
    char nomeCartaOstcolo[NOME];
    char descrizione[DESCRIZIONE_CARTA];
    TipoOstacolo tipoostacolo;
} CarteOstacolo;

struct NodoOstacolo{
    CarteOstacolo datiostacolo;
    struct NodoOstacolo* nexostacolo;
};

typedef struct NodoOstacolo nodo_ostacolo;

typedef struct {
    nodo_ostacolo *head;
    nodo_ostacolo *tail;
} listaOstacoli;

/**Definizione della struttura per un personaggio*/
typedef struct {
    char nome[NOME];
    int n_tipostacolo[TIPO_STACOLI];
}Personaggio;

struct NodoPersonaggio{
    Personaggio datipersonaggio;
    struct NodoPersonaggio *next;
};
typedef struct NodoPersonaggio nodo_personaggio;

typedef struct {
    nodo_personaggio *head;
    nodo_personaggio *tail;
} listaPersonaggi;

/**Definizione della struttura per un personaggio*/
typedef struct giocatore{
    char nome[NOME];  // Nome utente (32 caratteri)
    Personaggio personaggio;
    int CFUaccomulati;  // Numero di CFU accumulati
    listaCFU *listaCFU; // Lista di carte CFU
    listaCFU *listaistantanee;
    listaOstacoli *listaostacolo; // Lista di carte ostacolo
} Giocatore;

void stampaIniziale();

nodo_personaggio *creaNodoPersonaggio(Personaggio d);
listaPersonaggi *creaListaPersonaggi();
void inserisciInTestaPersonaggio(listaPersonaggi *l, nodo_personaggio *n);
void leggiDataPersonaggio(FILE *fp, listaPersonaggi *l);
void leggiParoleFilePersonaggio(FILE *fp, listaPersonaggi *l);
//void stampaListaPersonaggi(listaPersonaggi *l);

nodocfu *creaNodoCFU(CartaCFU d);
listaCFU *creaListaCarteCFU();
void inserisciInTestaCarteCFU(listaCFU *l, nodocfu *n);
void leggiDataCarte(FILE *fp, listaCFU *l);
void leggiParoleFileCarteCFU(FILE *fp, listaCFU *l);
void stampaListaCarteCFU(listaCFU *l);

nodo_ostacolo *creaNodoOstacolo(CarteOstacolo d);
listaOstacoli *creaListaOstacoli();
void inserisciInTestaOstacoli(listaOstacoli *l, nodo_ostacolo *n);
void inserisciInCodaOstacoli(listaOstacoli *l, nodo_ostacolo *n);
nodo_ostacolo *rimuoviOstacoloInTesta(listaOstacoli *mazzo_ostacoli);
void leggiDataOstacoli(FILE *fp, listaOstacoli *l);
//void stampaListaOstacoli(listaOstacoli *l);

Giocatore *allocaGiocatore(int n_giocatori);
void acquisisciGiocatore(Giocatore* giocatore, listaPersonaggi * listapersonaggi);
void stampaGiocatore(Giocatore giocatore);
void stampaGiocatoreV2(Giocatore giocatore);
void stampaOstacoliGiocatore(listaOstacoli *l);

int lunghezzaListaCFU(listaCFU *deck);
int lunghezzaListaOstacoli(listaOstacoli *l);
void mischiaCarteCfu(listaCFU *deck);
void mischiaCarteOstacolo(listaOstacoli *deck);
nodocfu *pescaCFU(listaCFU *deck);
void pescaCarte2(listaCFU *listaCarteCFU, Giocatore *giocatori, int n_giocatori);

const char *stringOfOstacolo(TipoOstacolo tipoOstacolo);
void stampaOstacolo(CarteOstacolo carta);

void scartaMano(listaCFU *mano, listaCFU *scarti);
nodocfu *giocaCarte(listaCFU *manopunto, listaCFU *manoistantanee, listaCFU *mazzo, listaCFU *scarti);

_Bool verificacartaistantanea (const char *nomecarta);

nodocfu *giocaIstantanee(listaCFU *manoistantanee);

int trovaPunteggioMin(nodocfu **cartagiocata, int n_giocatori);
int calcolaPunteggioGiocatore(nodocfu **cartagiocata);
int trovaPerdenteTurno(Giocatore *giocatori, int  n_giocatori, nodocfu **cartagiocata, listaCFU *listaCarteCFU, listaCFU *deck_scarti);
int trovaPunteggioMax(nodocfu **cartagiocata, int n_giocatori);
void trovaVincitoreTurno(Giocatore *giocatori, int  n_giocatori, nodocfu **cartagiocata);

void contaCarteOstacolo(Giocatore *giocatori, int n_giocatori);
void pescaCartePerRaggiungereCinque(listaCFU *mazzo, Giocatore *giocatori, int n_giocatori);

bool rinunciaStudi(Giocatore giocatore);
void RimuoviGiocatori(Giocatore giocatori[], int *n_giocatori);
void SalvaPartita(Giocatore *giocatori, int n_giocatori);
void CaricaPartita(Giocatore **giocatori, int *n_giocatori);

#endif //IGOR_DEROSAS_66474_STRUTTURE_FUNZIONI_H
