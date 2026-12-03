
/*
  practica 03 - sistemas dixitais

  descripcion:

  este programa sirve para controlar seis leds de diferentes
  colores utilizando el monitor serie de arduino

  para utilizarlo tenemos que conectar los seis leds a los
  pins del 12 al 7 y despues abrir el monitor serie para
  escribir el nombre del color que queremos encender

  cuando escribimos un color, arduino busca el led que
  corresponde a esa palabra y empieza a encenderlo y
  apagarlo continuamente

  el tiempo que permanece encendido y apagado cada led
  se controla mediante una variable llamada tempo, que
  podemos cambiar para modificar la velocidad del parpadeo

  tambien utilizamos #define para poner nombres a los pins
  y creamos funciones para no tener que repetir las mismas
  instrucciones muchas veces

  autor: kevin
  fecha: 03/12/2026
*/


/*
  definicion de los pins

  utilizamos #define para poner un nombre a cada pin de arduino
  por ejemplo, cuando escribimos naranja, arduino entiende
  que nos referimos al pin numero 12
  esto hace que el programa sea mas facil de leer y que
  podamos cambiar los numeros sin tener que buscarlos
  por todo el codigo
*/

#define NARANJA 12
#define BLANCO 11
#define AMARILLO 10
#define VERDE 9
#define ROJO 8
#define AZUL 7


/*
  variables del programa

  la variable tempo sirve para controlar cuanto tiempo
  permanece encendido y apagado cada led
  la variable led es de tipo string y sirve para guardar
  el nombre del color que escribimos en el monitor serie
  al principio esta vacia porque todavia no hemos elegido
  ningun color
*/

int tempo = 500;

String led = "";


/*
  funcion setup lo que hacce esta funcion se ejecuta una sola vez cuando iniciamos
  o reiniciamos arduino
  aqui configuramos los seis pins como salidas para que
  puedan encender y apagar los leds
  tambien iniciamos la comunicacion con el ordenador
  para poder utilizar el monitor serie
*/

void setup() {

  /* configuramos los seis pins como salidas digitales
     output indica que arduino puede enviar señales
     para encender y apagar los leds */

  pinMode(NARANJA, OUTPUT);
  pinMode(BLANCO, OUTPUT);
  pinMode(AMARILLO, OUTPUT);
  pinMode(VERDE, OUTPUT);
  pinMode(ROJO, OUTPUT);
  pinMode(AZUL, OUTPUT);


  /* iniciamos la comunicacion entre arduino y el ordenador
     el numero 9600 indica la velocidad de comunicacion
     tenemos que poner la misma velocidad en el monitor serie */

  Serial.begin(9600);


  /* mostramos un mensaje para indicar al usuario que puede
     escribir el nombre del color que quiere utilizar */

  Serial.println("introduce a cor do led:");
  Serial.println("naranja, blanco, amarillo, verde, rojo ou azul");
}


/*
  funcion loop

  esta funcion se repite continuamente mientras arduino
  este encendido
   su trabajo es comprobar si el usuario ha escrito algun
  color en el monitor serie y decidir que led tiene que funcionar 
  para elegir el led utilizamos if y else if, de esta forma
  podemos comprobar los diferentes colores
*/

void loop() {

  /* comprobamos si hay algun dato disponible en el monitor serie
     si serial.available() es mayor que cero significa que
     el usuario ha escrito algo y podemos leerlo */

  if (Serial.available() > 0) {

    /* leemos el texto que ha escrito el usuario y lo guardamos
       en la variable led
   ,   por ejemplo, si escribimos rojo, la variable guardara
       esa palabra para poder utilizarla despues */

    led = Serial.readString();


    /* eliminamos los espacios y los saltos de linea que pueden
       aparecer al escribir en el monitor serie
       esto evita que el programa tenga problemas al comparar
       el nombre del color introducido */

    led.trim();


    /* convertimos todas las letras a minusculas
       asi podemos escribir ROJO, Rojo o rojo y el programa
       reconocera cualquiera de las tres formas */

    led.toLowerCase();


    /* antes de encender el nuevo led, llamamos a la funcion
       apagarTodos() para asegurarnos de que todos estan apagados

       asi evitamos que quede algun led encendido de la
       seleccion anterior */

    apagarTodos();


    /* comprobamos que color ha escrito el usuario
       utilizamos if y else if para comparar el texto guardado
       en la variable led con los diferentes nombres
       dependiendo del resultado, llamamos a controlarLED()
       indicando el pin que corresponde a cada color */

    if (led == "naranja") {

      /* si escribimos naranja seleccionamos el pin 12 */

      controlarLED(NARANJA);

    }
    else if (led == "blanco") {

      /* si escribimos blanco seleccionamos el pin 11 */

      controlarLED(BLANCO);

    }
    else if (led == "amarillo") {

      /* si escribimos amarillo seleccionamos el pin 10 */

      controlarLED(AMARILLO);

    }
    else if (led == "verde") {

      /* si escribimos verde seleccionamos el pin 9 */

      controlarLED(VERDE);

    }
    else if (led == "rojo") {

      /* si escribimos rojo seleccionamos el pin 8 */

      controlarLED(ROJO);

    }
    else if (led == "azul") {

      /* si escribimos azul seleccionamos el pin 7 */

      controlarLED(AZUL);

    }
    else {

      /* si escribimos una palabra que no coincide con ningun
         color, mostramos un mensaje indicando que no es valido */

      Serial.println("cor non valida");

    }


    /* mostramos un mensaje para que el usuario sepa que puede
       introducir otro color en el monitor serie */

    Serial.println("introduce outra cor:");
  }
}


/*
  funcion controlar led

  esta funcion sirve para encender y apagar cualquiera de
  los seis leds sin tener que crear una funcion para cada uno

  recibe un numero mediante la variable pin, ese numero
  indica que led queremos controlar

  por ejemplo
  controlarLED(NARANJA) utiliza el pin 12
  controlarLED(ROJO) utiliza el pin 8

  de esta manera usamos una sola funcion para todos los colores
*/

void controlarLED(int pin) {

  /* utilizamos while(true) para repetir las instrucciones
     continuamente mientras no se introduzca otro color

     esto permite que el led siga parpadeando sin parar */

  while (true) {

    /* encendemos el led seleccionado
       high significa que enviamos una señal para encenderlo */

    digitalWrite(pin, HIGH);


    /* esperamos el tiempo indicado en la variable tempo
       durante este tiempo el led permanece encendido */

    delay(tempo);


    /* apagamos el led seleccionado
       low significa que dejamos de enviar la señal de encendido */

    digitalWrite(pin, LOW);


    /* esperamos otra vez el tiempo indicado en tempo
       durante este tiempo el led permanece apagado */

    delay(tempo);


    /* comprobamos si el usuario ha escrito otro color mientras
       el led estaba parpadeando si hay algun dato disponible utilizamos break para salir
       del while y poder leer el nuevo color */

    if (Serial.available() > 0) {

      break;

    }
  }
}


/*
  funcion apagar todos
  esta funcion sirve para apagar los seis leds al mismo tiempo
  la utilizamos cuando queremos cambiar de un color a otro
  para asegurarnos de que el led anterior queda apagado
  asi evitamos repetir las mismas instrucciones en diferentes
  partes del programa y conseguimos que sea mas facil de modificar
*/

void apagarTodos() {

  /* apagamos el led naranja conectado al pin 12 */

  digitalWrite(NARANJA, LOW);


  /* apagamos el led blanco conectado al pin 11 */

  digitalWrite(BLANCO, LOW);


  /* apagamos el led amarillo conectado al pin 10 */

  digitalWrite(AMARILLO, LOW);


  /* apagamos el led verde conectado al pin 9 */

  digitalWrite(VERDE, LOW);


  /* apagamos el led rojo conectado al pin 8 */

  digitalWrite(ROJO, LOW);


  /* apagamos el led azul conectado al pin 7 */

  digitalWrite(AZUL, LOW);
}
