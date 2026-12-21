#pragma once
#include "Funzione.h"
class Secanti{
private:
	Funzione* funzione; // Puntatore alla funzione da analizzare
	double x0; // Primo punto iniziale
	double x1; // Secondo punto iniziale
	double x2; // Punto calcolato nella prossima iterazione
	double precisioneRisulato; // Precisione desiderata del risultato
	bool finito;
	bool fallito;
	int iterazione;

public:
	Secanti(Funzione* funzione, double x0, double x1, double precisioneRisultato);
	bool startIteration(Funzione* funzione, double x0, double x1, double precisioneRisultato);
	void nextIteration();
	bool getFinito() { return finito; }
	double getX2() { return x2; 
};
