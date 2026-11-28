// Jonathan Joshua Sosa Llamas
#include <stdio.h>
#include <stdlib.h> // mallocs y asi
#include <string.h> // strlen, strcopy, strcmp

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
*/

// etsructura basica para las frecuencias - necesitaré varias
typedef struct Frecuencias {
    unsigned char let;
    int frec; 
} Frecuencias;

int main() {
    Frecuencias *tabla = malloc(256 * sizeof(Frecuencias)); // con esto inicializo el que sera mi arreglo 

    if (tabla == NULL) { // aqui compruebo que funcione o haya funcionado bien la reserva de memoria
        printf("error en la reserva de memoria");
        return 1; // para cortar todo
    }

    for (int i = 0; i < 256; i++) { // aqui un for para ir recorriendo todo
        (tabla+i)->frec = 0; 
        (tabla+i)->let = i; // voy a ir asignando i para asi dar ya valor a el char en ceustion recorrido, por eso un monton de frecuencias
    }
    free(tabla); // libero memoria 

    return 0;
}
