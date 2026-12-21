#include "pch.h"
#include "Secanti.h"

Secanti::Secanti(Funzione* funzione, double x0, double x1, double precisioneRisultato) {
	this->x0 = x0;
	this->x1 = x1;
	this->precisioneRisulato = precisioneRisultato;
	this->iterazione = 0;
	this->funzione = funzione;
	this->finito = false;
	this->fallito = false;
}

bool Secanti::startIteration(Funzione* funzione, double x0, double x1, double precisioneRisultato) {
	// Controllare se la funzione è valida
	Funzione* f = funzione;
	
	if (f == nullptr || !f->valida()) {
		this->finito = true;
		this->fallito = true;
		return false;
	}

	if (x0 == x1) {
		this->finito = true;
		this->fallito = true;
		return false;
	}

	this->finito = false;
	return true;

}

void Secanti::nextIteration() {
	if (this->finito || this->funzione == nullptr) {
		return;
	}

	this->iterazione++;
	double f0 = this->funzione->valuta(this->x0);
	double f1 = this->funzione->valuta(this->x1);

	if (f1 == f0) {
		this->finito = true;
		this->fallito = (f1 != 0);
		return;

	}

	double x2 = this->x1 - f1 * (this->x1 - this->x0) / (f1 - f0);
	if (!std::isfinite(x2)) {
		this->finito = true;
		this->fallito = true;
		return;
	}

	double distance = std::abs(x2 - this->x1);
	x0 = x1;
	x1 = x2;

	if (distance < this->precisioneRisulato || f->valuta(x1) == 0) {
		this->finito = true;
		return;
	}

	if (this->iterazione > 1000) {
		this->finito = true;
		this->fallito = true;
	}

	return;
}