#include "IniciarJuego.h"

// Constructor del objeto IniciarJuego en el cual se llaman los inicios del juego.
IniciarJuego::IniciarJuego() {
    configurarJuego();
}

// Método en el cual se verifica si algún jugador ha ganado.
bool IniciarJuego::verificarVictoria() {
    NodoTurnos* actual = inicio;
    do {
        if (actual->jugador.verificarVictoria()) {  // Llamamos al método `verificarVictoria`
            cout << actual->jugador.getNombre() << " ha ganado el juego!" << endl;
            return true;
        }
        actual = actual->siguiente;
    } while (actual != inicio);

    return false;
}

//Metodo en el cual se muestran los jardines de todos los jugadores.
void IniciarJuego::mostrarTodosLosJardines()
{
    NodoTurnos* jugadorActual = turnoActual;
    for (int i = 0; i < jugadores; i++)
    {
        cout << "\n------JARDIN DE " << jugadorActual->jugador.getNombre() << " (Jugador #" << (jugadores-(i)) <<")" << endl;
        jugadorActual->jugador.mostrarJardin();
        jugadorActual = jugadorActual->siguiente;
    }
}

// Método en el cual se iteran los turnos y muestra el menú.
void IniciarJuego::iniciarRonda() {
    bool juegoActivo = true;

    while (juegoActivo) {
        // Mostrar el turno actual y el menú de opciones del jugador
        //mostrarBarajaGeneral();
        mostrarTodosLosJardines();
        cout << "\n------TURNO DEL JUGADOR " << turnoActual->jugador.getNombre() << " ---" << endl;
        mostrarMano();
        menuTurnoActual();

        // Verificar si el jugador actual ha ganado después de su turno
        if (verificarVictoria()) {
            juegoActivo = false;
        }
        else {
            // Avanzar al siguiente jugador en la lista circular
            turnoActual = turnoActual->siguiente;
        }
    }
}

//Metodo en el cual se muestra la mano del jugador actual.
void IniciarJuego::mostrarMano()
{
    turnoActual->jugador.mostrarMano();
}

// Método en el cual se muestran las opciones del turno actual y se ejecutan las acciones
void IniciarJuego::menuTurnoActual() {
    bool repetirTurno = false;  // Variable para controlar si el turno se repite
    do {
        cout << "\nSelecciona el indice de la carta que quieres jugar (1-4) o ingresa 0 para tirar una carta y pasar turno: ";
        int cartaJugar;
        cin >> cartaJugar;

        if (cartaJugar == 0) {
            
            cout << "\nSelecciona el indice de la carta a tirar: ";
            int indiceCarta; cin >> indiceCarta;

            indiceCarta -= 1;

            //Eliminar carta de la mano.
            turnoActual->jugador.getMano().erase(turnoActual->jugador.getMano().begin() + indiceCarta);

            // Tomar una nueva carta del pool general y agregarla a la mano.
            auto nuevaCarta = barajaGeneral.extraerCarta();
            if (nuevaCarta) {
                turnoActual->jugador.agregarCartaMano(nuevaCarta);
            }
            cout << "Has pasado el turno.\n";
            return;
        }

        cartaJugar -= 1;  // Ajustar indice a base 0.

        if (cartaJugar >= 0 && cartaJugar < turnoActual->jugador.getMano().size()) {
            auto& cartaSeleccionada = turnoActual->jugador.getMano()[cartaJugar];

            // Verifica el tipo de carta y realiza la acción correspondiente:
            // Planta
            if (Planta* planta = dynamic_cast<Planta*>(cartaSeleccionada.get())) {
                // Mover la carta Planta al Jardin
                turnoActual->jugador.agregarCartaAJardin(cartaSeleccionada);

                // Eliminar la carta de la mano después de moverla al jardín
                turnoActual->jugador.getMano().erase(turnoActual->jugador.getMano().begin() + cartaJugar);

                // Tomar una nueva carta del pool general y agregarla a la mano
                auto nuevaCarta = barajaGeneral.extraerCarta();
                if (nuevaCarta) {
                    turnoActual->jugador.agregarCartaMano(nuevaCarta);
                }
                repetirTurno = false;
                cout << "Has agregado una planta a tu jardin.\n";
            }
            // Abono
            else if (Abono* abono = dynamic_cast<Abono*>(cartaSeleccionada.get())) {
                // Mostrar el jardín del jugador actual
                cout << "\n------ JARDIN DE " << turnoActual->jugador.getNombre() << " ------" << endl;
                turnoActual->jugador.mostrarJardin();

                // Solicitar al jugador que seleccione la planta a la que desea aplicar el abono
                cout << "Selecciona el indice de la planta a la que deseas aplicar el abono: ";
                int indicePlanta;
                cin >> indicePlanta;
                indicePlanta -= 1;  // Ajustar índice a base 0

                // Validar si el índice es válido
                const auto& jardinCartas = turnoActual->jugador.getJardin().getCartas();
                if (indicePlanta >= 0 && indicePlanta < jardinCartas.size()) {
                    // Verificar que la carta seleccionada en el jardín sea una planta
                    if (Planta* plantaSeleccionada = dynamic_cast<Planta*>(jardinCartas[indicePlanta].get())) {
                        // Verificar si el color de la planta es el mismo que el color del abono
                        if (plantaSeleccionada->getColor() == abono->getColor()) {
                            plantaSeleccionada->aplicarAbono();  // Marca la planta como abonada
                            cout << "El abono se ha aplicado correctamente a la planta de color " << abono->getColor() << ".\n";

                            // Eliminar la carta de abono de la mano
                            turnoActual->jugador.getMano().erase(turnoActual->jugador.getMano().begin() + cartaJugar);

                            // Tomar una nueva carta del pool general y agregarla a la mano
                            auto nuevaCarta = barajaGeneral.extraerCarta();
                            if (nuevaCarta) {
                                turnoActual->jugador.agregarCartaMano(nuevaCarta);
                            }
                            repetirTurno = false;
                        }
                        else {
                            cout << "El color del abono no coincide con el color de la planta seleccionada.\n";
                            repetirTurno = true;
                        }
                    }
                    else {
                        cout << "La carta seleccionada no es una planta.\n";
                        repetirTurno = true;
                    }
                }
                else {
                    cout << "Índice no válido.\n";
                    repetirTurno = true;
                }
            }
            // Fungicida
            else if (Fungicida* fungicida = dynamic_cast<Fungicida*>(cartaSeleccionada.get())) {
                // Mostrar el jardín del jugador actual
                cout << "\n------ JARDIN DE " << turnoActual->jugador.getNombre() << " ------" << endl;
                turnoActual->jugador.mostrarJardin();

                // Solicitar al jugador que seleccione la planta a la que desea aplicar el fungicida
                cout << "Selecciona el indice de la planta a la que deseas aplicar el fungicida: ";
                int indicePlanta;
                cin >> indicePlanta;
                indicePlanta -= 1;  // Ajustar índice a base 0

                // Validación del índice de la planta seleccionada
                const auto& jardinCartas = turnoActual->jugador.getJardin().getCartas();
                if (indicePlanta >= 0 && indicePlanta < jardinCartas.size()) {
                    // Verificar que la carta seleccionada sea una planta
                    if (Planta* plantaSeleccionada = dynamic_cast<Planta*>(jardinCartas[indicePlanta].get())) {
                        // Verificar si el color de la planta es el mismo que el color del fungicida
                        if (plantaSeleccionada->getColor() == fungicida->getColor()) {
                            plantaSeleccionada->aplicarFungicida();  // Aplica el fungicida a la planta
                            cout << "El fungicida se ha aplicado correctamente a la planta de color " << fungicida->getColor() << ".\n";

                            // Eliminar la carta de fungicida de la mano
                            turnoActual->jugador.getMano().erase(turnoActual->jugador.getMano().begin() + cartaJugar);
                            
                            // Tomar una nueva carta del pool general y agregarla a la mano
                            auto nuevaCarta = barajaGeneral.extraerCarta();
                            if (nuevaCarta) {
                                turnoActual->jugador.agregarCartaMano(nuevaCarta);
                            }
                            repetirTurno = false;
                        }
                        else {
                            cout << "El color del fungicida no coincide con el color de la planta seleccionada.\n";
                            repetirTurno = true;
                        }
                    }
                    else {
                        cout << "La carta seleccionada no es una planta.\n";
                        repetirTurno = true;
                    }
                }
                else {
                    cout << "Índice no válido.\n";
                    repetirTurno = true;
                }
            }
            // Hongo
            else if (Hongo* hongo = dynamic_cast<Hongo*>(cartaSeleccionada.get())) {
                // Mostrar los jardines de todos los jugadores
                cout << "\n------ JARDINES DE TODOS LOS JUGADORES ------" << endl;
                mostrarTodosLosJardines();

                // Preguntar al jugador en cuál jardín quiere aplicar el hongo
                int indiceJugador;
                cout << "\nSelecciona el indice del jugador cuyo jardin deseas afectar con el hongo: ";
                cin >> indiceJugador;
                indiceJugador -= 1;  // Ajustar índice a base 0

                // Validar si el índice del jugador es válido
                NodoTurnos* jugadorSeleccionado = inicio;
                for (int i = 0; i < indiceJugador; ++i) {
                    jugadorSeleccionado = jugadorSeleccionado->siguiente;
                }

                if (indiceJugador >= 0 && indiceJugador < jugadores) {
                    // Mostrar el jardín del jugador seleccionado
                    cout << "\n------ JARDIN DE " << jugadorSeleccionado->jugador.getNombre() << " ------" << endl;
                    jugadorSeleccionado->jugador.mostrarJardin();

                    // Preguntar al jugador qué planta específica quiere afectar
                    int indicePlanta;
                    cout << "\nSelecciona el indice de la planta a la que deseas aplicar el hongo: ";
                    cin >> indicePlanta;
                    indicePlanta -= 1;  // Ajustar índice a base 0

                    // Validar si el índice de la planta es válido
                    auto& jardinCartas = jugadorSeleccionado->jugador.getJardin().getCartas();
                    if (indicePlanta >= 0 && indicePlanta < jardinCartas.size()) {
                        // Verificar que la carta seleccionada en el jardín sea una planta
                        if (Planta* plantaSeleccionada = dynamic_cast<Planta*>(jardinCartas[indicePlanta].get())) {
                            int numFungicidas = plantaSeleccionada->getFungicida(); // Método para contar fungicidas en la planta
                            int gradoHongo = hongo->getGrado();

                            // Lógica para el Hongo Grado 1
                            if (gradoHongo == 1) {
                                if (numFungicidas == 2) {
                                    cout << "La planta tiene dos fungicidas, por lo que el Hongo de grado 1 no tiene efecto.\n";
                                    repetirTurno = false;
                                }
                                else if (numFungicidas == 1) {
                                    cout << "La planta tiene un fungicida. El hongo de grado 1 y el fungicida se eliminan.\n";
                                    plantaSeleccionada->eliminarFungicida(); // Elimina el fungicida de la planta
                                    turnoActual->jugador.getMano().erase(turnoActual->jugador.getMano().begin() + cartaJugar);
                                    // Tomar una nueva carta del pool general y agregarla a la mano
                                    auto nuevaCarta = barajaGeneral.extraerCarta();
                                    if (nuevaCarta) {
                                        turnoActual->jugador.agregarCartaMano(nuevaCarta);
                                    }
                                    repetirTurno = false;
                                }
                                else
                                {
                                    cout << "La planta no tiene fungicidas. El hongo de grado 1 no le afecta.\n";
                                }
                            }
                            // Lógica para el Hongo Grado 2
                            else if (gradoHongo == 2) {
                                if (numFungicidas == 0)
                                {
                                    jugadorSeleccionado->jugador.getJardin().eliminarPlanta(indicePlanta); // Elimina la planta
                                    turnoActual->jugador.getMano().erase(turnoActual->jugador.getMano().begin() + cartaJugar); //elimina la carta de la mano
                                    // Tomar una nueva carta del pool general y agregarla a la mano
                                    auto nuevaCarta = barajaGeneral.extraerCarta();
                                    if (nuevaCarta)
                                    {
                                        turnoActual->jugador.agregarCartaMano(nuevaCarta);
                                    }
                                    repetirTurno = false;
                                }
                                else if (numFungicidas == 1) 
                                {
                                    //eliminar planta
                                    jugadorSeleccionado->jugador.getJardin().eliminarPlanta(indicePlanta); // Elimina la planta
                                    turnoActual->jugador.getMano().erase(turnoActual->jugador.getMano().begin() + cartaJugar); //elimina la carta de la mano
                                    // Tomar una nueva carta del pool general y agregarla a la mano
                                    auto nuevaCarta = barajaGeneral.extraerCarta();
                                    if (nuevaCarta) 
                                    {
                                        turnoActual->jugador.agregarCartaMano(nuevaCarta);
                                    }
                                    repetirTurno = false;
                                }
                                else
                                {
                                    cout << "La planta tiene dos fungicidas, por lo que el Hongo de grado 2 no tiene efecto.\n";
                                }
                            }
                            // Lógica para el Hongo Grado Fatal (3)
                            else if (gradoHongo == 3) {
                                cout << "Hongo de grado fatal aplicado. La planta será eliminada, independientemente de los fungicidas.\n";
                                jugadorSeleccionado->jugador.getJardin().eliminarPlanta(indicePlanta); // Elimina la planta
                                turnoActual->jugador.getMano().erase(turnoActual->jugador.getMano().begin() + cartaJugar);
                                // Tomar una nueva carta del pool general y agregarla a la mano
                                auto nuevaCarta = barajaGeneral.extraerCarta();
                                if (nuevaCarta) {
                                    turnoActual->jugador.agregarCartaMano(nuevaCarta);
                                }
                                repetirTurno = false;
                            }
                        }
                        else {
                            cout << "La carta seleccionada no es una planta.\n";
                            repetirTurno = true;
                        }
                    }
                    else {
                        cout << "Indice de planta no valido.\n";
                        repetirTurno = true;
                    }
                }
                else {
                    cout << "Indice de jugador no valido.\n";
                    repetirTurno = true;
                }
            }
            // Truco
            else if (Truco* truco = dynamic_cast<Truco*>(cartaSeleccionada.get())) {

                //validar que tipo de truco es. (Numero 1 para trasplantar y 2 para intercambiar jardin)
                //Si la accion de truco es 1 entonces adquiere una planta del jardín de otro jugador. (preguntarle al usuario a que jugador quiere robar la planta)
                //Mostrar Jardin del jugador seleccionado y luego preguntarle el indice de la planta que quiere obtener.
                //Guardar planta en jardin del jugador actual.
                //Borrar cartaSeleccionada de la mano.

                //Si la accion de truco es 2 entonces realizar un intercambio de jardines.
                //preguntarle al jugadorActual con que jugador quiere intercambiar jardines.
                //realizar el intercambio de jardines.
                //Borrar cartaSeleccionada de la mano.

                int accion = truco->getAccion();

                if (accion == 1) { // Accion 1: Trasplantar.
                    cout << "Has jugado la carta Truco para trasplantar una planta de otro jugador.\n";

                    // Preguntar al jugador de qué otro jugador quiere robar una planta.
                    int indiceJugador;
                    cout << "\nSelecciona el indice del jugador del que deseas robar una planta: ";
                    cin >> indiceJugador;
                    indiceJugador -= 1;  // Ajustar indice a base 0.

                    // Validar si el indice del jugador es valido.
                    NodoTurnos* jugadorSeleccionado = inicio;
                    for (int i = 0; i < indiceJugador; ++i) {
                        jugadorSeleccionado = jugadorSeleccionado->siguiente;
                    }

                    if (indiceJugador >= 0 && indiceJugador < jugadores) {
                        // Mostrar el jardin del jugador seleccionado.
                        cout << "\n------ JARDIN DE " << jugadorSeleccionado->jugador.getNombre() << " ------" << endl;
                        jugadorSeleccionado->jugador.mostrarJardin();

                        // Preguntar al jugador que planta especifica quiere obtener.
                        int indicePlanta;
                        cout << "Selecciona el indice de la planta que deseas robar: ";
                        cin >> indicePlanta;
                        indicePlanta -= 1;  // Ajustar indice a base 0.

                        // Validar si el indice de la planta es valido.
                        auto& jardinCartas = jugadorSeleccionado->jugador.getJardin().getCartas();
                        if (indicePlanta >= 0 && indicePlanta < jardinCartas.size()) {
                            // Transferir la planta al jardin del jugador actual.
                            auto plantaRobada = move(jardinCartas[indicePlanta]);
                            jugadorSeleccionado->jugador.getJardin().getCartas().erase(jardinCartas.begin() + indicePlanta);
                            turnoActual->jugador.getJardin().agregarCartas(move(plantaRobada));

                            cout << "Has robado la planta del jugador " << jugadorSeleccionado->jugador.getNombre() << ".\n";

                            // Eliminar la carta Truco de la mano del jugador actual.
                            turnoActual->jugador.getMano().erase(turnoActual->jugador.getMano().begin() + cartaJugar);
                            repetirTurno = false;

                            // Tomar una nueva carta del pool general y agregarla a la mano.
                            auto nuevaCarta = barajaGeneral.extraerCarta();
                            if (nuevaCarta) {
                                turnoActual->jugador.agregarCartaMano(nuevaCarta);
                            }
                        }
                        else {
                            cout << "Índice de planta no válido.\n";
                            repetirTurno = true;
                        }
                    }
                    else {
                        cout << "Índice de jugador no válido.\n";
                        repetirTurno = true;
                    }
                }
                else if (accion == 2) { // Accion 2: Intercambiar Jardin.
                    cout << "Has jugado la carta Truco para intercambiar jardines.\n";

                    // Preguntar al jugador con quien quiere intercambiar jardines.
                    int indiceJugador;
                    cout << "Selecciona el indice del jugador con el que deseas intercambiar jardines: ";
                    cin >> indiceJugador;
                    indiceJugador -= 1;  // Ajustar indice a base 0.

                    // Validar si el indice del jugador es valido.
                    NodoTurnos* jugadorSeleccionado = inicio;
                    for (int i = 0; i < indiceJugador; ++i) {
                        jugadorSeleccionado = jugadorSeleccionado->siguiente;
                    }

                    if (indiceJugador >= 0 && indiceJugador < jugadores) {
                        // Realizar el intercambio de jardines.
                        auto& jardinActual = turnoActual->jugador.getJardin().getCartas();
                        auto& jardinOtroJugador = jugadorSeleccionado->jugador.getJardin().getCartas();

                        jardinActual.swap(jardinOtroJugador); // Intercambia los vectores de plantas.

                        cout << "Has intercambiado tu jardin con el jardin del jugador " << jugadorSeleccionado->jugador.getNombre() << ".\n";

                        // Eliminar la carta Truco de la mano del jugador actual.
                        turnoActual->jugador.getMano().erase(turnoActual->jugador.getMano().begin() + cartaJugar);
                        repetirTurno = false;

                        // Tomar una nueva carta del pool general y agregarla a la mano.
                        auto nuevaCarta = barajaGeneral.extraerCarta();
                        if (nuevaCarta) {
                            turnoActual->jugador.agregarCartaMano(nuevaCarta);
                        }
                    }
                    else {
                        cout << "Indice de jugador no valido.\n";
                        repetirTurno = true;
                    }
                }
                cout << "Has jugado una carta Truco.\n";
                repetirTurno = false;
            }
        }
        else {
            cout << "Seleccion no valida.\n";
            repetirTurno = true;
        }
    } while (repetirTurno);  // Repite el turno si `repetirTurno` es verdadero
}

//metodo en el cual se crean los jugadores.
void IniciarJuego::crearJugadores()
{
    int cantidadJugadores;
    // Preguntar al usuario la cantidad de jugadores
    do {
        cout << "Ingrese la cantidad de jugadores (2-4): ";
        cin >> cantidadJugadores;
        jugadores = cantidadJugadores;
    } while (cantidadJugadores < 2 || cantidadJugadores > 4);

    for (int i = 1; i <= cantidadJugadores; ++i) {
        cout << "Ingrese el nombre del jugador " << i << ": ";
        string nombre; cin >> nombre;
        NodoTurnos* nuevoNodo = new NodoTurnos(i, nombre);

        if (inicio == nullptr) {
            inicio = nuevoNodo;
            turnoActual = nuevoNodo;
            nuevoNodo->siguiente = inicio;
        }
        else {
            turnoActual->siguiente = nuevoNodo;
            nuevoNodo->siguiente = inicio;
            turnoActual = nuevoNodo;
        }
    }
}

//Metodo en el cual se reparten las cartas.
void IniciarJuego::repartirCartas()
{
    NodoTurnos* actual = inicio;
    do {
        for (int i = 0; i < 4; ++i) {
            auto carta = barajaGeneral.extraerCarta();
            actual->jugador.agregarCartaMano(carta);
        }
        actual = actual->siguiente;
    } while (actual != inicio);
}

//Metodo para mostrar la baraja general.
void IniciarJuego::mostrarBarajaGeneral()
{
    barajaGeneral.mostrarPool();
}

// Método para configurar el juego.
void IniciarJuego::configurarJuego() {
    crearJugadores();
    repartirCartas();
    mostrarBarajaGeneral();
    iniciarRonda();  // Cambiar para que se llame iniciarRonda, en lugar de mostrar el menú una sola vez
}