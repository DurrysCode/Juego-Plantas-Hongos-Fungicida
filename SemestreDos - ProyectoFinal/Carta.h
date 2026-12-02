// Clase Carta.h
#pragma once
#include <iostream>

using namespace std;

class Carta
{
protected:
	string nombre; //nombre del tipo de carta

public:
	Carta(string nombre);

	virtual void mostrarCarta();
	virtual ~Carta() = default;
};

