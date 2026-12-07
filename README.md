
## AFL++: Guía práctica de fuzzing para el análisis de vulnerabilidades

## 1. Introducción

Este proyecto tiene como objetivo elaborar una guía práctica sobre AFL++, una herramienta utilizada para realizar pruebas de fuzzing y detectar posibles vulnerabilidades en programas.

El trabajo se desarrolla en un entorno de laboratorio controlado utilizando Kali Linux.

## 2. Objetivos

- Conocer el funcionamiento de AFL++.
- Preparar un entorno de fuzzing.
- Compilar programas con instrumentación.
- Ejecutar campañas de fuzzing.
- Identificar y analizar errores de memoria.
- Comprender la utilidad de AddressSanitizer.
- Aplicar medidas correctivas.

## 3. Entorno de trabajo

- Sistema operativo: Kali Linux.
- Herramienta: AFL++ 5.03c.
- Compilador: afl-clang-fast.
- Analizador de memoria: AddressSanitizer.
- Lenguaje: C.

## 4. Contenido del proyecto

1. Introducción al fuzzing.
2. Instalación y comprobación de AFL++.
3. Preparación del programa de pruebas.
4. Compilación instrumentada.
5. Preparación de semillas.
6. Ejecución de fuzzing.
7. Detección de errores.
8. Análisis con AddressSanitizer.
9. Corrección del programa.
10. Conclusiones.

## 5. Práctica realizada

Se ha desarrollado un programa de prueba en C con un error de memoria intencionado. Posteriormente se ha utilizado AFL++ para generar entradas de prueba y detectar comportamientos inesperados.

AddressSanitizer permitió reproducir e identificar un desbordamiento de búfer en la pila (Stack Buffer Overflow).

Finalmente, se modificó el programa para limitar correctamente la lectura de datos y se realizaron nuevas pruebas.

## 6. Estructura del repositorio

- `README.md`: presentación del proyecto.
- `guia-afl.md`: documentación técnica.
- `codigo/`: programas utilizados.
- `evidencias/`: capturas de las pruebas.

## 7. Conclusiones

A través de esta práctica se ha comprobado la utilidad del fuzzing como técnica de análisis de vulnerabilidades. AFL++ permite generar entradas de prueba de forma automatizada y detectar fallos que pueden pasar desapercibidos durante las pruebas convencionales.

El uso conjunto de AFL++ y AddressSanitizer facilita la identificación y el análisis de errores de memoria.
