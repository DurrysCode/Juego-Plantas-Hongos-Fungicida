// Clase Hongo.h
#pragma once
#include <iostream>
#include "Carta.h"

using namespace std;

class Hongo : public Carta
{
private:
	int grado; //Grado del Hongo puede ser 1, 2 o 3.(cada numero tiene una accion diferente)

public:
	Hongo(int grado);

	void mostrarCarta() override;
	int getGrado();
};