#include <iostream>
#include <cstdlib>
#include <ctime>
// El juego basicamente trata de adivinar el numero, con dificultad segun la edad del jugador
// y un maximo de intentos segun la dificultad

using namespace std;

//================= CLASE JUGADOR =================
class Jugador {
public:
	// Atributos
    string nombre;
    int edad;
    int dificultad;
    int intentos;

	// Constructor
    Jugador() {
        nombre = "";
        edad = 0;
        dificultad = 0;
        intentos = 0;
    }

	// ----------             Métodos  ---------------
    void ingresarNombre() {
        cout << "Ingrese su nombre: ";
        cin >> nombre;

        cout << "Ingrese su edad: ";
        cin >> edad;

        intentos = 0;
    }

    int pedirNumero() {
        int numero;
        cout << "Ingrese un numero: ";
        cin >> numero;

        intentos++;

        return numero;
    }

    int Dificultad() {

        if (edad < 12) {
            cout << "Modo FACIL activado" << endl;
            return 15;
        }
        else if (edad < 18) {
            cout << "Modo NORMAL activado" << endl;
            return 10;
        }
        else {
            cout << "Modo DIFICIL activado" << endl;
            return 5;
        }
    }
	// ---------------------------------------------
};

//================= CLASE JUEGO =================
class Juego {
public:
	// Atributos
    int numeroSecreto;
    int intentosMaximos;
    Jugador jugador;
	// Constructor
    Juego() {
        numeroSecreto = 0;
        intentosMaximos = 10;
    }
	// Métodos
    void generarNumero() {
		numeroSecreto = rand() % 100 + 1; // Genera un numero entre 1 y 100
    }
};

//================= FUNCION LIMPIAR =================
void limpiarPantalla() {
    system("cls");
}

//================= MAIN =================
int main() {

	srand(time(0)); // Inicializa la semilla para la generación de números aleatorios

	Juego juego; // Crea una instancia del juego

    cout << "===== JUEGO ADIVINA EL NUMERO =====" << endl;

	juego.jugador.ingresarNombre(); // El jugador ingresa su nombre y edad

    // dificultad según edad
	juego.intentosMaximos = juego.jugador.Dificultad(); // Establece el número máximo de intentos según la dificultad

	juego.generarNumero(); // Genera el número secreto

    limpiarPantalla();

    cout << "Estoy pensando un numero entre 1 y 100" << endl;
    cout << "Tienes " << juego.intentosMaximos << " intentos" << endl;

    while (juego.jugador.intentos < juego.intentosMaximos) {

		int numero = juego.jugador.pedirNumero(); // El jugador ingresa un número

		if (numero == juego.numeroSecreto) { // El jugador adivina el número

            limpiarPantalla();

            cout << "¡¡¡ FELICIDADES !!! " << juego.jugador.nombre << endl;
            cout << "Adivinaste el numero en "
                << juego.jugador.intentos << " intentos." << endl;

            return 0;
        }

		if (numero > juego.numeroSecreto) { // El número ingresado es mayor que el número secreto
            limpiarPantalla();
            cout << "El numero secreto es MENOR" << endl;
            cout << "Tienes " << juego.intentosMaximos << " intentos" << endl;
        }
		else { // El número ingresado es menor que el número secreto
            limpiarPantalla();
            cout << "El numero secreto es MAYOR" << endl;
            cout << "Tienes " << juego.intentosMaximos << " intentos" << endl;
        }

        cout << endl;
    }

    limpiarPantalla();

    cout << "Lo siento " << juego.jugador.nombre << endl;
    cout << "Se acabaron los intentos." << endl;
    cout << "El numero secreto era: " << juego.numeroSecreto << endl;

    return 0;
}