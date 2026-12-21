#include "Bisezione.h"
#include "iostream"

Bisezione::Bisezione(Funzione* funzione,double a, double b, double precisioneRisultato) {
	this->a = a;
	this->b = b;
	this->c = (a + b) / 2;
	this->precisioneRisulato = precisioneRisultato;
	this->iterazione = 0;
	this->funzione = funzione;
}

// Implementazione del metodo startIteration
bool Bisezione::startIteration(Funzione* funzione, double a, double b, double precisioneRisultato) {
	

	// Controllare se la funzione è valida
	if (!funzione->valida()) {
		this->finito = true;
		return false;
	}
	return true;

	// Controllo se l'intervallo scelto è valido (Teorema degli zeri: f(a) * f(b) < 0)
	if (funzione->valuta(a) * funzione->valuta(b) >= 0) {
		// L'intervallo non contiene una radice
		return false;
	}

	this->finito = false;
	return true;
}

// Implementazione del metodo nextIteration
void Bisezione::nextIteration() {
	
	if (finito || this->funzione == nullptr) {
		return;
	}

	// Calcolare il punto medio dell'intervallo
	this->c = (this->a + this->b) / 2;
	this->iterazione++;

	double fc = this->funzione->valuta(this->c);

	if (fc == 0){
		finito = true;
		return;
	}

	// Controllare quale metà dell'intervallo contiene la radice
	if (this->funzione->valuta(this->a) * fc < 0) {
		this->b = this->c; // La radice è nell'intervallo [a, c]
	}
	else {
		this->a = this->c; // La radice è nell'intervallo [c, b]
	}

	// Mi fermo se la precisione desiderata è stata raggiunta

	if (this->b - this->a / 2 < this->precisioneRisulato) {
		this->finito = true;
	}

}