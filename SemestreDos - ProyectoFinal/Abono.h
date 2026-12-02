// Clase Abono.h
#pragma once
#include "Carta.h"

class Abono : public Carta
{
private:
	string color; //color del abono.

public:
	Abono(string color);

	void mostrarCarta() override;
	string getColor();
};

