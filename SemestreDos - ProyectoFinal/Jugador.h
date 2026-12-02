#pragma once
#include <iostream>
#include "Jardin.h"
#include "Carta.h"
#include "Jardin.h"
#include <vector>
#include <memory>

using namespace std;

class Jugador
{
private:
	int id;
	string nombre;
	Jardin jardin;
	vector <unique_ptr<Carta>> mano;

public:
	Jugador(int id, string nombre);
	void agregarCartaMano(unique_ptr<Carta>& nuevaCarta);
	void mostrarMano();
	string getNombre();
	void agregarCartaAJardin(unique_ptr<Carta>& nuevaCarta);
	bool verificarVictoria();
	void mostrarJardin();
	vector<unique_ptr<Carta>>& getMano();
	Jardin& getJardin();
};

