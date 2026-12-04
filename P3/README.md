# Práctica 3: Uso de interrupciones para leer valores de un botón

## Autores: 
Nuria Rosales Díaz y David De Pablo Corral.


## Objetivo de la práctica: 
**Ejercicio 1:** Aplicación de un filtro antirrebotes combinando los métodos tanto en hardware (circuito con el condensador y circuito con un pulsador pull-up) como en software (modificación del archivo: boton_interrupciones.ino)

**Ejercicio 2:** Modificación del hardware (3 circuitos distintos) y del software (3 códigos distintos), en los que al apretar un botón debe encenderse su LED correspondiente, y cuando dejamos de pulsarlo se apaga. En el primer caso debemos implementarlo de una forma simple, en el segundo usando interrupciones y en el tercero usando interrupciones y antirrebotes.


## Resumen del trabajo: 
**Ejercicio 1:** En el ejercicio 1 hemos creado dos circuitos distintos. El primero para comprobar que el filtro aplicado nos funciona correctamente usando un sistema pull-up unicamente con el pulsador y con una resistencia de 10 kΩ, para utilizar el antirrebote únicamente por software y el segundo usando un condensador para combinar el antirrebote por hardware y software. Ambos implementados y funcionando con el mismo código que nos proporcionaban modificado.

**Ejercicio 2:** En el ejercicio 2 realizamos el esquemático de 3 circuitos distintos válidos para la práctica. En el primero hemos usado dos LEDs con sus correspondientes resistencias y sus dos pulsadores, pero sin las resistencias de 10 kΩ, ya que en el código hemos usado la resistencia interna que posee Arduino. En el segundo sí que hemos usado estas resistencias que habíamos quitado en el primer apartado, y en el último circuito hemos usado además dos condensadores (antirrebote vía hardware) y antirrebote vía software. De los 3 circuitos hemos decidido que el más adecuado para relizar la prácitca era el segundo, ya que concluímos que con la resistencia interna, aunque haga más simple el circuito es algo más confuso al no tener presente físicamente la resistencia de **pull-up** o **pull-down**. Por otra parte consideramos que la función de antirrebote por hardware de los condensadores no dejaría verificar correctamente si el antirrebote por software es funcional. Por ello optamos por implementar los códigos en el segundo circuito descrito.


## Particularidades: 
Hemos tenido algún que otro problema al empezar la práctica porque el botón que teníamos en el kit no nos funcionaba y pensábamos que teníamos el código mal.
En general esta práctica nos ha costado un poco más que las anteriores porque nos ha llevado tiempo entender las interrupciones para leer valores de un botón.

## Funcionalidad extra
Hemos implementado el apartado 2.3 del ejercicio 2 con interrupciones tanto para la pulsación como al soltar el botón utilizando CHANGE. (El esquemático del circuito es el mismo que hemos utilizado en todo el ejercicio 2).

## Video del funcionamiento (Ejercicio 1):
[Ver vídeo](https://youtube.com/shorts/AheIhoKZs14?feature=share)

## Video del funcionamiento (Ejercicio 2_1):
[Ver vídeo](https://youtube.com/shorts/ptJwziED74U?feature=share)

## Video del funcionamiento (Ejercicio 2_2):
[Ver vídeo](https://youtube.com/shorts/zkOY2ZeG3Y0)

## Video del funcionamiento (Ejercicio 2_3):
[Ver vídeo](https://youtube.com/shorts/j9oJyLZ9qcg?feature=share)

  · **NOTA:** Se ha incrementado considerablemente el tiempo mínimo de antirrebote para visualizar de mejor manera la función del antirrebote por software.

## Video funcionalidad extra:
[Ver vídeo](https://youtube.com/shorts/F-Mgir513Wk?feature=share)

## Esquemático del circuito: Ejercicio 1 (TINKERCAD):
![](Ejercicio_1/esquemático_1_1.png)


## Esquemático del circuito: Ejercicio 1 añadiendo antirrebote por hardware (TINKERCAD):
![](Ejercicio_1/esquematico_1_2.png)

## Esquemático del circuito: Ejercicio 2 (TINKERCAD):
![](Ejercicio_2/esquematico_2_2.png)

## Otras configuraciones válidas:

  · Utilizando la resistencia interna de arduino. (Para hacer uso de ella tendríamos que declarar los botones como INPUT_PULLUP)

![](Ejercicio_2/esquematico_2_1.png)

  · Utilizando resistencias de 10k como pull-up y agregando condensadores para implementar además antirrebote por hardware.

![](Ejercicio_2/esquematico_2_3.png)
