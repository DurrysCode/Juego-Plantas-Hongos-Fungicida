// Clase Truco.h
#pragma once
#include "Carta.h"
class Truco : public Carta
{
private:
	string nombreAccion; //nombre de la accion de la carta Truco.(puede ser TRASPLANTAR o CAMBIO DE JARDIN)
	int accion; //Numero 1 para trasplantar y 2 para intercambiar jardin.

public:
	Truco(string nombreAccion, int accion);

	void mostrarCarta() override;
	int getAccion();
};

