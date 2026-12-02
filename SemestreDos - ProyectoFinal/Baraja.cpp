#include "Baraja.h"
#include <algorithm> // Para shuffle
#include <random>    // Para random_device y mt19937

//Constructor del objeto Baraja.
Baraja::Baraja()
{
	crearCartas();
	revolverCartas();
}

//Metodo en el cual se crean todas las cartas del juego.
void Baraja::crearCartas()
{
	//Iteracion para la creacion de las 4 Plantas y 4 Abonos de cada color.
	for (size_t i = 0; i < 4; i++)
	{
		//Plantas
		pool.push_back(make_unique<Planta>("Amarillo"));
		pool.push_back(make_unique<Planta>("Azul"));
		pool.push_back(make_unique<Planta>("Rojo"));
		//Abonos
		pool.push_back(make_unique<Abono>("Amarillo"));
		pool.push_back(make_unique<Abono>("Azul"));
		pool.push_back(make_unique<Abono>("Rojo"));
	}

	//Iterciones para la creacion de los diferentes grados de Hongos. (Grados 1, 2 y 3)
	{
		//10 Hongos de grado 1.
		for (size_t i = 0; i < 10; i++)
		{
			pool.push_back(make_unique<Hongo>(1));
		}
		//5 Hongos de grado 2.
		for (size_t i = 0; i < 5; i++)
		{
			pool.push_back(make_unique<Hongo>(2));
		}
		//3 Hongos de grado 3.
		for (size_t i = 0; i < 3; i++)
		{
			pool.push_back(make_unique<Hongo>(3));
		}
	}

	//Iteracion para la creacion de los Fungicidas. (3 de cada color)
	for (size_t i = 0; i < 3; i++)
	{
		pool.push_back(make_unique<Fungicida>("Amarillo"));
		pool.push_back(make_unique<Fungicida>("Azul"));
		pool.push_back(make_unique<Fungicida>("Rojo"));
	}

	//Iteracion para la creacion de los Trucos.
	{
		//6 Trucos de accion 1 - TRASPLANTAR.
		for (size_t i = 0; i < 6; i++)
		{
			pool.push_back(make_unique<Truco>("Trasplantar", 1));
		}
		//3 Trucos de accion 2 - INTERCAMBIO DE JARDIN.
		for (size_t i = 0; i < 3; i++)
		{
			pool.push_back(make_unique<Truco>("Intercabio", 2));
		}
	}
}

//Metodo en el cual se desordenan las cartas.
void Baraja::revolverCartas()
{
	// Generador de números aleatorios
	random_device rd;
	mt19937 g(rd());

	// Mezcla las cartas en el vector
	shuffle(pool.begin(), pool.end(), g);
}

unique_ptr <Carta> Baraja::extraerCarta()
{
	if (!pool.empty()) {
		auto carta = move(pool.front()); // Mueve la primera carta de `pool`
		pool.erase(pool.begin());        // Elimina el primer elemento de `pool`
		return carta;                    // Retorna la carta movida
	}
	return nullptr;
}

//Metodo en el cual se muestra todo el pool.
void Baraja::mostrarPool()
{
	for (const auto& carta : pool) {
		carta->mostrarCarta();
	}
	cout << "\nCartas en el pool general: " << pool.size() << endl;
}