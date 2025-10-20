#include "PlanificadorMLQ.h"
#include <sstream>
#include <algorithm>

/*El constructor del planificador MLQ.*/
PlanificadorMLQ::PlanificadorMLQ() {
    quantumCola1 = 3;
    quantumCola2 = 5;
    tiempoActual = 0;
    cantidadTerminados = 0;
    siguienteLlegada = 0;
}

/* El método abre el archivo, lee línea a línea, ignora comentarios y líneas vacías, 
extrae los campos separados por ; utilizando stringstream, crea objetos Proceso con esos campos 
y los añade a la lista listaProcesos y cierra el archivo. */
void PlanificadorMLQ::cargarProcesosArchivo(string nombreArchivo) 
{
    ifstream archivoEntrada(nombreArchivo);
    
    if (!archivoEntrada.is_open()) 
    {
        cout << "¡Error!, no se puede abrir el archivo de texto." << endl;
        return;
    }

    string linea;
    
    while (getline(archivoEntrada, linea)) 
    {
        if (linea.empty() || linea[0] == '#')
            continue;

        string etiqueta;
        int bt, at, q;
        char separador;

        stringstream ss(linea);
        
        getline(ss, etiqueta, ';');
        ss >> bt >> separador >> at >> separador >> q;

        Proceso nuevoProceso(etiqueta, bt, at, q);
        
        listaProcesos.push_back(nuevoProceso);
    }
    
    archivoEntrada.close();
}

/* EL método se encarga de revisar qué procesos ya llegaron al sistema y los coloca en su respectiva cola de ejecución.
Cada vez que avanza el tiempo, el planificador vuelve a llamar a esta función para agregar nuevos procesos que acaban de llegar. */
void PlanificadorMLQ::agregarProcesosLlegados(vector<int> &ordenLlegada, int tiempoLimite) 
{
    while (siguienteLlegada < listaProcesos.size() && listaProcesos[ordenLlegada[siguienteLlegada]].tiempoLlegada <= tiempoLimite) 
    {
        int indice = ordenLlegada[siguienteLlegada];
        
        if (listaProcesos[indice].numeroCola == 1)
            cola1.push_back(indice);
        else if (listaProcesos[indice].numeroCola == 2)
            cola2.push_back(indice);
        else
            cola3.push_back(indice);
            
        siguienteLlegada++;
    }
}

/*El método ejecutarSimulacion es el núcleo del planificador MLQ.
Su objetivo principal es coordinar todo el proceso de ejecución de los trabajos, controlando el avance del tiempo, 
la llegada de los procesos, la asignación de CPU y la interacción entre las tres colas del sistema.*/
void PlanificadorMLQ::ejecutarSimulacion(string nombreArchivoSalida) 
{
    /*El método crea un vector llamado ordenLlegada, que contiene los índices de todos los procesos registrados en listaProcesos.
    Luego, este vector se ordena según el tiempo de llegada (AT) de cada proceso, 
    asegurando que el planificador atienda los trabajos en el orden en que ingresan al sistema.

    Despues de ordenarlos, el planificador inicializa sus variables de control:

    tiempoActual (reloj del sistema) comienza en 0.
    cantidadTerminados (contador de procesos finalizados) se pone en 0.
    siguienteLlegada se usa para identificar qué proceso es el próximo en llegar.

    Se invoca la función agregarProcesosLlegados, que se encarga de detectar 
    y colocar en sus colas respectivas los procesos que ya llegaron a tiempo 0.*/
    vector<int> ordenLlegada(listaProcesos.size());
    
    for (int i = 0; i < listaProcesos.size(); i++)
    {
        ordenLlegada[i] = i;
    }
    
    sort(ordenLlegada.begin(), ordenLlegada.end(), [&](int a, int b)
        
        { return listaProcesos[a].tiempoLlegada < listaProcesos[b].tiempoLlegada; });

    tiempoActual = 0;
    cantidadTerminados = 0;
    siguienteLlegada = 0;

    agregarProcesosLlegados(ordenLlegada, tiempoActual);
    
    /*La estructura fundamental de la función es un bucle while que se repite hasta que todos los procesos terminen su ejecución.
    En este ciclo, el planificador evalúa en cada momento qué procesos están listos y qué colas contienen trabajos pendientes.

    Si las tres colas (cola1, cola2 y cola3) están vacías, significa que no hay procesos listos para ejecutar.
    En ese caso, el planificador adelanta el reloj (tiempoActual) hasta el momento en que llegue el siguiente proceso, 
    simulando así el paso del tiempo de la CPU.
    Luego, vuelve a llamar a agregarProcesosLlegados para colocar el nuevo proceso en su cola correspondiente 
    y continúa con la simulación.*/
    while (cantidadTerminados < listaProcesos.size()) 
    {
        if (cola1.empty() && cola2.empty() && cola3.empty()) 
        {
            if (siguienteLlegada < listaProcesos.size()) 
            {
                tiempoActual = listaProcesos[ordenLlegada[siguienteLlegada]].tiempoLlegada;
                agregarProcesosLlegados(ordenLlegada, tiempoActual);
                continue;
            }
        }
        
        /*El planificador aplica un sistema por niveles de prioridad de las colas.
        
        El orden de atención es siempre el mismo:
        
        Cola 1: utiliza el algoritmo RR con quantum 3, son los procesos más prioritarios.

        Cola 2: también usa RR, pero con un quantum de 5, para procesos menos prioritarios.

        Cola 3: funciona con el algoritmo FCFS, atendiendo los procesos de menor prioridad y sin expropiación.*/
        
        if (!cola1.empty()) 
        {
            ejecutarRoundRobin(cola1, quantumCola1, ordenLlegada);
            
        } else if (!cola2.empty())
        {
            ejecutarRoundRobin(cola2, quantumCola2, ordenLlegada);
            
        } else if (!cola3.empty()) 
        {
            ejecutarFCFS(cola3, ordenLlegada);
        }
    }
    /*Cada vez que un proceso se ejecuta, las funciones encargadas:

    1. Actualizan el tiempo restante de ejecución del proceso.

    2. Marcan su tiempo de inicio y tiempo de finalización.

    3. Aumentan el reloj global (tiempoActual) según el tiempo consumido.

    Y si el proceso termina, incrementan cantidadTerminados.

    El ciclo while continúa repitiéndose hasta que todos los procesos están marcados como finalizados.*/

    guardarResultados(nombreArchivoSalida);
}

/*El método ejecutarRoundRobin simula la asignación temporal de CPU a un proceso que pertenece a una cola RR.
En este algoritmo, cada proceso recibe la CPU por un quantum y luego:

Termina si completó su burs time en CPU, o regresa al final de la cola si aún le falta tiempo.

De esta forma, la función garantiza un reparto justo y equitativo del tiempo de CPU entre los procesos. */

void PlanificadorMLQ::ejecutarRoundRobin(deque<int> &cola, int quantum, vector<int> &ordenLlegada) 
{
    int indice = cola.front();
    cola.pop_front();
    Proceso &p = listaProcesos[indice];

    if (p.tiempoInicio == -1)
    
        p.tiempoInicio = tiempoActual;

    int tiempoUsado = min(quantum, p.tiempoRestante);
    tiempoActual += tiempoUsado;
    p.tiempoRestante -= tiempoUsado;

    agregarProcesosLlegados(ordenLlegada, tiempoActual);

    if (p.tiempoRestante == 0) 
    {
        p.finalizado = true;
        p.tiempoFinalizacion = tiempoActual;
        cantidadTerminados++;
    } else 
    {
        cola.push_back(indice);
    }
    
}

/*El método ejecutarFCFS simula la ejecución de un proceso en la cola más baja del planificador MLQ, 
con el algoritmo FCFS.

A diferencia de las colas RR, esta cola no expropia la CPU, el proceso que empieza a ejecutarse 
permanece en la CPU hasta completar su BT.*/

void PlanificadorMLQ::ejecutarFCFS(deque<int> &cola, vector<int> &ordenLlegada) 
{
    int indice = cola.front();
    cola.pop_front();
    Proceso &p = listaProcesos[indice];

    if (p.tiempoInicio == -1)
    
        p.tiempoInicio = tiempoActual;

    tiempoActual += p.tiempoRestante;
    p.tiempoRestante = 0;
    p.finalizado = true;
    p.tiempoFinalizacion = tiempoActual;
    cantidadTerminados++;

    agregarProcesosLlegados(ordenLlegada, tiempoActual);
    
}

/*El método genera el archivo de salida con los resultados finales de la simulación del planificador MLQ. 
Registra los datos de cada proceso (BT, AT, Q, WT, CT, RT, TAT) y calcula los promedios globales del sistema.
Además, valida la correcta creación del archivo y muestra un mensaje
confirmando la finalización del proceso de simulación.*/
void PlanificadorMLQ::guardarResultados(string nombreArchivo) 
{
    ofstream archivoSalida(nombreArchivo);
    
    if (!archivoSalida.is_open()) 
    {
        cout << "¡Error! no se puede crear el archivo de salida." << endl;
        return;
    }

    archivoSalida << "# etiqueta; BT; AT; Q; WT; CT; RT; TAT\n";

    double sumaWT = 0, sumaCT = 0, sumaRT = 0, sumaTAT = 0;

    for (auto &p : listaProcesos) 
    {
        int WT = p.calcularEspera();
        int CT = p.tiempoFinalizacion;
        int RT = p.calcularRespuesta();
        int TAT = p.calcularTurnaround();

        sumaWT += WT;
        sumaCT += CT;
        sumaRT += RT;
        sumaTAT += TAT;

        archivoSalida << p.etiqueta << "; "
                      << p.tiempoCPU << "; "
                      << p.tiempoLlegada << "; "
                      << p.numeroCola << "; "
                      << WT << "; "
                      << CT << "; "
                      << RT << "; "
                      << TAT << "\n";
    }

    int total = listaProcesos.size();
    archivoSalida << "\nPromedios => "
                  << "WT=" << (sumaWT / total)
                  << "; CT=" << (sumaCT / total)
                  << "; RT=" << (sumaRT / total)
                  << "; TAT=" << (sumaTAT / total) << ";\n";

    archivoSalida.close();
    cout << "Simulación completada. Los resultados estan guardados en " << nombreArchivo << endl;
    
}

//Destructor.
/*PlanificadorMLQ::~PlanificadorMLQ()
{
    
}*/