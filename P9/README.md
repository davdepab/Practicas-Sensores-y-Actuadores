# Servomotor

## Autores: 
David De Pablo Corral y Nuria Rosales Díaz

## Objetivo de la práctica: 
* **Ejercicio 1** - El objetivo de este ejercicio es calibrar las velocidades máximas y mínimas del servo puesto que no todos son exactamente iguales y hay pequeñas variaciones en como reaccionan ante diversos pulsos. Una vez calibradas estas velocidades tenemos que poder comandar por el puerto serie W+/- (Para velocidad max/min hacia delante) y S+/- (Para velocidad max/min hacia atrás).
* **Ejercicio 2** - En este ejercicio mediante las velocidades calculadas en el anterior ejercicio, tendremos que buscar una fórmula sencilla que relacione la velocidad con el comando introducido para poder variar la velocidad y el sentido de giro del servo en un rango -100/100 de manera gradual.
* **Ejercicio 3** - El objetivo de este ejercicio es medir aproximadamente la variación de posición del servomotor. Para ello, se moverá un corto periodo de tiempo para después medir su posicióna angular utilizando el cable de feedback.
  
## Resumen del trabajo: 
* **Ejercicio 1** - Hemos calibrado las velocidades mínimas en cada sentido mediante un código muy sencillo probando valores de pulsos hasta conseguir movimiento en ambas direcciones. Luego a partir del código que nos han dado, hemos creado nuevas variables (movimiento hacia adelante (max/min) y hacia atrás (max/min)) para después usarlos en cada función de movimiento y así poder conseguir que el servo gire con dos distitnas velocidades (máxima y mínima) para cada sentido. 
* **Ejercicio 2** - Hemos partido del código anterior en el que hemos introducido la función: parseFloat para que pueda leer el número decimal que introducimos. También hemos modificado las funciones de movimiento, pasando a una única por sentido de giro en la que se calcula la velocidad mediante una fórmula sencilla que utiliza el comando introducido por el usuario para dar una velocidad adecuada de giro a lo que pide el usuario.
* **Ejercicio 3** - Partiendo del ejercicio 2, hemos conectado el cable feedback a un pin digital PWM. Partiendo de las ayudas de la hoja de especificaciones del servo y modificandolas un poco para simplificar el código hemos añadido una función de lectura de ángulo, la cual mide pulsos de una señal PWM de 910 Hz, calcula su ciclo de trabajo y lo convierte a grados según los valores especificados en la datasheet del servo.

## Funcionalidad extra:
* Como funcionalidad extra hemos decidido simular un sonar acoplando el sensor de ultrasonidos al servomotor mediante un adaptador diseñado e impreso en 3D, también hemos añadido dos LEDs, rojo y verde, conectados mediante resistencias de 220Ω y un buzzer. Hemos hecho uso de código de prácticas anteriores como la práctica de ultrasonidos. Para que el ultrasonido pudiese detectar mientras el servo rota hemos tenido que utilizar flags y la función millis para así poder simultanear ambas funciones. Además de la detección de objetos, dependiendo de la distancia del objeto detectado el LED rojo parpaderá más o menos rápido y el buzzer le seguirá, el LED verde únicamente permanece encendido constantemente mientras el sonar hace el barrido y no detecta objetos.

## Paritcularidades:
* Al implementar la funcionalidad extra hemos notado que estableciendo la misma velocidad en ambos sentidos nuestro servo se mueve más rápido hacia un lado que hacia el otro, por ello las velocidades en la funcionalidad extra no son proporcionales en ambos sentidos, sino que hemos tenido que ajustarlas para que se muevan a una velocidad lo más similar posible.

## Vídeo del funcionamiento (Ejercicio 1)
[Ver vídeo](https://youtube.com/shorts/4JpU2VhyahU?si=KhuxAJPh7JRNT_EN)

## Vídeo del funcionamiento (Ejercicio 2)
[Ver vídeo](https://youtube.com/shorts/A8INni-n4GY?si=WQZtDjYSGh4qKpiF)

## Vídeo del funcionamiento (Ejercicio 3)
[Ver vídeo](https://youtube.com/shorts/Qe5N2n83_EM?si=5pe2r_xYoiUMQR8s)

## Vídeo del funcionamiento (Funcionalidad extra)
[Ver vídeo](https://youtube.com/shorts/hvR0OYw8zFM?si=VcDtYKiNxg7g4Kn4)

## Esquemático del circuito ejercicios 1 y 2 (TINKERCAD):
![](p9_esquematico_ejercicio1y2.png)

## Esquemático del circuito ejercicio 3 (TINKERCAD):
![](p9_esquematico_ejercicio3.png)

## Esquemático del circuito funcionalidad extra (TINKERCAD):
![](p9_esquematico_funcionalidad_extra.png)

## Pieza diseñada e impresa en 3D (ONSHAPE):
![](p9_funcionalidad_extra_adaptador.png)
