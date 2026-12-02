#include "Planta.h"

//Constructor del objeto Planta.
Planta::Planta(const string& color) : Carta("PLANTA"), color(color), abono(false), fungicida(0) {}

bool Planta::tieneAbono()
{
	if (abono != false)
	{
		return true;
	}
	else
	{
		return false;
	}
}

//Metodo para verificar si posee una cvarta de abono en la Planta.
void Planta::mostrarAbono()
{
	if (abono != false)
	{
		cout << "Abonada" << endl;
	}
	else
	{
		cout << "Sin abono" << endl;
	}
}

//Metodo en el cual se muestra la informacion del objeto Planta.
void Planta::mostrarCarta() 
{
	Carta::mostrarCarta();
	cout << color << endl;
	mostrarAbono();
	cout << "Fungicidas: " << fungicida << endl;
}

//Metodo en el cual se retorna el color de tipo string.
string Planta::getColor()
{
	return color;
}

//Metodo en el cual se le aplica el abono a la planta.
void Planta::aplicarAbono()
{
	abono = true;
}

//Funcion en el cual se aplican los fungicidas
void Planta::aplicarFungicida()
{
	if (fungicida == 2)
	{
		cout << "Ya tiene el maximo de fungicidas" << endl;
	}
	else
	{
		fungicida++;
	}
}

//Funcion en el cual se remueve los fungicidas de la Planta
void Planta::eliminarFungicida()
{
	fungicida = 0;
}

//Metodo en el cual se obtiene el numero de los fungicidas
int Planta::getFungicida()
{
	return fungicida;
}