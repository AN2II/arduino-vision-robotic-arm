#include <Servo.h>

// Créer un tableau de 4 objets Servo
Servo servos[4];

// Angles par défaut des servos : [base, épaule, coude, pince]
int default_angles[4] = {180, 90, 90, 60};

// Variables pour stocker les angles reçus
byte angles[4];
byte prev_angles[4];

// Temps de la dernière commande reçue
unsigned long last_command_time = 0;
const unsigned long timeout_duration = 3000; // 3s d'inactivité → retour position par défaut

void setup() {
  Serial.begin(115200); // Communication série

  // Attacher les servos à leurs broches
  servos[0].attach(9);   // Servo 1 (base)
  servos[1].attach(11);  // Servo 2 (épaule)
  servos[2].attach(10);   // Servo 3 (coude)
  servos[3].attach(6);   // Servo 4 (pince) — ⚠️ correction : éviter d’avoir 2 servos sur la même broche

  // Initialiser avec les angles par défaut
  for (int i = 0; i < 4; i++) {
    servos[i].write(default_angles[i]);
    prev_angles[i] = default_angles[i];
  }
}

void loop() {
  // Lecture des 4 octets (1 par servo)
  if (Serial.available() >= 4) {
    Serial.readBytes(angles, 4);

    // Synchroniser épaule et coude avec le même angle (indice 1 et 2)
    angles[2] = angles[1];  // Le coude suit l'épaule

    for (int i = 0; i < 4; i++) {
      if (angles[i] != prev_angles[i]) {
        servos[i].write(angles[i]);
        prev_angles[i] = angles[i];
      }
    }

    last_command_time = millis(); // mise à jour du dernier signal reçu
  }

  // Si aucun signal récent → reset aux positions par défaut
  if (millis() - last_command_time > timeout_duration) {
    for (int i = 0; i < 4; i++) {
      if (prev_angles[i] != default_angles[i]) {
        servos[i].write(default_angles[i]);
        prev_angles[i] = default_angles[i];
      }
    }
  }
}
