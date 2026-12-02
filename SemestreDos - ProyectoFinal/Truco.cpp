#include "Truco.h"

//Constructor del objeto Truco.
Truco::Truco(string nombreAccion, int accion): Carta("TRUCO"), nombreAccion(nombreAccion), accion(accion) {}

//Metodo en el cual se muestra la informacion del objeto Truco.
void Truco::mostrarCarta()
{
	Carta::mostrarCarta();
	cout << nombreAccion << endl;
}

int Truco::getAccion()
{
	return accion;
}