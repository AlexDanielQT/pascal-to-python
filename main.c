/* main.c - Programa principal del traductor Pascal a Python */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "parser.tab.h"

extern int yyparse();
extern FILE* yyin;
extern int yylineno;

FILE* output_file = NULL;  // Definición de la variable global

void print_usage(const char* program_name) {
    printf("Uso: %s <archivo_pascal> [archivo_salida]\n", program_name);
    printf("  archivo_pascal: Archivo fuente Pascal (.pas)\n");
    printf("  archivo_salida: Archivo Python de salida (opcional, default: salida.py)\n");
}

int main(int argc, char* argv[]) {
    char* input_filename = NULL;
    char* output_filename = "salida.py";
    
    // Verificar argumentos
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }
    
    input_filename = argv[1];
    
    if (argc >= 3) {
        output_filename = argv[2];
    }
    
    // Abrir archivo de entrada
    yyin = fopen(input_filename, "r");
    if (!yyin) {
        fprintf(stderr, "Error: No se puede abrir el archivo '%s'\n", input_filename);
        return 1;
    }
    
    struct stat origen, destino;
    if (fstat(fileno(yyin), &origen) != 0) {
        perror("No se pudo comprobar el archivo de entrada");
        fclose(yyin);
        return 1;
    }
    if (stat(output_filename, &destino) == 0 &&
        (!S_ISREG(destino.st_mode) ||
         (origen.st_dev == destino.st_dev && origen.st_ino == destino.st_ino))) {
        fprintf(stderr, "Elija un archivo de salida regular distinto de la entrada.\n");
        fclose(yyin);
        return 1;
    }

    size_t longitud = strlen(output_filename) + sizeof(".XXXXXX");
    char *temporal = malloc(longitud);
    if (!temporal) {
        fclose(yyin);
        return 1;
    }
    snprintf(temporal, longitud, "%s.XXXXXX", output_filename);
    int fd = mkstemp(temporal);
    if (fd < 0) {
        perror("No se pudo crear la salida temporal");
        free(temporal);
        fclose(yyin);
        return 1;
    }
    output_file = fdopen(fd, "w");
    if (!output_file) {
        close(fd);
        unlink(temporal);
        free(temporal);
        fclose(yyin);
        return 1;
    }

    printf("Traduciendo '%s' a '%s'...\n", input_filename, output_filename);
    int fallo = yyparse() != 0 || ferror(yyin) || ferror(output_file);
    if (fclose(output_file) != 0) fallo = 1;
    fclose(yyin);
    if (fallo || rename(temporal, output_filename) != 0) {
        fprintf(stderr, "Error durante la traducción o la escritura de la salida.\n");
        unlink(temporal);
        free(temporal);
        return 1;
    }
    free(temporal);
    printf("Traducción completada exitosamente.\n");
    return 0;
}
