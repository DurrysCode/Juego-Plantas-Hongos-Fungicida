#include "Jardin.h"

// Constructor para el objeto Jardin.
Jardin::Jardin() {}

// Método en el cual se agregan nuevas cartas al jardin.
void Jardin::agregarCartas(unique_ptr<Carta> nuevaCarta) {
	jardin.push_back(std::move(nuevaCarta));  // Usar std::move para transferir la carta al jardín
}

// Método en el cual se retorna una referencia constante al vector de cartas en el jardín.
vector<unique_ptr<Carta>>& Jardin::getCartas(){
	return jardin;
}

// Función en la cual se cambia el contenido de `jardin` por un nuevo vector de cartas.
void Jardin::setJardin(vector<unique_ptr<Carta>>&& nuevoJardin) {
	jardin = std::move(nuevoJardin);  // Mover el nuevo jardín al actual
}

// Función en la cual se asigna el ID.
void Jardin::setId(int& indice) {
	this->id = indice;
}

// Método en el cual se muestra las cartas del jardín.
void Jardin::mostrarJardin() const{
	for (const auto& carta : jardin) {
		carta->mostrarCarta();
	}
}

//Metodo en el cual se elimina una planta del jardin segun sea su posicion.
void Jardin::eliminarPlanta(int indice)
{
	if (indice >= 0 && indice < jardin.size()) {
		jardin.erase(jardin.begin() + indice);
		std::cout << "Planta eliminada del jardin en el indice " << indice + 1 << ".\n";
	}
	else {
		std::cout << "Indice no valido. No se pudo eliminar la planta.\n";
	}
}
