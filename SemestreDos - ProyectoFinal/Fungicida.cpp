#include "Fungicida.h"

//Constructor del objeto Fungicida.
Fungicida::Fungicida(string color): Carta("FUNGICIDA"), color(color) {}

//Metodo en el cual se muestra la informacion del objeto fungicida.
void Fungicida::mostrarCarta()
{
	Carta::mostrarCarta();
	cout << color << endl;
}

//Metodo en el cual se retorna el color del Fungicida.
string Fungicida::getColor()
{
	return color;
}
