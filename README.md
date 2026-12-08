# Traductor Pascal a Python

Proyecto académico de compiladores. El analizador léxico de Flex reconoce los tokens y las acciones de la gramática de Bison escriben Python durante el análisis sintáctico. El programa permite inspeccionar cómo una asignación al nombre de una función se convierte en su valor de retorno y cómo un bucle inclusivo se expresa con `range`.

## Compilar y traducir un ejemplo

Desde la raíz del clon, con GCC, Flex, Bison, la biblioteca libfl y GNU Make 4.3 o posterior en Linux, ejecuta lo siguiente. Python 3 permite ejecutar el resultado y las pruebas.

```sh
make -j4
./pascal2python ejemplo.pas ejemplo.py
python3 ejemplo.py
make test
```

El ejemplo imprime la rama elegida para `x < y`, los valores de `x` de 10 a 14 y cinco iteraciones. El segundo argumento es opcional y su valor por defecto es `salida.py`. El traductor prepara un archivo temporal junto al destino y lo publica cuando el análisis y la escritura terminan correctamente.

## Alcance comprobado

El ejemplo finito ejercita variables, cadenas entre comillas simples, booleanos, `if/else`, `while`, `for ... to` y `writeln`. `Fermat.pas` añade funciones con parámetros, entrada por teclado y bucles anidados. La suite compila el Python generado para Fermat. Su bucle principal es deliberadamente infinito.

El traductor cubre un subconjunto de Pascal. Ciertas construcciones tienen acciones parciales, entre ellas punteros y registros. Las cláusulas `uses` se conservan como comentarios. Revisar la salida antes de ejecutarla con otros programas.

## Evolución

La revisión asistida por IA corrigió la emisión de límites de `for` y la asociación de `else`, protegió el archivo de salida ante errores y añadió pruebas de extremo a extremo. Los ejemplos y la gramática proceden del proyecto académico original.

## Autores

- **Alex Daniel Quispe Tapia** - Universidad Nacional del Altiplano
- **Boris Omar Calcina Chipana** - Universidad Nacional del Altiplano

**Curso**: Compiladores - 5to Semestre  
**Docente**: Ing. Oliver Amadeo Vilca Huayta  
**Universidad**: Universidad Nacional del Altiplano, Puno, Perú

## Repositorio

- **GitHub**: https://github.com/AlexDanielQT/pascal-to-python

## Licencia

La licencia MIT se conserva en el archivo LICENSE.

## Referencias

- Aho, A. V., Lam, M. S., Sethi, R., & Ullman, J. D. (2006). *Compilers: Principles, Techniques, and Tools*. Addison-Wesley.
- Wirth, N. (1971). "The Programming Language Pascal". *Acta Informatica*, 1(1), 35-63.
- Levine, J. (2009). *Flex & Bison: Text Processing Tools*. O'Reilly Media.

---

**Fecha**: 2025  
**Versión**: 1.0
