#pragma once
#include "Baraja.h"
#include "Jugador.h"
#include <string>

class IniciarJuego
{
private:
	int jugadores;
	Baraja barajaGeneral;
	struct NodoTurnos
	{
		Jugador jugador;
		NodoTurnos* siguiente;
		NodoTurnos(int id, const string& nombre) : jugador(id, nombre), siguiente(nullptr) {}
	};
	NodoTurnos* inicio;
	NodoTurnos* turnoActual;

public:
	IniciarJuego();
	bool verificarVictoria();
	void iniciarRonda();
	void mostrarMano();
	void menuTurnoActual();
	void mostrarBarajaGeneral();
	void configurarJuego();
	void crearJugadores();
	void repartirCartas();
	void mostrarTodosLosJardines();
	//void mostrarManos();
};

