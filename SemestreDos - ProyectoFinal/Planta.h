// Clase Planta.h
#pragma once
#include <iostream>
#include "Carta.h"

using namespace std;

class Planta : public Carta
{
private:
	string color; //Puede ser amarilla, roja, azul.
	int fungicida; //numero de fungicidas sobre la carta
	bool abono; //Si tiene abono del mismo color que la carta es true de lo contrario false

public:
	Planta(const string& color);

	void mostrarCarta() override;
	bool tieneAbono();
	void mostrarAbono();
	string getColor();
	void aplicarAbono();
	void aplicarFungicida();
	void eliminarFungicida();
	int getFungicida();
};

