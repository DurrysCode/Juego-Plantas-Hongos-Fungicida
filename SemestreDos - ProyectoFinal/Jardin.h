#pragma once
#include "Planta.h"
#include "Hongo.h"
#include "Fungicida.h"
#include "Abono.h"
#include "Truco.h"
#include <vector>
#include <memory>
#include "Carta.h"

using namespace std;

class Jardin
{
private:
	int id;
	vector <unique_ptr<Carta>> jardin;

public:
	Jardin();

	void agregarCartas(unique_ptr<Carta> nuevaCarta);
	void setJardin(vector<unique_ptr<Carta>>&& nuevoJardin);
	void setId(int& indice);
	void mostrarJardin() const;
	vector<unique_ptr<Carta>>& getCartas();
	void eliminarPlanta(int indice);
};

