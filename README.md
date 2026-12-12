# Driver para buzzer con arduino y raspberry pi 

este es un driver que permite reproducir canciones con un buzzer pasivo, dadas las notas de la canción y la duración de cada nota, en este proyecto se hace un pequeño port de algunas funciones de la libreria arduino para manejar los gpio en la raspberry pi, como _pinMode()_, _digitalWrite()_, _digitalRead()_, _millis()_, _delay()_, _delayMicroseconds()_, para por medio de estas funciones reproducir melodias en un buzzer.

## Compilación

El proyecto de raspberry pi se puede compilar con el comando 

**gcc -o buzzer_raspberry main.c file.c music.c gpio.c time.c sintax.c**

estando en el directorio donde se encuentra el main del proyecto.

## circuito

para proteger los pines de la Raspberry pi de la corriente que puede salir del buzzer, se realizo la siguiente conexion, con un transistor 2N2222, un diodo 1N4007 y dos resistencias con valores de 1k omhnios y 10k ohmnios.


tambien es recomendable usar un interruptor para cortar la alimentación del circuito cuando no se este ejecutando el programa en la raspberry pi, para evitar el comportamiento de los pines de la raspberry tras la ejecución del programa pueda quemar algun componente.

## modulos

a partir de ahora se explicara la funcionalidad de los diferentes modulos del proyecto.

### gpio

este modulo se encarga de manejar los gpio's de la raspberry pi,  en este modulo se portean algunas funciones de la libreria de arduino para modificar el estado de los pines, estas funciones hacen uso del archivo __/dev/gpiomem__ donde estan mapeadas las direcciones de memoria reservadas para los registros que se comunican con los gpio's, por medio del **syscall** __mmap__ se hace un mapeo de estas direcciones de la memoria RAM al addres space del proceso del driver, lo que permite acceder mas facilmente a estos registros para su lectura y modificación, para mas información sobre como manipularlos registros para comunicarse con los gpio consulte [el capitulo 5 del manual de perifericos de ARM](https://pip-assets.raspberrypi.com/categories/545-raspberry-pi-4-model-b/documents/RP-008248-DS-1-bcm2711-peripherals.pdf#page=66).

## time

este modulo se encarga de portear algunas funciones para controlar el tiempo de la libreria de arduino a la raspberry pi, haciendo uso de los **syscalls** __nanosleep__ y __clock_gettime__ que permiten detener el proceso y leer el tiempo transcurrido respectivamente en nanosegundos, sin embargo debido al planificador del sistema operativo pueden presentarse ciertas latencias que afectan la presición y el tiempo real de estas funciones.

## file

este modulo se encarga de abrir un archivo del sistema operativo, sea en modo lectura escritura o ambos, valida que se el archivo se abrio exitosamente y devuelve el descriptor del archivo.

## music

este es el modulo que se encarga de reproducir las notas musicales y reproducir melodias con ellas, para ello usa el principio de que una nota musical se determina por la frecuencia de su vibración, para hacer vibrar el buzzer, ese numero de veces por segundo.
para este proyecto se toma la afinación estandar de tomar el A4 a 440**hz**, y se tienen disponibles 6 octavas para utilizar.


cada nota esta representada usando el sistema anglosajon, segida de la octava en la que se encuentra, por ejemplo el C de la tercera octava esta representado como C_3 y los bemoles y sostenidos se representan usando las notas que tienen a una segunda menor por arriba y por abajo, seguida de su octava, por ejemplo el A bemol o Sol sostenido de la cuarta octava se representa como G_A_4, y para indicar el final de las canciones hay una nota especial la nota END.

el modulo tambien permite variar el timbre de las notas, modificando el porcentaje del tiempo del periodo en que la onda de una nota esta en su nivel alto y nivel bajo, hay 3 posibles opciones para ello, la primera es para la mitad del tiempo arriba y la mitad del tiempo abajo, y en el modulo esta nombrada como __half__, y convencionalmente se asocia con el numero 2, luego esta la opción de 2/3 del tiempo arriba y 1/3 del tiempo abajo nombrada como __two_third__ y convencionalmente se asocia tambien con el 3, y la ultima opción es 3/4 del tiempo arriba y 1/4 del tiempo abajo, nombrada como __quarter__ y asocida con el numero 4.

resumidamente los diferentes tipos de división del periodo de una nota que se tienen son:

* 1/2 del tiempo arriba: __half__, 2
* 2/3 del tiempo arriba: __twp_third__, 3
* 3/4 del tiempo arriba: __quarter__, 4

para las canciones, las cuales son un arreglo de distintas notas con sus duraciones, entre otras propiedades, se toma en cuenta principalmente la duración de una negra dentro de la canción, y se toman los otros dos tempos, la blanca y la corchea como el doble del tiempo de la negra y la mitad del tiempo de la negra respectivamente, y cada canción tiene tambien su propio tiempo de silencio para que se da tras reproducir cada nota.
