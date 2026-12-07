
# Guía práctica de AFL++ para el análisis de vulnerabilidades

## 1. Introducción

AFL++ (American Fuzzy Lop++) es una herramienta de fuzzing que permite detectar errores en programas mediante la generación automática de entradas de prueba.

Su objetivo es encontrar comportamientos inesperados, fallos y posibles vulnerabilidades que podrían pasar desapercibidos durante las pruebas convencionales.

Esta guía recoge una práctica realizada en un entorno controlado con Kali Linux.

## 2. Entorno de trabajo

Para realizar la práctica se ha utilizado:

- Sistema operativo: Kali Linux.
- AFL++: versión 5.03c.
- Compilador: afl-clang-fast.
- AddressSanitizer: herramienta de detección de errores de memoria.
- Lenguaje de programación: C.

## 3. Comprobación de AFL++

Antes de comenzar se comprobó que AFL++ estaba instalado:

afl-fuzz --version

También se verificó la disponibilidad de los compiladores:

which afl-clang-fast
which afl-clang-fast++


Ambos comandos devolvieron sus respectivas rutas de instalación.

## 4. Preparación del programa vulnerable

Se desarrolló un programa en C que reserva un búfer de 32 bytes y utiliza la función read() para recibir hasta 128 bytes.

Esta diferencia entre el tamaño reservado y la cantidad máxima de datos que se pueden leer provoca un posible desbordamiento de búfer.

El código se encuentra en:

`codigo/vulnerable.c`

## 5. Compilación instrumentada

Para compilar el programa se utilizó:

AFL_USE_ASAN=1 afl-clang-fast -g -O1 vulnerable.c -o vulnerable


Esta compilación incorpora la instrumentación de AFL++ y AddressSanitizer para facilitar la detección y el análisis de errores de memoria.

## 6. Preparación de las semillas

AFL++ necesita entradas iniciales para comenzar las pruebas.

Se creó una carpeta llamada input y se añadió una entrada sencilla:

mkdir input
echo "hola" > input/seed.txt

Estas entradas iniciales se conocen como seeds.

## 7. Ejecución del fuzzing

La campaña se ejecutó mediante:

afl-fuzz -m none -i input -o output -V 30 -- ./vulnerable

La campaña tuvo una duración configurada de 30 segundos.

Durante la ejecución AFL++ generó y modificó entradas automáticamente para comprobar el comportamiento del programa.

En esta prueba se guardó una entrada que provocaba un fallo.

## 8. Análisis del crash

Los archivos generados por AFL++ se almacenaron en:

`output/default/crashes/`

Para localizar el archivo de entrada que provocó el fallo se utilizó:

ls -lh output/default/crashes/


Posteriormente se reprodujo el error utilizando la entrada guardada:

crash=$(find output/default/crashes -maxdepth 1 -type f -name 'id:*' | head -n 1)
./vulnerable < "$crash"


AddressSanitizer identificó un error de tipo:

`stack-buffer-overflow`

El informe señaló un acceso fuera de los límites del búfer reservado en el programa vulnerable.

## 9. Corrección del programa

Para solucionar el problema se creó una segunda versión del programa:

`codigo/vulnerable_fixed.c`

En esta versión se limita la lectura a un máximo de 31 bytes, reservando espacio para el carácter terminador de cadena.

La corrección evita que la entrada exceda el tamaño disponible del búfer.

## 10. Comprobación de la corrección

Se realizaron dos pruebas:

printf 'hola\n' | ./vulnerable_fixed

Y:

python3 -c 'print("A"*100)' | ./vulnerable_fixed

Ambas pruebas finalizaron sin mostrar errores de AddressSanitizer.

Esto permitió comprobar que la versión corregida limita la lectura de datos.

## 11. Limitaciones y buenas prácticas

AFL++ es una herramienta muy útil, pero sus resultados dependen de factores como la calidad de las semillas, la instrumentación, el tiempo de ejecución y las características del programa analizado.

Algunas buenas prácticas son:

- Trabajar en entornos aislados.
- Conservar las entradas que provocan fallos.
- Utilizar AddressSanitizer para analizar errores de memoria.
- Documentar los resultados.
- Corregir los errores y repetir las pruebas.

## 12. Conclusiones

La práctica ha permitido conocer el funcionamiento de AFL++ y comprobar su utilidad en el análisis de vulnerabilidades.

Mediante una campaña de fuzzing se consiguió detectar un desbordamiento de búfer en un programa de prueba. AddressSanitizer permitió reproducir e identificar el error.

Finalmente, se corrigió el programa y se realizaron nuevas pruebas para comprobar su comportamiento.

Esta experiencia demuestra la importancia de combinar técnicas de fuzzing, análisis de memoria y corrección de errores dentro de una metodología de seguridad.
