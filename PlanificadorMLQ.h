#ifndef PLANIFICADORMLQ_H
#define PLANIFICADORMLQ_H

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <deque>
#include "Proceso.h"

using namespace std;

/* Simula un planificador MLQ.*/
class PlanificadorMLQ 
{
    private:
    vector<Proceso> listaProcesos;  // Lista de todos los procesos
    deque<int> cola1;               // Cola 1: RR(3)
    deque<int> cola2;               // Cola 2: RR(5)
    deque<int> cola3;               // Cola 3: FCFS

    int quantumCola1;               // Quantum de la cola 1
    int quantumCola2;               // Quantum de la cola 2
    int tiempoActual;               // Tiempo actual del planificador
    int cantidadTerminados;         // Número de procesos terminados
    int siguienteLlegada;           // Índice del siguiente proceso que llega

    public:
    PlanificadorMLQ();

    void cargarProcesosArchivo(string nombreArchivo); // Carga los procesos desde un archivo de texto
    void ejecutarSimulacion(string nombreArchivoSalida); // Ejecuta la simulación completa

    private:
    void agregarProcesosLlegados(vector<int> &ordenLlegada, int tiempoLimite); // Agregar procesos que ya llegaron según el tiempo actual
    void ejecutarRoundRobin(deque<int> &cola, int quantum, vector<int> &ordenLlegada);
    void ejecutarFCFS(deque<int> &cola, vector<int> &ordenLlegada);
    void guardarResultados(string nombreArchivo); // Guarda los resultados de la simulación en un archivo
    //~PlanificadorMLQ();
};
#else
class PlanificadorMLQ;
#endif