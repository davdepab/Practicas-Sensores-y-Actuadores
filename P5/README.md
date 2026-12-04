# P5_Ultrasonidos

## Autores: 
Nuria Rosales Díaz y David De Pablo Corral

## Objetivo de la práctica: 
Se nos da un código que mide lo que tarda en llegar un pulso ultrasónico desde que sale del transmisor hasta que lo recibe el receptor y con ello mide la distancia utilizando la velocidad del sonido en el aire.
El objetivo de la práctica es modificar este código para crear una interfaz más amigable, la cual conseguiremos añadiendo tres LEDs al circuito: 
· LED verde: Al encenderse indicará que el objeto que esté detectando el sensor de ultrasonido está a una distancia segura y lejana.
· LED amarillo: Al encenderse indicará que el objeto que esté detectando el sensor de ultrasonido está a una distancia cercana pero no crítica.
· LED rojo: Al encenderse indicará que el objeto que esté detectando el sensor de ultrasonido está a una distancia crítica y excesivamente cercana.

## Resumen del trabajo: 
Para la realización de la prácitca hemos añadido tres LEDs (verde, amarillo y rojo) conectados cada uno a su pin respectivo a través de una resistencia de 220Ω. Por la parte del código hemos implementado dos funciones, una que se basa en las mediciones tanto de la duración que transcurre desde que se emite el pulso ultrasónico por el transmisor hasta que lo recibe el receptor, como la de la distancia, calculada en base a la duración del pulso. Por otra parte la función del LED, donde se enciende un LED u otro según el argumento que indiquemos en la función, posteriormente se imprime por pantalla la distancia al objeto o lo que haya enfrente del ultrasonido, y por último se apaga el LED sin dejar un delay posterior, esto para que haya una luz prácticamente constante pero que a su vez cuando el objeto se encuentre en otro intervalo de distancias distinto al anterior, el LED correspondiente a dicho intervalo anterior se apague. Es importante recalcar que es necesaria una medida de distancia al principio del void loop() ya que no se puede entrar a ningún bucle while sin una medida de distancia inicial.

## Particularidades: 
El buzzer de nuestro kit no tiene una frecuencia variable por lo que no hemos podido implementar la funcionalidad extra con la función tone().

## Funcionalidad extra:
Hemos añadido un buzzer de 12V DC al circuito y una función "sonido()" en la cual podemos modificar tanto el tiempo de duración del sonido como el tiempo para que se vuelva a reproducir. Para el LED verde el sonido tiene una duración larga y bien separada, el LED amarillo tiene una duración media y una separación algo más corta y el LED rojo tiene una duración corta y una separación muy corta, asimilandose a como indican los sensores de parking de un coche la proximidad a una pared o cualquier otro objeto.


## Video del funcionamiento 
[Ver vídeo](https://youtube.com/shorts/b_PffGOQaho?feature=share)

## Video del funcionamiento (funcionalidad extra)
[Ver vídeo](https://youtube.com/shorts/z_MSo2k9vLM)


## Esquemático del circuito (TINKERCAD):
![](esquematico_p5.png)

## Esquemático del circuito funcionalidad extra (TINKERCAD):
![](esquematico_funcion_extra.png)
