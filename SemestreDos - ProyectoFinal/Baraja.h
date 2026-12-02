#pragma once
#include <iostream>
#include <vector>
#include <memory>
#include "Carta.h"
#include "Planta.h"
#include "Abono.h"
#include "Hongo.h"
#include "Fungicida.h"
#include "Truco.h"

using namespace std;
class Baraja
{
private:
	vector <unique_ptr<Carta>> pool;

public:
	Baraja();

	void crearCartas();
	void revolverCartas();
	void mostrarPool();
	unique_ptr<Carta> extraerCarta();
};

