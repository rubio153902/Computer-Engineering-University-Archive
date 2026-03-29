Descripción (ES)
Simulación de un planificador de procesos que gestiona la ejecución, suspensión y reanudación de tareas basándose en niveles de prioridad y cuotas de tiempo (time-slicing). Utiliza colas de mensajes para la comunicación entre el encolador y el planificador.

Funcionalidades:

Control de Procesos: Uso de SIGSTOP y SIGCONT para pausar y reanudar tareas.

Time-Slicing: Los procesos de nivel 2 se ejecutan durante un tiempo máximo antes de ser reencolados.

Comunicación Estructurada: Uso de colas de mensajes de System V para pasar contextos de ejecución.

Description (EN)
A process scheduler simulation that manages task execution, suspension, and resumption based on priority levels and time quotas (time-slicing). It uses message queues for communication between the enqueuer and the planner.

Key Features:

Process Control: Utilizing SIGSTOP and SIGCONT to pause and resume tasks.

Time-Slicing: Level 2 processes run for a maximum duration before being re-enqueued.

Structured Communication: System V message queues are used to pass execution contexts.
