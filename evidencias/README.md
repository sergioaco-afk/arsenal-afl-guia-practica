
# Evidencias de la práctica AFL++

Esta carpeta contiene las capturas realizadas durante el desarrollo de la práctica.

Las evidencias documentan:

1. Comprobación de AFL++ y sus compiladores.
2. Ejecución de la campaña de fuzzing.
3. Detección y análisis del crash con AddressSanitizer.
4. Corrección del programa y comprobación final.


---

## 1. Comprobación de la versión de AFL++

Se comprobó la versión instalada de AFL++ mediante el comando `afl-fuzz --version`, obteniendo como resultado la versión 5.03c.

![Comprobación de la versión AFL++](M6%282%29.png)


## 2. Comprobación de los compiladores

Se comprobó la disponibilidad de los compiladores de AFL++ mediante los comandos `which afl-clang-fast` y `which afl-clang-fast++`. Ambos devolvieron sus respectivas rutas de instalación.

![Comprobación de los compiladores AFL++](M6%282%29.png)

## 3. Preparación del entorno de trabajo

Se creó el directorio `arsenal-afl` para organizar los archivos y realizar las pruebas de fuzzing en un entorno controlado.

![Preparación del entorno de trabajo](M6%283%29.png)

## 4. Creación del programa vulnerable

Se desarrolló un programa en C que reserva un búfer de 32 bytes y permite leer hasta 128 bytes mediante `read()`. Esta diferencia puede provocar un desbordamiento de búfer.

![Código del programa vulnerable](M6%284%29.png)

## 5. Comprobación del ejecutable

Tras compilar el código, se comprobó que el archivo ejecutable `vulnerable` se había generado correctamente y estaba disponible para las pruebas con AFL++.

![Comprobación del ejecutable vulnerable](M6%285%29.png)

## 6. Creación de la entrada inicial

Se creó el directorio `input` y un archivo `seed.txt` con una entrada inicial que AFL++ utilizará como punto de partida para las pruebas.

![Creación de la entrada inicial](M6%287%29.png)

## 7. Ejecución de AFL++

Se inició la campaña de fuzzing con AFL++ sobre el programa vulnerable. La herramienta muestra estadísticas de ejecución y registra los resultados obtenidos durante las pruebas.

![Ejecución de AFL++](M6%288%29.png)

## 8. Localización del crash

Tras la ejecución de AFL++, se comprobó el contenido del directorio `output/default/crashes`, donde se almacena una entrada que provocó un fallo en el programa.

![Localización del crash](M6%289%29.png)

## 9. Análisis del error con AddressSanitizer

Se reprodujo la entrada que provocó el fallo y AddressSanitizer identificó un `stack-buffer-overflow`, indicando que se produjo un acceso fuera de los límites del búfer.

![Análisis del error con AddressSanitizer](M6%2810%29.png)

## 10. Código corregido

Se modificó el programa para limitar la lectura al tamaño disponible del búfer, utilizando `sizeof(buffer) - 1` y añadiendo el carácter de terminación de cadena.

![Código corregido](M6%2811%29.png)

## 11. Pruebas del programa corregido

Se realizaron pruebas con una entrada normal y otra de mayor longitud. En ambos casos, el programa respondió correctamente sin reproducir el desbordamiento observado anteriormente.

![Pruebas del programa corregido](M6%2812%29.png)








