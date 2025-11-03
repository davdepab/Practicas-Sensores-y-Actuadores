# P4-encoder 

## Autores: 
Nuria Rosales Díaz y David De Pablo Corral


## Objetivo de la práctica: 
El objetivo de la práctica es obtener la velocidad angular (en rpm) de un encoder construido con un optointerruptor y un disco con muesca. Además también hay que medir el tren de pulsos emitido por el sensor óptico del optointerrupto haciendo uso de las interrupciones


## Resumen del trabajo: 
Para el código hemos utilizado el código del ejercicio 2.1. (interruptor_interrupciones_antirrebotes.ino) para implementar las interrupciones en el tren de pulsos. En el hardware hemos montado el circuito con el optointerruptor en la protoboard y girando un disco gracias a la alimentación del motor, el cual activaremos con un interruptor con una resistencia de 10 kΩ. De esta forma visualizábamos en pantalla la velocidad angular y el tren de pulsos del encoder


## Particularidades: 
Hemos tenido varios problemas a la hora de implementar este circuito. Se nos ha roto el optointerruptor, y al conseguir otro nuevo, hemos visto que no encajaba en la estructura donde teniamos un motor girando el disco que se colocaba en medio del optointerruptor. Por eso no hemos podido usar la estructura para hacer girar el disco. Pero lo hemos solucionado poniendo el optointerruptor directamente en la protoboard

## Video del funcionamiento (manualmente despacio)
[Ver vídeo](https://youtube.com/shorts/7csnuyUXnbs?si=na4jqjF-iCcJKNPt)


## Video del funcionamiento (manualmente rapido)
[Ver vídeo](https://youtube.com/shorts/pD4xg0lfrBw?si=DtcWElMu3plIPSbQ)


## Video del funcionamiento: funcionalidad extra (motor)
[Ver vídeo](https://youtube.com/shorts/8TbPS8J_Z4I?si=b2VjB_BsZQWWBL-t)

## Esquemático del circuito (TINKERCAD):
![](https://github.com/urjc-docencia-sensores-actuadores/p4-encoder-davdepab/blob/main/p4_esquematico.png)

## Esquemático del circuito: funcionalidad extra (TINKERCAD):
![](https://github.com/urjc-docencia-sensores-actuadores/p4-encoder-davdepab/blob/main/p4%20_esquematico_funcionalidad_extra.png)
