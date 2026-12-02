#include "Jugador.h"

// Constructor del objeto Jugador.
Jugador::Jugador(int id, string nombre) : id(id), nombre(nombre) {}

// Método en el cual se agregan cartas en la mano del jugador.
void Jugador::agregarCartaMano(unique_ptr<Carta>& nuevaCarta) {
	if (mano.size() < 4) {
		mano.push_back(move(nuevaCarta));
	}
	else {
		cout << "No se puede tener más de 4 cartas en la mano! - Jugador.cpp (agregarCartaMano)" << endl;
	}
}

// Método en el cual se verifica la victoria.
bool Jugador::verificarVictoria() {
	int plantasRojas = 0;
	int plantasAmarillas = 0;
	int plantasAzules = 0;

	for (const auto& carta : jardin.getCartas()) {
		if (Planta* planta = dynamic_cast<Planta*>(carta.get())) {
			// Verificar el color y si la planta tiene abono
			if (planta->getColor() == "Rojo" && planta->tieneAbono()) {
				plantasRojas++;
			}
			else if (planta->getColor() == "Amarillo" && planta->tieneAbono()) {
				plantasAmarillas++;
			}
			else if (planta->getColor() == "Azul" && planta->tieneAbono()) {
				plantasAzules++;
			}
		}
	}

	// Condición de victoria: una planta de cada color y todas con abono
	return (plantasRojas >= 1 && plantasAmarillas >= 1 && plantasAzules >= 1);
}

// Método en el cual se muestra la mano del jugador.
void Jugador::mostrarMano() {
	int indice = 1;
	for (const auto& carta : mano) {
		cout << "\nCarta #" << indice;
		carta->mostrarCarta();
		indice++;
	}
}

// Método para obtener una referencia a la mano del jugador.
vector<unique_ptr<Carta>>& Jugador::getMano() {
	return mano;
}

// Método en el cual se guarda una carta en el jardín del jugador.
void Jugador::agregarCartaAJardin(unique_ptr<Carta>& nuevaCarta) {
	if (nuevaCarta != nullptr) {
		jardin.agregarCartas(move(nuevaCarta)); 
	}
}

// Método en el cual se imprime el jardín.
void Jugador::mostrarJardin() {
	const auto& jardinJugador = jardin.getCartas();
	if (!jardinJugador.empty()) {
		int indice = 1;
		for (const auto& carta : jardinJugador) {
			cout << "\nCarta #" << indice;
			carta->mostrarCarta();
			indice++;
		}
	}
	else {
		cout << "JARDIN VACIO" << endl;
	}
}

// Método para obtener el nombre del jugador.
string Jugador::getNombre() {
	return nombre;
}

Jardin& Jugador::getJardin() 
{
	return jardin;
}
