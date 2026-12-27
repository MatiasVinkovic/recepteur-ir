#include <Arduino.h>
#include <IRremote.hpp>

#define PIN_IR 2
#define PIN_LED 5
#define PIN_RELAY 8

typedef enum{
  ETAT_ETEINT, 
  ETAT_ALLUME
} Etat_relais;

typedef struct {
  Etat_relais etat;
}sm_t;


// Fonction de mise à jour machine à état
static void update_sm(sm_t *sm){
  //on fait un switch qui tourne
  switch(sm->etat){
    case ETAT_ETEINT:
      digitalWrite(PIN_RELAY, HIGH);
      Serial.println("allumer");
      sm->etat = ETAT_ALLUME;
      break;
    case ETAT_ALLUME:
      digitalWrite(PIN_RELAY, LOW);
      Serial.println("eteint");
      sm->etat = ETAT_ETEINT;
      break;
  }


}
//Déclaration de la machine à état du relais
sm_t sm_relais;

void setup() {
  Serial.begin(9600);
  IrReceiver.begin(PIN_IR, USE_DEFAULT_FEEDBACK_LED_PIN, ENABLE_LED_FEEDBACK); // Pin 2 is IR signal input
  
  pinMode(5, OUTPUT);
  pinMode(8, OUTPUT);

  //par défaut, le relais est éteint, car le pin LOW
  sm_relais.etat = ETAT_ETEINT;

}

void loop() {

  if (IrReceiver.decode()) {
    IrReceiver.printIRResultShort(&Serial);
    if (IrReceiver.decodedIRData.command == 0x1B) {
      update_sm(&sm_relais); //mettre ) jour l'état du relais
    }
    IrReceiver.resume(); // Enable receiving of the next IR frame
  }
}