#include "Hongo.h"

using namespace std;

//Constructor del objeto Hongo.
Hongo :: Hongo(int grado) : Carta("HONGO"), grado(grado) {}

//Metodo en el cual se muestra la informacion del objeto Planta.
void Hongo::mostrarCarta()
{
	Carta::mostrarCarta();
	cout << "Grado: " << grado << endl;
}

int Hongo::getGrado()
{
	return grado;
}