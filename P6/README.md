# P6-Reed switch

## Autores: 
Nuria Rosales Díaz y David De Pablo Corral

## Objetivo de la práctica: 
Construir el circuito para que al acercar un imán al reed switch, detecte si este está cerca o no. Y al mismo tiempo que se va visualizando en el serial si el iman está cerca, colocar un LED que se ilumine cuando el imán esté siendo detectado, y que se apague cuando el imán se aleja del reed switch.

## Resumen del trabajo: 
En esta práctica hemos conectado el pin del reedswitch mediante una resistencia pulldown, es decir a tierra a través de una resistencia de 10kΩ. También hemos conectado un LED verde con una resistencia de 220Ω cuya función es encenderse al acercar el imán al reedswitch y apagarse al alejarlo.

## Particularidades: 
En prácticas anteriores usábamos interrupciones para acciones instantáneas, pero en esta el reed switch debe desencadenar un proceso continuo. Esto nos obliga a separar el código en detección y ejecución, es decir, en nuestro código no se ejecuta una acción al detectarse la interrupción sino que la interrupción provoca el cambio de un flag y este cambio es el que a su vez provoca la acción, así evitando bloquear el sistema, ya sea con el LED encendido continuamente o con la alarma permanente de la funcionalidad extra.

## Funcionalidad extra:
Como funcionalidad extra hemos decidido simular una alarma activa que solo se detendrá cuando acerquemos el imán al reedswitch, nos hemos basado en el sistema de alarmas verisure de securitas direct, cuya alarma se detiene al pasar una key sobre un sensor. Además hemos implementado la secuencia de LEDs de distintos colores y pitidos intermitentes utilizando los flags (true o false) de "estadoAlarma" para que varíe la combinación y simule el comportamiento de una alarma. Para la alarma hemos utilizado los pines R y B de un LED RGB, conectados cada uno a una resistencia de 220Ω, y el ánodo común conectado a tierra, por otro lado hemos añadido un buzzer (transductor electromagnético) para el pitidio intermitente. El reedswitch lo hemos conectado de la misma forma que en el circuito principal de la práctica.

## Video del funcionamiento 
[Ver vídeo](https://youtube.com/shorts/O_Lspnber-w)

## Video del funcionamiento (funcionalidad extra)
[Ver vídeo](https://youtu.be/q6sg0vo-Tyc)

## Aclaración sobre los circuitos:
Hemos puesto un interruptor sustituyendo al reedswitch ya que en TINKERCAD no existe este componente.

## Esquemático del circuito (TINKERCAD):
![](esquemático_p6.png)

## Esquemático del circuito funcionalidad extra (TINKERCAD):
![](esquemático_p6_función_extra.png)

