# Práctica 2: Introducción a la electrónica con el LED RGB

## Autores: 
Nuria Rosales Díaz y David De Pablo Corral.


## Objetivo de la práctica: 
**Ejercicio 1.1:** Modificación del programa para que se enciendan y apaguen los tres colores primarios del LED RGB.

**Ejercicio 1.2:** Encendido y apagado de otros cuatro colores combinando los primarios.

**Ejercicio 2:** Encendido y apagado de los tres colores primarios al introducir distintos comandos por el usuario por el puerto serie para controlar su encendido y apagado.


## Resumen del trabajo: 
**Ejercicio 1.1:** Hemos creado una función para el encendido y apagado de los LEDs, luego hemos creado funciones de encendido y apagado para cada color primario, y en el void loop hemos llamado a las funciones de encendido y apagado de cada LED con un breve delay.

**Ejercicio 1.2:** Hemos hecho lo mismo que en el ejercicio 1.1, pero esta vez combinando los colores primarios para que se enciendan simultaneamente y creen distintos colores (magenta, cian, amarillo y blanco).

**Ejercicio 2:** En el void setup hemos añadido las instrucciones para interactuar con la interfaz que inicialmente deben aparecer escritas en el puerto serial para saber qué comandos introducir para encender o apagar un LED concreto. Una vez hecho esto, en el void loop hemos creado condicionales para encender o apagar un LED con la condición de que se haya introducido el comando correcto por el usuario.

**Funcionalidad extra:** Hemos retocado la interfaz de usuario para que además de poder encender y apagar cada LED individualmente con comandos se pueda variar la intensidad en un intervalo de 0 a 100.


## Particularidades: 
Hemos añadido una **funcionalidad extra** que tiene como objetivo el encendido y apagado de otro color distinto usando el comando analogWrite para controlar los porcentajes de luminosidad en cada color.


## VIDEO DEL FUNCIONAMIENTO (Ejercicio 1.1):
[Ver vídeo](https://youtube.com/shorts/dRZbFIhX5xk)


## VIDEO DEL FUNCIONAMIENTO (Ejercicio 1.2):
[Ver vídeo](https://youtube.com/shorts/6du0zapFKaY)


## VIDEO DEL FUNCIONAMIENTO (Ejercicio 2):
[Ver vídeo](https://youtube.com/shorts/ox37_cJZcrA)


## VIDEO FUNCIONALIDAD EXTRA:
[Ver vídeo](https://youtube.com/shorts/4o3TI1HsUlQ)


## ESQUEMÁTICO DE LOS CIRCUITOS (FRITZING):
![](esquemático_p2_sensores.png)
