# P4-encoder 

## Autores: 
Nuria Rosales Díaz y David De Pablo Corral


## Objetivo de la práctica: 
El objetivo de la práctica es obtener la velocidad angular (en rpm) de un encoder construido con un optointerruptor y un disco con muesca. Además también hay que medir el tren de pulsos emitido por el sensor óptico del optointerrupto haciendo uso de interrupciones


## Resumen del trabajo: 
Para la implementación del código nos hemos basadoen la práctica anterior, especialmente en la funcionalidad extra donde se implementa una función antirrebote por software. Hemos construido todo el circuito sobre una base impresa en 3D donde hemos acoplado un motor DC al que le hemos encajado un disco con una muesca que gira entre el optointerruptor, para mayor comodidad al tomar las mediciones.


## Particularidades: 
Hemos tenido varios problemas a la hora de hacer esta práctica, en primer lugar, se nos ha complicado la implementación del circuito porque nuestro optointerruptor era distinto al de la datasheet y al parecer con distinta polaridad lo que ha resultado en que se quemara. Por otro lado hemos sentido confusión entre la implementación final del circuito y la información ofrecidad por la datasheet.

## Funcionalidad extra:
Hemos añadido al circuito un motor accionado por un pulsador para luego acoplar al motor el disco con muescas y además acoplar el motor y el optointerruptor a una base impresa en 3D la cual nos ha facilitado la lectura de las RPM, además de conseguir revoluciones mucho más altas. Al observar las mediciones del optointerruptor utilizando el disco accionado por el motor nos hemos fijado en que las lecturas son mucho más altas de lo que esperabamos, del orden de 100.000 RPM, creíamos que podría ser debido al ruido eléctrico producido por el motor al estar utilizando la fuente de 5V de arduino que a su vez alimenta al optointerruptor, pero nos parecía una variación enorme para ser ruído. Entonces pensamos en implementar como en la práctica anterior un sistema "antirrebotes" por software que solucionó el problema, limitando a que solo se contasen aquellos pulsos que estuviesen separados por al menos 50 ms.

## Video del funcionamiento (manualmente despacio)
[Ver vídeo](https://youtube.com/shorts/7csnuyUXnbs?si=na4jqjF-iCcJKNPt)


## Video del funcionamiento (manualmente rápido)
[Ver vídeo](https://youtube.com/shorts/pD4xg0lfrBw?si=DtcWElMu3plIPSbQ)


## Video del funcionamiento: funcionalidad extra sin antirrebotes (motor)
[Ver vídeo](https://youtube.com/shorts/8TbPS8J_Z4I?si=b2VjB_BsZQWWBL-t)

## Video del funcionamiento: funcionalidad extra con antirrebotes por software (motor)
(Muestra pulsos y RPM cada 2 segundos para que se aprecie mejor)
[Ver vídeo](https://youtube.com/shorts/cqGWUGvk7x4?feature=share)

## Esquemático del circuito (TINKERCAD):
![](https://github.com/urjc-docencia-sensores-actuadores/p4-encoder-davdepab/blob/main/p4_esquematico.png)

## Esquemático del circuito: funcionalidad extra (TINKERCAD):
![](https://github.com/urjc-docencia-sensores-actuadores/p4-encoder-davdepab/blob/main/p4%20_esquematico_funcionalidad_extra.png)
