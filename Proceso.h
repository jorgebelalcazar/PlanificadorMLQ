#ifndef PROCESO_H
#define PROCESO_H

#include <string>

using namespace std;

/* Representa un proceso en el sistema operativo.*/

class Proceso 
{
    public:
    string etiqueta;          // Nombre del proceso
    int tiempoCPU;         // Tiempo que necesita el proceso en CPU
    int tiempoLlegada;        // Tiempo en que llega al sistema
    int numeroCola;           // Cola a la que pertenece (1, 2 o 3)

    int tiempoRestante;       // Tiempo restante por ejecutar
    int tiempoInicio;         // Primer instante en que lo atiende la CPU
    int tiempoFinalizacion;   // Momento en que termina su ejecución
    bool finalizado;          // Indica si el proceso ya terminó

    Proceso(string et = "", int bt = 0, int at = 0, int q = 1);
    
    int calcularTurnaround() const;
    int calcularEspera() const;
    int calcularRespuesta() const;
    ~Proceso();
};
#else
class Proceso;
#endif