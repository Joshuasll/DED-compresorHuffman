// Jonathan Joshua Sosa Llamas
#include <stdio.h>
#include <stdlib.h> // mallocs y asi
#include <string.h> // strlen, strcopy, strcmp
// para meter pq.c, que me lo piñé del canvas profe
#ifndef PRIORITYQUEUE_H_
#define PRIORITYQUEUE_H_

typedef struct pq_str pq;

/* regresa < 0 si el primer elemento, tiene mayor prioridad que el segundo.
   0 si tienen la misma prioridad
   >0 si el segundo elemento tiene mas prioridad que el primero */
typedef int (*CompareFunc) (void *, void *);
typedef int boolean;
#define TRUE 1
#define FALSE 0

/* crea una priority queue de capacidad "initialCapacity" y utiliza
"CompareFunc" para ordenar los elementos. */
pq * pq_create(int initialCapacity, CompareFunc);

/* inserta en la cola de prioridad */
void pq_offer(pq * , void *);

/* dime que elemento sigue en la cola de prioridad (NO REMUEVE) */
void * pq_peek (pq *);

/* remueve un elemento de la cola de priodad */
void * pq_poll (pq *);

/* devuelve el numero de elementos actual en la cola de prioridad
TIP: Es el indice donde sigue insertar */ 
int  pq_size (pq *); 

// me daba error aqui y si use una ia para ver que onda, me dijo que pusiera esto
void pq_destroy(pq *q);

#endif /* PRIORITYQUEUE_H_ */

/*                          HUFFMAN?
Huffman se aprovecha de que en las palabras o en general, hay letras que se repiten mas que otras  
asimismo, cada caracter toma 8 bits . Con esto, Huffman da códigos más cortos a partir de las repeticiones
de dichos caracteres 

                            IMPORTANTE RECORDAR
    - RAIZ -> el nodo desde el que comienza todo el arbol
    - NODO INTERNO -> un nodo que tiene al menos un hijo
    - HOJA -> un nodo sin hijos 
    + en ARBOLES hay dos apuntadores, LEFT y RIGHT
    + como quiero recorrer textos enteros, me conviene lejanamente mas fgets que scanf
        - fgets SINTAXIS -> fgets([apuntador], [capacidad], [stdin])
        - fgets SINTAXIS SIGNIFICADO -> fgets([donde guardare el texto], [capacidad], [entrada estandar]);
    + acabare usando qsort
        - qsort SINTAXIS -> qsort([apuntador al arreglo], [cantidad de elementos], [tamaño de cada elemento], [funcion que compara dos elementos])
    + en lso ARBOLES, la frecuencia del padre es la suma de las frecuencias de los hijos/ hojas 
        - empiezo del de menor frecuencia, que es el que ira a la izquierda 

    FUNCIONES PQ_ _ _ _ _ _
    - pq_create(capacidad, comparador) -> regresa pq* y crea cola
    - pq_offer(q, data) -> regresa void e inserta 
    - pq_poll(q) -> regresa void* y extrae 
    - pq_peek(q) -> regresa void* y consulta la raiz 
    - pq_size(q) -> regresa int y consulta tamaño 
    - pq_destroy(q) -> regresa void y libera cola 
*/

// etsructura basica para las frecuencias - necesitaré varias
typedef struct Frecuencias {
    unsigned char let;
    int frec; 
} Frecuencias;

// estructura que usare para arboles y todo ese pedo  (de huffman)
typedef struct Nodo {
    unsigned char let;
    int frec;
    struct Nodo * left;
    struct Nodo * right; 
} Nodo;

// aqui utilize const para que no se pueda modificar el valor desde el apuntador y void como mas o menos los comodines de java (apuntador generico)
int compararordennatural(const void *a, const void *b) {
    const Frecuencias *f1 = (const Frecuencias *) a; // aqui casteo para a y b para que sean compatibles, y que funcionen como estructura Frecuencias
    const Frecuencias *f2 = (const Frecuencias *) b;
    return ((f1->frec)-(f2->frec)); // como la funcion promete regresar un int simplemente dejo que regrese la diferencia de f1 y f2 
}

// funcion para crear nodos 
Nodo * crearNodo(char let, int frec, Nodo * left, Nodo * right) { // con esta creare nodo y necesito que le lleguen todos los elementos de la estructura nodo
    Nodo * nuevo = malloc(sizeof(Nodo)); // asigno/reservo memoria

    if (nuevo == NULL) { // checo si fue exitosa la asignacion de memoria 
        printf("No se creó el nodo\n");
        return NULL; // corto si no funciono e informo
    }

    // asignacion de los valores/ datos recibidos
    nuevo->let = let;
    nuevo->frec = frec;
    nuevo->left = left;
    nuevo->right = right; // de ponerles un amperson, queda mal e implicaria qeu es un apuntador doble o algo asi 

    // al final solo regreso la direccion del nodo que acabo de crear 
    return nuevo;
}

// necesito otra funcion para comparar nodos 
int compararNodos(void *a, void *b) {
    Nodo * t1 = (Nodo *)a; // de nuevo casteo mis apuntadores genericos para que funcione bien la funcion, valga la redundancia 
    Nodo * t2 = (Nodo *)b;

    return ((t1->frec)-(t2->frec)); // con el return ya solo regreso en un int la diferencia de frecuencias entre el 1 y 2 
}

// funcion que hara que el recorrido actue mas o menos como una fila para recorrer el arbold e manera horizontal 
void imprimirNiveles(void * raiz) { // va a obtener la raiz y de ahi avanzar 
    if(raiz == NULL) { // primero manejo a ver si si hay arbol en ceustion por si acaso
        return; // corto si no hay
    }

    /* INICIO ME SIRVE PARA RECUPERAR ELEMENTOS, FIN PARA INSERTAR */

    Nodo ** fila = malloc(511 * sizeof(Nodo *)); // aqui creo la disque fila por asi decir, tendre las direcciones de los nodos que me falten por visitar y raiz es el primero a checar

    int inicio = 0; // me dice que nodo tomarae 
    int fin = 0; // me dice donde meter el siguiente nodo 

    *(fila + fin) = raiz; // guardo raiz en la primera posicion de la fila FIFO
    fin++; // avanzo el final

    // aqui solo agrego esto para checar si ya pase de nivel/ escalon o algo, como el recorrido que ando haciendo es horizontal, pues eventualmente topare con fin
    int limiteNivel = fin; // con esta variable voy checando cual es el inicio para reiniciar 

    while(inicio < fin) { // mientras aun hayan nodos pendientes de checar 
        Nodo * actual = *(fila + inicio); // como es un FIFO, agarro el primer nodo que procesare para guardarlo poquito
        inicio++; // voy aumentando incio tmb para que avance el while 

        if (((actual->left) == NULL) && ((actual->right) == NULL)) { // aqui checo si es hoja o no 
            printf("Letra : %c, Frecuencia : %d  ", actual->let, actual->frec); // imprimo letra y frecuencia
        } else {
            printf("Frecuencia: %d   ", actual->frec); // aca es en el caso de que no sea hoja
        }

        if((actual->left) != NULL) { // si existe el izquierdo de dicho actual, lo agrego al final
            *(fila + fin) = actual->left; // con fin lo inserto 
            fin++; // avanzo en cierta manera 
        }

        if((actual->right) != NULL) {
            *(fila + fin) = actual->right; // le hago lo mismo al derecho 
            fin++;
        }

        if(inicio == limiteNivel) { // aqui ya finalmente checo si he llegado al inicio del nivel
            printf("\n");
            limiteNivel = fin;
        }

        /* primero checaba, y cada vez que encontrara hijos, los garegaba al final de la lista, porque esto es una FIFO
           inicio indica el nodo a procesar, fin es a donde llega el nuevo hijo, y limitenivel indica hasta donde topa */

    }
    free(fila); // el respectivo free 
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estructura para almacenar cada letra con su código binario
typedef struct cifrado {
    unsigned char let;
    char *codigo;
} cifrado;

// Función recursiva para recorrer el árbol y generar los códigos
void generarCodigos(Nodo *actual, char camino[], int profundidad, cifrado tabla[], int *contador) {
    if (actual == NULL) return;

    // Caso base llegamos a una hoja
    if (actual->left == NULL && actual->right == NULL) {
        // Caso especial: árbol con un único símbolo
        if (profundidad == 0) {
            camino[0] = '0';
            profundidad = 1;
        }

        // Se reserva espacio para los bits recorridos más el terminador nulo '\0'
        char *codigoGenerado = (char *)malloc((profundidad + 1) * sizeof(char));
        if (codigoGenerado == NULL) {
            printf("Error\n");
            return;
        }

        // Copiar los caracteres del camino y cerrar la cadena
        for (int i = 0; i < profundidad; i++) {
            codigoGenerado[i] = camino[i];
        }
        codigoGenerado[profundidad] = '\0';

        // Guardar en la tabla usando el apuntador al contador
        tabla[*contador].let = actual->let;
        tabla[*contador].codigo = codigoGenerado;
        (*contador)++;
        return;
    }

    // Paso a la izquierda se anota '0' y se avanza la profundidad
    if (actual->left != NULL) {
        camino[profundidad] = '0';
        generarCodigos(actual->left, camino, profundidad + 1, tabla, contador);
    }

    // Paso a la derecha se anota '1' (sobrescribe la posición automáticamente)
    if (actual->right != NULL) {
        camino[profundidad] = '1';
        generarCodigos(actual->right, camino, profundidad + 1, tabla, contador);
    }
}

// Función para buscar el código de un carácter en la tabla
char* buscarCodigo(unsigned char c, cifrado tabla[], int total) {
    for (int i = 0; i < total; i++) {
        if (tabla[i].let == c) {
            return tabla[i].codigo;
        }
    }
    return NULL;
}

// Función para comprimir la cadena
char* comprimirTexto(const char *texto, cifrado tabla[], int totalCodigos) {
    // Primer recorrido, calcular la longitud total necesaria
    int longitudTotal = 0;
    for (int i = 0; texto[i] != '\0'; i++) {
        char *cod = buscarCodigo((unsigned char)texto[i], tabla, totalCodigos);
        if (cod != NULL) {
            longitudTotal += strlen(cod);
        } else {
            printf("Error: el caracter '%c' no fue encontrado en la tabla.\n", texto[i]);
        }
    }

    // Se reserva memoria para la cadena comprimida
    char *textoComprimido = (char *)malloc((longitudTotal + 1) * sizeof(char));
    if (textoComprimido == NULL) {
        printf("Error\n");
        return NULL;
    }
    textoComprimido[0] = '\0'; // Inicializar vacía

    // Segundo recorrido, concatenar cada código
    for (int i = 0; texto[i] != '\0'; i++) {
        char *cod = buscarCodigo((unsigned char)texto[i], tabla, totalCodigos);
        if (cod != NULL) {
            strcat(textoComprimido, cod);
        }
    }

    // Regresar la cadena comprimida
    return textoComprimido;
}

// Función para descomprimir
char* descomprimirTexto(const char *bits, Nodo *raiz) {
    if (raiz == NULL || bits == NULL) return NULL;

    //Reserva de memoria
    char *salida = (char *)malloc((raiz->frec + 1) * sizeof(char));
    if (salida == NULL) {
        printf("Error\n");
        return NULL;
    }

    // Caso especial la raíz ya es una hoja
    if (raiz->left == NULL && raiz->right == NULL) {
        int i = 0;
        while (bits[i] != '\0') {
            salida[i] = raiz->let;
            i++;
        }
        salida[i] = '\0';
        return salida;
    }

    Nodo *actual = raiz;
    int letrasEscritas = 0;

    // Recorrer cada bit de la cadena
    for (int i = 0; bits[i] != '\0'; i++) {
        if (bits[i] == '0') {
            actual = actual->left;
        } else if (bits[i] == '1') {
            actual = actual->right;
        }

        //Si se llega a una hoja extrae letra y reinicia en la raíz
        if (actual->left == NULL && actual->right == NULL) {
            salida[letrasEscritas] = actual->let;
            letrasEscritas++;
            actual = raiz;
        }
    }

    // Cerrar la cadena
    salida[letrasEscritas] = '\0';
    return salida;
}

// Función para liberar la memoria del árbol
void liberarArbol(Nodo *raiz) {
    if (raiz == NULL) return;
    liberarArbol(raiz->left);
    liberarArbol(raiz->right);
    free(raiz);
}

// Función para liberar los códigos reservados dinámicamente en la tabla
void liberarTabla(cifrado tabla[], int total) {
    for (int i = 0; i < total; i++) {
        free(tabla[i].codigo);
    }
}

static int procesarTexto(char *texto, Nodo *raiz) {
    // Generación de códigos
    char buffer[256];
    cifrado tabla[256];
    int totalCodigos = 0;

    generarCodigos(raiz, buffer, 0, tabla, &totalCodigos);

    printf("=== Tabla de Codigos Generados ===\n");
    for (int i = 0; i < totalCodigos; i++) {
        printf("Caracter: '%c' | Codigo: %s\n", tabla[i].let, tabla[i].codigo);
    }

    
    char *textoComprimido = comprimirTexto(texto, tabla, totalCodigos);

    printf("\n~~~~~~~~~ C O M P R E S I O N ~~~~~~~~~\n");
    printf("Texto comprimido: %s\n", textoComprimido);

    //Descompresión
    char *textoDescomprimido = descomprimirTexto(textoComprimido, raiz);

    printf("\n~~~~~~~~~ D E S C O M P R E S I O N ~~~~~~~~~\n");
    printf("Texto descomprimido: %s\n", textoDescomprimido);

    if (strcmp(texto, textoDescomprimido) == 0) {
        printf("Resultado: EXITOSO (Coincide con el texto original)\n");
    } else {
        printf("Resultado: FALLIDO (No coincide)\n");
    }

    // Liberación de memoria dinámica
    free(textoComprimido);
    free(textoDescomprimido);
    liberarTabla(tabla, totalCodigos);
    liberarArbol(raiz);

    return 0;
}

int main(void) {
    Frecuencias *tabla = malloc(256 * sizeof(Frecuencias)); // con esto inicializo el que sera mi arreglo 

    if (tabla == NULL) { // aqui compruebo que funcione o haya funcionado bien la reserva de memoria
        printf("error en la reserva de memori\n");
        return 1; // para cortar todo
    }

    for (int i = 0; i < 256; i++) { // aqui un for para ir recorriendo todo
        (tabla+i)->frec = 0; 
        (tabla+i)->let = i; // voy a ir asignando i para asi dar ya valor a el char en ceustion recorrido, por eso un monton de frecuencias
        } // fin for 1

        char * texto = malloc(4096 * sizeof(char)); // con esto abro el texto a checar o ingresar

        if(texto == NULL) { // con esto manejo error por si es que no funciona la reserva
            printf("la reserva falló\n"); 
            free(tabla); // libero tabla porque si falla texto, de cualquier modo ya tenia tablas reservado y toca liberar
            return 1; 
        } // corto todo 

        printf("Ingrese texto: \n");
        if (fgets(texto, 4096, stdin) == NULL) { // aqui pongo la ingresada de texto + el manejo de error por si acaso
            free(texto);
            free(tabla);
            return 1; // si no sirve, pues simplemente corto todo de raiz y libero ambas memorias que ya habia reservado
        }

        // size_t es un tipo de dato sin signo que representa tamaños y cantidades de elementos 
        size_t longitud = strlen(texto); // en este caso me sirve para ver que tan largo es texto

        // primero reviso que sea valida la cadena de texto o que pues tenga algo, se supone que al final siempre debe haber algo, aunque sea un salto de linea
        if ((longitud) > 0 && *(texto + (longitud -1)) == '\n') {  // necesito checar que sea mas larga que 0 y que sea enter el ultimo 
            *(texto + (longitud -1)) = '\0'; // tengo que cambiar el ultimo a '\0' que es terminador de cadena, si no seria salto de linea
            longitud--; // disminuyo la longitud en 1 porque el valor como tal fue el que le asigne antes y quiero usar esta variable ams adelante, asi que la actualizo
        }   

        // ahora necesito hacer un recorrido o algo para ir checando y haciendo conteo
        for (size_t j = 0; j < longitud; j++) {
            unsigned char letra = *(texto + j); // asigno letra para usar en aritmetica de punteros 
            // necesito inrementar la frecuencia    
            (tabla+letra)->frec++; // con esto me adelanto a la posicion de la letra en cuestion y le aumento la frecuencia
        }

        // huffman necesita que el orden sea de menor a mayor, orden natural, pero mi algoritmo de arriba lo ordena solo de que en orden ascii
        // QSORT
        // necesito una funcion comparadora para qsort, esa esta alla arriba con la estructura
        qsort(tabla, 256, sizeof(Frecuencias), compararordennatural); // con qsort ya arreglo todo ese business y sale en orden de frecuencias menor a mayor 

        // imprimo letra y frecuencia 
        for (int k = 0; k < 256; k++) { // recorro las 256 tablas
            if((tabla+k)->frec > 0) { // aqui declaro que solo se imprima si su frecuencia es mayor a 0 porque si no imprimira un chorizote incluyendp las letras que ni hay 
                printf("Letra: %c, frecuencia: %d\n", (tabla+k)->let, (tabla+k)->frec);  // y pues la impresion 
            }
        }

        // al menos hasta aqui, solo he ordenado la tabla de frecuencias bien bien
        // still, falta una priority queue bien, creo
        pq * cola = pq_create(256, compararNodos); // con esta, creo la priority queue usando el pq.c si no me equivoco
        // 256 es el tamaño y compararNodos es el comparador (funcion) y lo que hace es que determina la prioridad de los nodos 
        // IMPORTANTE -> al crear esta queue, no es que tenga 256 cosas, esta vacia, pero tiene capacidad para 256 cosas

        if (cola == NULL) { // reviso si si funciono la reserva 
            free(texto); // si no funcionó, simplemente libero todo y doy cran a todo con el return 
            free(tabla);
            return 1;
        }
        
        // construccion del arbolito de navida'/Huffman
        for (int l = 0; l < 256; l++) { // con este for recorrere la tabla e ire viendo que letras si se presentan 
            if(((tabla + l)->frec) > 0) { // accedo a la frecuencia con la flechita y aritmetica de apuntadores 
                Nodo * hoja = crearNodo((tabla + l)->let, (tabla+l)->frec, NULL, NULL); // con esta linea creo ya el nodo hoja
                /*       cabe recordar, nodo HOJA es el que no tiene hijos, no es rama por asi decir          */
                pq_offer(cola, hoja); // con esta funcion de pq.c, meto el nodo hoja al arbol
            }
        }

        while(pq_size(cola) > 1) { // aqui necesito que se queden al menos dos elementos,asi que pongo que sea mayor a 1 
            Nodo * nodo1 = pq_poll(cola); // con pq poll estoy extrayendo el nodo de menor frecuencia de la cola 
            Nodo * nodo2 = pq_poll(cola);   // al llamarla de nuevo, tomo el siguiente 

            Nodo *padre = crearNodo('0', (nodo1->frec) + (nodo2->frec), nodo1, nodo2); // con esto  y lo de abajo estoy reintegrando el padre 
            // como como tal el padre no representa una letra use '0', luego sume las frecuencias pq el padre lleva la suma de dichas, y de ahi asigne los left y right 
            pq_offer(cola, padre); // ya con esto lo reintegre como padre 
        }

        Nodo * raiz = pq_poll(cola); // necesito la raiz 
        pq_destroy(cola);
        if (raiz != NULL) {
            imprimirNiveles(raiz);
            procesarTexto(texto, raiz);
        }


        

    free(texto);
    free(tabla); // libero memoria 

    return 0;
}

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
  if (queue == NULL) {// comprobaciones rapidas de si funciono el malloc 1 
    return NULL;
  }
  if(initialCapacity < 1) initialCapacity = 1;
  queue->capacity     = initialCapacity;
  queue->size         = 0;
  queue->compare      = compare;
  queue->heap         = (void *) malloc(initialCapacity * sizeof(void *));
  if (queue->heap == NULL) { // segunda comprobacion 
    free(queue);
    return NULL;
  }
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

int i = 0;  // lo usare para empezar desde la raiz
while(i< q->size) {

  // saco las posiciones de los hijos con las funciones aue ya tenia 
  int izq = left(i);
  int der = right(i);

  int menor = i; // hasta aqui dire/creo que el nodo actual tiene mayor prioridad

  // primero checo que exista el hijo izquierdo para no salirme
  // y de tener menor frecuencia, guardo su posicion en menor 
  if (izq < q->size && q->compare(*(q->heap + izq), *(q->heap + menor)) < 0) {
    menor = izq;
  }

  // hago lo mismo con el derecho pero pero ahora comparo contra el elemento de mayor prioridad que llevo hasta el momento
  if (der < q->size && q->compare(*(q->heap + der), *(q->heap + menor)) < 0) {
    menor = der;
  }

  // si menor sigue siendo i, significa que no necesito hacer cambios 
  if(menor == i) {
    break; // salgo del while si ya quedo todo acomodado 
  }

  // igual tengo que intercambiar posiciones aun asi usando swap
  swap((q->heap + i), (q->heap + menor) ); 

  i = menor; // tengo que actualizar i o su posicion para seguir bajando
}
// finalmente, regreso el elemento que guarde en un inicio 
return extraido; 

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
