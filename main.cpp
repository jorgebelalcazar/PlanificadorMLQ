#include "PlanificadorMLQ.h"

int main() 
{
    PlanificadorMLQ planificador;
    string archivoEntrada, archivoSalida;

    cout << "Ingrese el nombre del archivo de entrada: ";
    cin >> archivoEntrada;

    cout << "Ingrese el nombre del archivo de salida: ";
    cin >> archivoSalida;

    planificador.cargarProcesosArchivo(archivoEntrada);
    planificador.ejecutarSimulacion(archivoSalida);

    return 0;
}