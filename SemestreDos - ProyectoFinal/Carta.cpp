#include "Carta.h"

using namespace std;

Carta ::Carta(string nombre) : nombre(nombre) {}

void Carta :: mostrarCarta()
{
	cout << endl << nombre <<": " << endl;
}