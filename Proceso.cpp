#include "Proceso.h"

/*El constructor de un proceso.*/
Proceso::Proceso(string et, int bt, int at, int q)
{
    etiqueta = et;
    tiempoCPU = bt;
    tiempoLlegada = at;
    numeroCola = q;

    tiempoRestante = bt;
    tiempoInicio = -1;
    tiempoFinalizacion = -1;
    finalizado = false;
}

/*El método para calcular el tiempo total desde que llegó hasta que terminó.*/
int Proceso::calcularTurnaround() const 
{
    return tiempoFinalizacion - tiempoLlegada;
}

/*El método para calcular el tiempo de espera total en cola. */
int Proceso::calcularEspera() const 
{
    return calcularTurnaround() - tiempoCPU;
}

/*El método para calcular el tiempo de respuesta (espera hasta primera ejecución).*/
int Proceso::calcularRespuesta() const 
{
    return tiempoInicio - tiempoLlegada;
}

//Destructor.
Proceso::~Proceso()
{
    
}