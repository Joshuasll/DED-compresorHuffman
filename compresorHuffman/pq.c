#include <stdlib.h>
#include "pq.h"

struct pq_str {
  void ** heap;		/* heap es el arreglo que almacenará los datos  <- arreglo donde guardo apuntadores
                     a manera de un heap */ 
  int capacity;	  /* capacidad/tamaño físico del arreglo  <- tamaño fisico del arreglo en general     */ 
  int size;				/* tamaño lógico de la cola de prioridad  <- cantidad de elementos guardados
                     <--> posición del siguiente elemento a insertar */
  CompareFunc compare;	/* Función de comparación entre dos datos <- funcion para comparar prioridades    */
};

// crea cola de prioridad esto de aca 
pq * pq_create(int initialCapacity, CompareFunc compare) {
  pq * queue = (pq * ) malloc(sizeof(struct pq_str));
  if(initialCapacity < 1) initialCapacity = 1;
  queue->capacity     = initialCapacity;
  queue->size         = 0;
  queue->compare      = compare;
  queue->heap         = (void *) malloc(initialCapacity * sizeof(void *));
  return queue;
}

int parent(int child) 
{
  //if(child == 0) return -1;
  return (child - 1) / 2;   // (0 - 1) / 2 = -1 / 2 = 0
}

void swap(void ** a, void ** b) {
  void * c = *a;
  *a = *b;
  *b =  c;
}

void pq_offer(pq * q, void * data) // q es el apuntador a la cola de prioridad, data es la direccion dele elemento que se quiere insertar 
{
  if (q->size >= q->capacity) {
    return;
  }

  int i = q->size;
  *((q->heap)+i) = data;
  (q->size)++; // aumento tamaño 

  while (i > 0 ) {
    int p = parent(i);
    if (q->compare(*(q->heap + i), *(q->heap + p)) < 0) {

    // tengo que cambiar las posiciones del hijo y el padre, la funcion swap recibe dos argumentos y cambia las posiciones 
    swap(q->heap + i, q->heap + p); 

    // ahora actualizo la posicion del elemento que subio
    i = p;

    } else { // peeero si ya tiene la prioridad correcta, salir del ciclo
    break;
    }
  }
}

int left(int parent);
int right(int parent);

void * pq_poll(pq * q) 
{
 // primero reviso si la cola esta vacia 
 if ((q->size) == 0) {
  return NULL; // si si esta vacia, corto todo 
 }

 // primero guardo el elemento que voy a guardar
 void * extraido = *(q->heap);

 // con esto copio la raiz con el ultimo elemento 
 *(q->heap) = *(q->heap + (q->size-1));

 // disminuyo el tamaño 
 q->size--;

int i = 0;

while(1) {

}
}

void * pq_peek(pq * q)
{
  if(q->size == 0) return NULL;
  else return *(q->heap);

}

int left(int parent) {
  return 2 * parent + 1;
}

int right(int parent) {
  return 2 * parent + 2;
}

int pq_size(pq * q) 
{
  return q->size;
}

// funcion para liberar la cola
void pq_destroy(pq *q) {
  if (q == NULL) { // si no es nada, pues solo corto con return
    return;
  }

  free(q->heap);
  free(q);
}
