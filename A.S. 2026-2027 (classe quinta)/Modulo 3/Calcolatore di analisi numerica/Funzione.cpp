#include "pch.h"
#include "Funzione.h"
#include <cmath>
#include <cctype>

Funzione::Funzione()
{
	testoFunzione = "";
	funzioneValida = false;
	codiceErrore = 0;
	valoreX = 0.0;
	posizioneErrore = 0;
}

Funzione::Funzione(std::string testo)
{
	funzioneValida = false;
	codiceErrore = 0;
	valoreX = 0.0;
	posizioneErrore = 0;
	impostaFunzione(testo);
}

bool Funzione::impostaFunzione(std::string testo)
{
	testoFunzione = testo;
	funzioneValida = false;

	valoreX = 1;
	calcola();

	funzioneValida = (codiceErrore == 0);
	return funzioneValida;
}

double Funzione::valuta(double x)
{
	if (!funzioneValida)
	{
		return std::nan("");
	}

	valoreX = x;
	return calcola();
}

bool Funzione::valida()
{
	return funzioneValida;
}

int Funzione::errore()
{
	return codiceErrore;
}

std::string Funzione::testo()
{
	return testoFunzione;
}

double Funzione::calcola()
{
	posizioneErrore = 0;
	codiceErrore = 0;
	double risultato = espressione();
	if (carattere() != '\0')
	{
		segnalaErrore(posizioneErrore);
	}
	return risultato;
}

double Funzione::espressione()
{
	double risultato = termine();
	while (carattere() == '+' || carattere() == '-')
	{
		char operazione = carattere();
		posizioneErrore++;
		double t = termine();
		if (operazione == '+')
			risultato += t;
		else
			risultato -= t;
	}
	return risultato;
}

double Funzione::termine()
{
	double risultato = segno();
	while (carattere() == '*' || carattere() == '/')
	{
		char operazione = carattere();
		posizioneErrore++;
		double s = segno();
		if (operazione == '*')
			risultato *= s;
		else
			risultato /= s;
	}
	return risultato;
}

double Funzione::segno()
{
	if (carattere() == '+')
	{
		posizioneErrore++;
		return potenza();
	}
	else if (carattere() == '-')
	{
		posizioneErrore++;
		return -potenza();
	}
	else
	{
		return potenza();
	}
}

double Funzione::potenza()
{
	double risultato = elemento();
	if (carattere() == '^')
	{
		posizioneErrore++;
		double e = potenza();
		risultato = std::pow(risultato, e);
	}
	return risultato;
}

double Funzione::elemento()
{
	char c = carattere();

	// Parentesi
	if (c == '(')
	{
		posizioneErrore++;
		double risultato = espressione();
		if (carattere() == ')')
		{
			posizioneErrore++;
			return risultato;
		}
		else
		{
			segnalaErrore(posizioneErrore);
			return 0.0;
		}
	}

	// Numero: 3 0.5 12.75
	if (std::isdigit((unsigned char)c) || c == '.')
	{
		return numero();
	}

	// Parola: x sin cos tan log exp
	if (std::isalpha((unsigned char)c))
	{
		size_t inizio = posizioneErrore;
		std::string nome = parola();

		if (nome == "x") return valoreX;
		if (nome == "pi") return 3.14159265358979323846;
		if (nome == "e") return std::exp(1.0);

		if (carattere()!= '(')
		{
			segnalaErrore(inizio);
			return 0.0;
		}
		posizioneErrore++;

		double arg = espressione();
		if (carattere() == ')')
		{
			posizioneErrore++;
			if (nome == "sin") return std::sin(arg);
			if (nome == "cos") return std::cos(arg);
			if (nome == "tan") return std::tan(arg);
			if (nome == "log") return std::log(arg);
			if (nome == "exp") return std::exp(arg);
			segnalaErrore(inizio);
			return 0.0;
		}
		else
		{
			segnalaErrore(posizioneErrore);
			return 0.0;
		}


	}

	// Nessun elemento valido trovato
	segnalaErrore(posizioneErrore);
	return 0;
}

double Funzione::numero()
{
	double valore = 0;
	bool almenoUnCifra = false;

	while (posizioneErrore < testoFunzione.length() && (std::isdigit((unsigned char)testoFunzione[posizioneErrore]) || testoFunzione[posizioneErrore] == '.'))
	{
		almenoUnCifra = true;
		if (testoFunzione[posizioneErrore] == '.')
		{
			posizioneErrore++;
			double decimale = 0.1;
			while (posizioneErrore < testoFunzione.length() && std::isdigit((unsigned char)testoFunzione[posizioneErrore]))
			{
				valore += (testoFunzione[posizioneErrore] - '0') * decimale;
				decimale *= 0.1;
				posizioneErrore++;
			}
			break;
		}
		else
		{
			valore = valore * 10 + (testoFunzione[posizioneErrore] - '0');
			posizioneErrore++;
		}
	}
	return valore;
}

std::string Funzione::parola()
{
	std::string risultato;
	while (posizioneErrore < testoFunzione.length() && std::isalpha((unsigned char)testoFunzione[posizioneErrore]))
	{
		risultato += testoFunzione[posizioneErrore];
		posizioneErrore++;
	}
	return risultato;
}

char Funzione::carattere()
{
	while (posizioneErrore < testoFunzione.length() && std::isspace((unsigned char)testoFunzione[posizioneErrore]))
	{
		posizioneErrore++;
	}
	if (posizioneErrore < testoFunzione.length())
	{
		return testoFunzione[posizioneErrore];
	}
	else
	{
		return '\0';
	}
}

void Funzione::segnalaErrore(size_t posizione)
{
	if (codiceErrore == 0)
	{
		codiceErrore = 1; // Errore di sintassi
		posizioneErrore = posizione;
	}
}