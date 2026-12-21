#pragma once
#include "Funzione.h"
// Quali attributi e metodi deve avere la classe Bisezione?

// Attributi:
//  -  Intervallo di ricerca (iniziale e finale)
//  -  Funzione da analizzare (classe differente)
//  -  Precisione desiderata
//  -  Valore corrente dell'iterazione (i del ciclo while)

// Metodi:
//  -  Costruttore
//  -  Distruttore
//  -  Setter:
//     -setIntervalloIniziale
//     -setIntervalloFinale
//     -setFunzione
//     -setPrecisione
//     -setValoreMassimoIterazioni
//  -  startIteration(): metodo che avvia il ciclo while per la ricerca della radice
//  -  nextIteration(): metodo che esegue un passo del ciclo while per la ricerca della radice

class Bisezione {
	private:
		double a; // Estremo sinistro dell'intervallo
		double b; // Estremo destro dell'intervallo
		double precisioneRisulato; // Precisione desiderata del risultato
		int iterazione;
	public:
		Bisezione(double a, double b, double precisioneRisulato);
		bool startIteration(Funzione* funione, double a,double b, double precisioneRisultato);
		void nextIteration();
};