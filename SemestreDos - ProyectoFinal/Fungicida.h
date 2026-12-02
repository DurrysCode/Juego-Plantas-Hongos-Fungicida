// Clase Fungicida.h
#pragma once
#include "Carta.h"
class Fungicida : public Carta
{
private:
	string color; // color del Fungicida

public:
	Fungicida(string color);

	void mostrarCarta() override;
	string getColor();
};

