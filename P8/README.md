# Fuerza_Presencia

## Autores: 
David De Pablo Corral y Nuria Rosales Díaz

## Objetivo de la práctica: 
* Ejercicio 1 - Se nos pide leer el estado del pin del sensor de presión pudiendo hacer uso del código implementado en a práctica 7.
* Ejercicio 2 - Se nos pide leer el estado del pin del sensor PIR pudiendo hacer uso del código implementado en a práctica 7.
* Ejercicio 3 - Se nos pide diseñar un sistema de iluminación inteligente que haga uso de ambos sensores, el sensor de presión para activar el sistema durante 30 segundos, y el sensor PIR para que durante esos 30 segundos si detecta presencia se encienda la iluminación.
 
## Resumen del trabajo: 
* Ejercicio 1 - Para la realización del primer ejercicio hemos retocado el código y utilizado un circuito muy similar al de la práctica 7. En el código hemos cambiado los valores que hacían referencia a un suelo seco/húmedo por una presión aplicada floja/fuerte, además el rango de detección de la señal analógica de este sensor si que nos permitía utilizar todos los valores (0-1023), mientras que en la práctica del sensor de humedad, probablemente por la corrosión o mayor desgaste al que se enfrenta ese tipo de sensor el valor mínimo que podíamos leer estaba alrededor de 300. También hemos hecho cambios en los comentarios que aparecían por el monitor serie haciendo referencia a presión aplicada y no a humedad. En cuanto al circuito, hemos conectado tres LEDs (rojo, amrillo y verde) con resistencias de 220Ω a modo de semáforo que indican un valor (bajo, medio o alto) de presión aplicada al sensor. Por otro lado, conectamos el sensor de presión al pin analog-in A0 con una resistencia de referencia de 10kΩ.
* Ejercicio 2 - Para el segundo ejercicio hemos modificado el circuito del ejericico 1, retirando el LED amarillo, ya que el sensor PIR tiene una entrada digital, es decir la entrada será 1 o 0, por lo que la representación con 3 LEDs no tiene sentido. Como ya hemos dicho la entrada del PIR es digital por lo que conectamos el pin de señal a un pin digital de arduino. Por la parte del software hemos prescindido del mapeo de valores analógicos ya que, como ya hemos dicho, la señal de entrada del PIR es digital. Y lo que hacemos simplemente es cada 2 segundos imprimir por el monitor serie si se detecta presencia o no a la vez que encendemos el LED verde o rojo dependiendo de la situación.
* Ejercicio 3 - Para el sistema de iluminación inteligente hemos dejado un LED verde, conectado a una resistencia de 220Ω, que actúa como testigo el cual indicará si el sistema está activo o no, es decir que mientras ese LED esté encendido si el sensor PIR detecta presencia encenderá la iluminación, la cual hemos implementado mediante un LED RGB, hacemos uso de los tres LEDs, conectados a resistencia de 220Ω cada uno, para formar el color blanco. Para imprimir mensajes por pantalla hemos hecho uso de diversos flags que se activan y desactivan según las funciones realizadas.

## Particularidades: 
Hemos tenido problemas con el ajuste del sensor PIR, cualquier mínima variación en uno de los potenciómetros de ajuste descontrolaba demasiado la detección de presencia. 

## Funcionalidad extra:
La funcionalidad extra que hemos decidido implementar es puramente una modificación de software, hacemos uso del mismo circuito utilizado en el sistema inteligente de iluminación. Sin embargo, a la hora de presionar el sensor de presión nos aparecerá un menú que nos dará a elegir entre tres opciones:
* 1 - Activar el sistema en modo de ahorro de energía. Este modo encenderá la luz durante 3 segundos cuando el sensor PIR detecte presencia y no se volverá a encender hasta que la vuelva a detectar.
* 2 - Activar el sistema en modo normal. Este modo encenderá la luz durante 10 segundos cuando el sensor PIR detecte presencia y no se volverá a encender hasta que la vuelva a detectar.
* 3 - Activar el sistema en modo permanente. Este modo encenderá la luz permanentemente cuando el sensor PIR detecte presencia y solo se apagará cuando el sistema se desactive.

## Video del funcionamiento (Sensor de fuerza)
[Ver vídeo](https://youtube.com/shorts/W8jJCCaoe2A?feature=share)

## Video del funcionamiento (Sensor de presencia)
[Ver vídeo](https://youtube.com/shorts/mWxATJ-AQPw?feature=share)

## Video del funcionamiento (Sistema de iluminación inteligente)
[Ver vídeo](https://youtube.com/shorts/mSY_Cdx7Amw?si=fIL29LKmI30bZmVr)

## Video del funcionamiento (Funcionalidad extra)
[Ver vídeo](https://youtube.com/shorts/AE1u8vx7Bbw?si=QFsp4yFS6eUPNbhv)

## Esquemático del circuito con sensor de fuerza (TINKERCAD):
![](esquemático_fuerza.png)

## Esquemático del circuito con sensor de presencia (TINKERCAD):
![](esquemático_pir.png)

## Esquemático del circuito del sistema de iluminación inteligente (TINKERCAD):
![](esquematico_sistema_inteligente.png)

## Esquemático del circuito funcionalidad extra (TINKERCAD):
* El mismo que el utilizado en el sistema de iluminación inteligente
![](esquematico_sistema_inteligente.png)
