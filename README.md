# OS Process Simulator - Planificador de Sistemas Operativos

**OS Process Simulator** es una aplicación robusta de escritorio desarrollada en C++ moderno. Diseñada como una herramienta visual y educativa, permite simular, analizar y entender cómo el núcleo (Kernel) de un Sistema Operativo administra la CPU utilizando diferentes algoritmos de planificación, manejando interrupciones, entrada/salida (I/O) y renderizando el estado de la memoria en tiempo real.

---

## Características Principales

### Múltiples Algoritmos de Planificación
* **No Expulsivos (Non-Preemptive)**: First-Come First-Served (FCFS), Shortest Job First (SJF), Priority y Random.
* **Expulsivos (Preemptive)**: Round Robin (con Quantum ajustable), Shortest Remaining Time First (SRTF) y Preemptive Priority.
* **Cambio en Caliente**: Cambio de algoritmo en tiempo real reiniciando el motor de simulación con estado limpio.

### Telemetría y Métricas en Tiempo Real
* **Cálculo de Rendimiento**: Cálculo automático del Tiempo de Espera (Waiting Time), Tiempo de Retorno (Turnaround Time) y Tiempo de Bloqueo promedio.
* **Uso del Sistema**: Visualización en barra de progreso de la utilización porcentual de la CPU.

### Gestión Realista de Memoria y E/S
* **Bloqueo por I/O**: Los procesos que requieren Entrada/Salida abandonan la CPU a mitad de su ráfaga y se trasladan a la *Blocked Queue*.
* **Cambio de Contexto**: Simulación exacta de la latencia del despachador al realizar el *Context Switch* entre procesos.

### Generación Dinámica de Cargas de Trabajo
* **Rangos Personalizables**: Uso de distribución uniforme (`std::mt19937`) para generar ráfagas de CPU, I/O y prioridades aleatorias dentro de parámetros estrictos definidos por el usuario.

---

## Stack Tecnológico

* **Lenguaje**: [C++17](https://en.cppreference.com/w/cpp/17) estructurado bajo Programación Orientada a Objetos.
* **Interfaz Gráfica**: [Dear ImGui](https://github.com/ocornut/imgui) para renderizado de modo inmediato con bajísima latencia.
* **Renderizado de Hardware**: [OpenGL 3](https://www.opengl.org/) y [GLFW](https://www.glfw.org/).
* **Sistema de Construcción**: [CMake](https://cmake.org/).

---

## Estructura del Proyecto

```text
ProcessSimulator/
├── include/            # Cabeceras (.h) - Contratos e interfaces
├── src/                # Implementaciones (.cpp) - Lógica de algoritmos y GUI
├── vendor/             # Dependencias externas (Dear ImGui)
├── CMakeLists.txt      # Orquestador de compilación
└── README.md           # Documentación del proyecto
```


SimulationEngine: El orquestador central (Kernel) que enlaza las métricas y delega las decisiones.

Scheduler: Clase base abstracta que aplica el Patrón Strategy para inyectar diferentes algoritmos de forma escalable.

MetricsCollector: Motor matemático para la recolección y promedio de datos de la simulación.

main.cpp: Capa de presentación renderizada en un bucle a 60 FPS.


## Instalación y Compilación

Clonar el repositorio

```bash
git clone [https://github.com/frankz19/ProcessSimulator.git](https://github.com/TU_USUARIO/ProcessSimulator.git)
cd ProcessSimulator
```

Preparar el entorno de construcción (CMake), compilar y ejecutar:

```bash
mkdir build
cd build
cmake ..
make
./ProcessSimulator
```

## Arquitectura y Reglas Implementadas

Polimorfismo (Patrón Strategy): El motor central desconoce qué algoritmo se ejecuta; delega el ciclo de reloj (tick()) al planificador inyectado.

Separation of Concerns (SoC): La interfaz gráfica (main.cpp) solo lee variables y dibuja. Toda la lógica matemática, métricas y cambios de estado de los procesos residen estrictamente en el backend.

Integridad de Estados: Un proceso solo puede estar en un estado a la vez (NEW, READY, RUNNING, BLOCKED, TERMINATED), reflejando con exactitud la máquina de estados de un OS real.