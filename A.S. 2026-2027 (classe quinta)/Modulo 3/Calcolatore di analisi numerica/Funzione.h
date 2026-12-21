#pragma once
#include <string>
class Funzione
{
public:
	Funzione();
	Funzione(std::string testo);

	bool impostaFunzione(std::string testo);
	double valuta(double x);
	bool valida();
	int errore();
	std::string testo();

private:
	std::string testoFunzione;
	bool funzioneValida;
	int codiceErrore;
	double valoreX;
	size_t posizioneErrore;

	double calcola();
	double espressione();
	double termine();
	double segno();
	double potenza();
	double elemento();
	double numero();
	std::string parola();

	char carattere();
	void segnalaErrore(size_t posizione);
};