#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Definición de la estructura Nodo
typedef struct Nodo {
    unsigned char let;
    int frec;
    struct Nodo *left;
    struct Nodo *right;
} Nodo;

// Estructura para almacenar cada letra con su código binario
typedef struct cifrado {
    unsigned char let;
    char *codigo;
} cifrado;

// Función crearNodo con memoria dinámica
Nodo* crearNodo(unsigned char letra, int frecuencia, Nodo *left, Nodo *right) {
    Nodo *nuevo = (Nodo *)malloc(sizeof(Nodo));
    if (nuevo == NULL) {
        printf("Error\n");
        return NULL;
    }
    nuevo->let = letra;
    nuevo->frec = frecuencia;
    nuevo->left = left;
    nuevo->right = right;
    return nuevo;
}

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

int main(void) {
    // Crear las hojas (sin hijos, apuntadores en NULL)
    Nodo *hojaA = crearNodo('a', 3, NULL, NULL);
    Nodo *hojaB = crearNodo('b', 2, NULL, NULL);
    Nodo *hojaC = crearNodo('c', 1, NULL, NULL);

    // Crear el nodo interno que une 'c' (izq) y 'b' (der)
    Nodo *nodoInterno = crearNodo('\0', hojaC->frec + hojaB->frec, hojaC, hojaB);

    // Crear la raíz uniendo 'a' (izq) y el nodo interno (der)
    Nodo *raiz = crearNodo('\0', hojaA->frec + nodoInterno->frec, hojaA, nodoInterno);

    // Generación de códigos
    char buffer[256];
    cifrado tabla[256];
    int totalCodigos = 0;

    generarCodigos(raiz, buffer, 0, tabla, &totalCodigos);

    printf("=== Tabla de Codigos Generados ===\n");
    for (int i = 0; i < totalCodigos; i++) {
        printf("Caracter: '%c' | Codigo: %s\n", tabla[i].let, tabla[i].codigo);
    }

    // Comprimir texto de prueba "aaabbc"
    const char *textoOriginal = "aaabbc";
    char *textoComprimido = comprimirTexto(textoOriginal, tabla, totalCodigos);

    printf("\n~~~~~~~~~ C O M P R E S I O N ~~~~~~~~~\n");
    printf("Texto comprimido: %s\n", textoComprimido);

    //Descompresión
    char *textoDescomprimido = descomprimirTexto(textoComprimido, raiz);

    printf("\n~~~~~~~~~ D E S C O M P R E S I O N ~~~~~~~~~\n");
    printf("Texto descomprimido:   %s\n", textoDescomprimido);

    if (strcmp(textoOriginal, textoDescomprimido) == 0) {
        printf("Resultado:          EXITOSO (Coincide con el texto original)\n");
    } else {
        printf("Resultado:          FALLIDO (No coincide)\n");
    }

    // Liberación de memoria dinámica
    free(textoComprimido);
    free(textoDescomprimido);
    liberarTabla(tabla, totalCodigos);
    liberarArbol(raiz);

    return 0;
}