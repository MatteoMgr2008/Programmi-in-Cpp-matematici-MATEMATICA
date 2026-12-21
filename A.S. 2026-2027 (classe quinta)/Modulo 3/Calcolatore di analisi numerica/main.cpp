#include "Bisezione.h"
#include "Funzione.h"
#include <iostream>
using namespace std;

int main() {   //"x^2 - 4"
	Funzione funzione("e^x+x"); // Esempio di funzione
	Bisezione bisezione(&funzione, -3, 0, 0.001); // Intervallo iniziale [-3, 3] e precisione desiderata 0.001

	// Controllo se funzione è valida e se l'intervallo scelto è corretto
	if (!bisezione.startIteration(&funzione, -3, 3, 0.001)) {
		cout << "Errore: La funzione non è valida o l'intervallo non contiene una radice." << std::endl;
		return 1; // Esci con un codice di errore
	}
	while(!bisezione.getFinito()) {
		bisezione.nextIteration();
	}

	cout << "La radice approssimata è: " << bisezione.getC() << std::endl;
	return 0;
}