#include <stdio.h>
#include <stdlib.h>

// Nodo de la cola
typedef struct Node {
    int data;
    struct Node* next;
} Node;

// Función para crear un nodo de la cola
Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// Función para encontrar la posición de Josephus
int josephus(int n, int k) {
    // Crear la cola con n elementos
    Node *head = createNode(1);
    Node *prev = head;
    for (int i = 2; i <= n; i++) {
        Node *newNode = createNode(i);
        prev->next = newNode;
        prev = newNode;
    }
    // Hacer que la cola sea circular
    prev->next = head;

    // Mientras haya más de un nodo en la cola
    Node *current = head;
    Node *previous = NULL;
    while (current->next != current) {
        // Mover k-1 posiciones
        for (int count = 1; count < k; count++) {
            previous = current;
            current = current->next;
        }
        // Eliminar el nodo actual (el k-ésimo nodo)
        previous->next = current->next;
        free(current);
        current = previous->next;
    }

    int result = current->data;
    free(current);
    return result;
}

int main() {
    int n, k;
    printf("Ingrese el número de soldados: ");
    scanf("%d", &n);
    printf("Ingrese el valor del paso: ");
    scanf("%d", &k);

    int position = josephus(n, k);
    printf("Josephus debe sentarse en la posición: %d\n", position);

    return 0;
}


