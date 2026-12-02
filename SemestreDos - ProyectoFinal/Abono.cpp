#include "Abono.h"

//Constructor del objeto Abono.
Abono::Abono(string color) : Carta("ABONO"), color(color) {}

//Metodo en el cual se muestra la informacion del objeto Abono.
void Abono::mostrarCarta()
{
	Carta::mostrarCarta();
	cout << color << endl;
}

//Metodo en el cual se returna el color de tipo string.
string Abono::getColor()
{
	return color;
}