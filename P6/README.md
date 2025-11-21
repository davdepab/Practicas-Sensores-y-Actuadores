# P6-Reed switch

## Autores: 
Nuria Rosales Díaz y David De Pablo Corral

## Objetivo de la práctica: 
Construir el circuito para que al acercar un imán al reed switch, detecte si este está cerca o no. Y al mismo tiempo que se va visualizando en el serial si el iman está cerca, colocar un LED que se ilumine cuando el imán esté siendo detectado, y que se apague cuando el imán se aleja del reed switch.

## Resumen del trabajo: 
En esta práctica lo que hemos hecho ha sido montar el circuito colocándole una resistencia de 10 kΩ al reed switch la cual hemos contecado 5V, después en el otro extremo del reed switch lo hemos conectado a tierra y por último, en el otro extremo del reed switch, le hemos colocado otro cable el cual hemos conectado con el pin 3. Y por último hemos conectado un LED para que se detecte de una forma más visual cada vez que se lea que el imán está cerca del reed switch. 
En el código hemos hecho uso de las interrupciones para que se pueda leer constantemente el estado del iman. 

## Particularidades: 
Hemos tenido algunos problemas con el código al hacerlo, ya que al pasar el imán por el reed switch, el LED lo detectaba solo durante un pulso y luego se apagaba. Es decir, si manteníamos el LED pegado, al cabo del tiempo el LED se apagaba. Esto, finalmente lo hemos solucionado. 


## Funcionalidad extra:
Como funcionalidad extra hemos decidido simular una alarma activa que solo se detendrá cuando acerquemos el imán al reedswitch, nos hemos basado en el sistema de alarmas verisure de securitas direct, cuya alarma se detiene al pasar una key sobre un sensor. Además hemos implementado la secuencia de LEDs de distintos colores y pitidos intermitentes utilizando los flags (true o false) de "estadoAlarma" para que varíe la combinación y simule el comportamiento de una alarma. Para la alarma hemos utilizado los pines R y B de un LED RGB, conectados cada uno a una resistencia de 220Ω, y el ánodo común conectado a tierra, por otro lado hemos añadido un buzzer (transductor electromagnético) para el pitidio intermitente. El reedswitch lo hemos conectado de la misma forma que en el circuito principal de la práctica.

## Video del funcionamiento 
[Ver vídeo](https://youtube.com/shorts/O_Lspnber-w)

## Video del funcionamiento (funcionalidad extra)
[Ver vídeo](https://youtu.be/q6sg0vo-Tyc)

## Aclaración sobre los circuitos:
Hemos puesto un interruptor sustituyendo al reedswitch ya que en TINKERCAD no existe el componente del reedswitch.

## Esquemático del circuito (TINKERCAD):
![](esquemático_p6.png)

## Esquemático del circuito funcionalidad extra (TINKERCAD):
![](esquemático_p6_función_extra.png)

