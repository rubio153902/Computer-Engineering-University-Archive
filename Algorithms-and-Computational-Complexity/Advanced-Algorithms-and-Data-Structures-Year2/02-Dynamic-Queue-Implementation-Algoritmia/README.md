Descripción (ES):
Implementación de una Cola Dinámica (FIFO) utilizando punteros y gestión de memoria en tiempo de ejecución. A diferencia de las pilas, esta estructura requiere el manejo de dos punteros de control (frente y final) para garantizar operaciones de inserción y extracción eficientes.

Encolar: Operación de complejidad O(1) que añade elementos al final de la estructura. Incluye lógica para el manejo del primer elemento (caso especial de cola vacía).

Desencolar: Eliminación del elemento en el frente de la cola con liberación de memoria dinámica mediante free().

Description (EN):

Implementation of a Dynamic Queue (FIFO) using pointers and runtime memory management. Unlike stacks, this structure requires managing two control pointers (front and rear) to ensure efficient insertion and extraction operations.

Enqueue: An O(1) complexity operation that adds elements to the end of the structure. It includes logic for handling the first element (empty queue special case).

Dequeue: Removal of the front element with dynamic memory deallocation using free().
