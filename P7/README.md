# P7-Humedad

## Autores: 
David De Pablo Corral y Nuria Rosales Díaz

## Objetivo de la práctica: 
- Ejercicio 1 (detección con señal digital): utilizando una entrada digital, se pide ajustar el umbral de humedad girando el tornillo del módulo LM393, para que se proporcione el 0 o el 1 en función del nivel de humeda detectado. Al leer este valor, el programa debe mostrar si la humedad es suficiente según el ajuste previamente realizado.
- Ejercicio 2 (detección con señal analógica): utilizando una entrada analógica, se pide que el programa muestre por pantalla cuando una planta necesita ser regada, y además debemos hacerlo utilizando LEDs de distintos colores para ilustrar el estado de la planta, (verde = planta humeda) (amarillo = planta moderadamente húmeda) (rojo = planta seca). 


## Resumen del trabajo: 
- Ejercicio 1 (detección con señal digital): En el código se lee el sensor de humedad usando una entrada digital, para saber si se detecta humedad o no (0 o 1) según el umbral establecido y se muestra el estado por pantalla. En cuanto a hardware, mojamos los electródos del sensor en un recipiente con agua para comprobar el correcto funcionamiento del código.
- Ejercicio 2 (detección con señal analógica): En el código se lee el sensor de humedad usando una entrada analógica y lo hace en base a la humedad relativa, según el nivel de humedad de la planta el sensor enciende distintos LEDs de color verde, amarillo o rojo. También en base a estos tres niveles, se activa el sonido de una alarma que dependiendo del nivel de humedad de la planta, los pitidos duran más o menos, cosa que también puede ajustar el usuario cambiando los parámetros de la función. Utilizamos la función map para mapear los valores de la entrada analógica en un intervalo de 0 a 100, habiendo comprobado que el sensor no llega a tocar todos los valores posibles de la entrada analógica, es decir de 0 a 1023, establecemos el 0 por ciento al valor mínimo al que el sensor llega. Por otra parte, en raras ocasiones llega a bajar algo más que el valor mínimo establecido, por lo que utilizamos la función constrain para asegurar que el porcentaje de humedad vaya únicamente de 0 a 100 aunque se rebase el límite mínimo. También hemos implementado las funciones de una manera que los parámetros se puedan cambiar de forma sencilla y para que se pueda ajustar al gusto. Por último hemos implementado una función que calcula el delay en base a la duración del pitido y el tiempo entre los dos pitidos para que siempre cada ejecución dure 2 segundos exactamente y así no haya variaciones dependiendo del estado de humedad.

## Particularidades: 
- Creemos que el hecho de que el sensor no llegue a utilizar el rango de la entrada analógica completo es debido al uso y a la corrosión que pueden presentar este tipo de sensores.

## Funcionalidad extra:
- Hemos añadido al circuito un servomotor de 360º. La función extra consiste en que al activarse los niveles "críticos" de humedad, es decir los que marcan los LEDs amarillo y rojo se llama a una nueva función llamada riego, que permite al usuario mediante la introducción de un parámetro (Y/N) en el monitor serie regar la planta o no. Para que esto sea posible he diseñado una pieza en 3D, la cual hace de adaptador entre el servo y un vasito de plástico, el cual hace de tanque de agua. Para simplificar el código hemos decidido no implementarlo con interrupciones, así que mientras se está regando, las mediciones se paran por un momento, y cuando se termina, el programa sigue funcionando normalmente.

## Video del funcionamiento (digital)
[Ver vídeo](https://youtube.com/shorts/anQBKt1LyAI?feature=share)

## Video del funcionamiento (analógico)
[Ver vídeo](https://youtu.be/Xndn_OCuvY4)

## Video del funcionamiento (funcionalidad extra)
[Ver vídeo](https://youtube.com/shorts/o2ZKVmMPr6k?feature=share)

## Aclaración sobre los circuitos:
- Tanto en el esquemático del circuito analógico como en el de funcionalidad extra, únicamente conectamos el pin analógico, ya que el único sensor de humedad que hay en fritzing solo dispone de un pin y es el analógico el que mayor relevancia tiene en ambos casos.

## Esquemático del circuito DIGITAL (FRITZING):
![](esquematico_digital.png)

## Esquemático del circuito ANALÓGICO (FRITZING):
![](esquematico_analogico.png)

## Esquemático del circuito FUNCIONALIDAD EXTRA (FRITZING):
![](esquematico_funcion_extra.png)

## Pieza diseñada e impresa en 3D (ONSHAPE)
![](p7_funcion_extra_sensores.png)

