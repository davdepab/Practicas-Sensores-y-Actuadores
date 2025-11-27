# P7-Humedad

## Autores: 
David De Pablo Corral y Nuria Rosales Díaz

## Objetivo de la práctica: 
- Ejercicio 1 (detección con señal digital): utilizando una entrada digital, se pide ajustar el umbral de humedad girando el tornillo del módulo LM393, para que se proporcione el 0 o el 1 en función del nivel de humeda detectado. Al leer este valor, el programa debe mostrar si la humedad es suficiente según el ajuste previamente realizado.
- Ejercicio 2 (detección con señal analógica): utilizando una entrada analógica, se pide que el programa muestre por pantalla cuando una planta necesita ser regada, y además debemos hacerlo utilizando LEDs de distintos colores para ilustrar el estado de la planta, (verde = planta humeda) (amarillo = planta moderadamente húmeda) (rojo = planta seca). 


## Resumen del trabajo: 
- Ejercicio 1 (detección con señal digital): en el código se lee el sensor de humedad usando una entrada digital, para saber si se detecta humedad o no (0 o 1) seguún el umbral establecido y se muestra el estado por pantalla. En cuanto a hardware, mojamos las patas del sensor en un recipiente con agua y luego lo sacamos. 
- Ejercicio 2 (detección con señal analógica): en el código se lee el sensor de humedad usando una entrada analógica y lo hace en base a la humedad relativa (porcentaje), según el nivel de humedad de la planta el sensor enciende distintos LEDs de color verde, amarillo o rojo. También en base a estos tres niveles, se activa el sonido de una alarma que dependiendo del color del LED, los pitidos duran más o menos. Y además se muestra por pantalla los valores digitales y analógicos del sensor, además del porcentaje de la humedad, y el estado de la planta. En cuanto al hardware, comprobamos con una planta seca, moderadamente humedad y humedad para comprobarlo.  

## Particularidades: 


## Funcionalidad extra:
Hemos añadido al circuito un servomotor de 360º. La función extra consiste en que al activarse los niveles "críticos" de humedad, es decir los que marcan los LEDs amarillo y rojo se llama a una nueva función llamada riego, que permite al usuario mediante la introducción de un parámetro (Y/N) en el monitor serie regar la planta o no. Para que esto sea posible he diseñado una pieza en 3D la cual hace de adaptador entre el servo y un vasito de plástico relleno de agua. Para simplificar el código hemos decidido no implementar el código con interrupciones así que mientras se está regando las mediciones se paran por un momento y cuando se termina el programa sigue funcionando normalmente.


## Video del funcionamiento (digital)
[Ver vídeo](https://youtube.com/shorts/anQBKt1LyAI?feature=share)

## Video del funcionamiento (analógico)
[Ver vídeo]()

## Video del funcionamiento (funcionalidad extra)
[Ver vídeo]()

## Aclaración sobre los circuitos:


## Esquemático del circuito (TINKERCAD):
![]()

## Esquemático del circuito funcionalidad extra (TINKERCAD):
![]()

