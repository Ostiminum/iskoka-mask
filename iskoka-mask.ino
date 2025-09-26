#include <Servo.h>

const int BUTTON_PIN = 2;
const int SERVO_1_PIN = 9;
const int SERVO_2_PIN = 10;

const int COOLDOWN = 1000;

Servo servo1, servo2;

bool status_ng_button, giduot_pa_ang_button, nakaabre_ba_ang_mask;

void iabri_ang_mask() {
  servo1.write(180);
  servo2.write(0);
}

void i_sirado_ang_mask() {
  servo1.write(0);
  servo2.write(180);
}

void i_lihok_and_mask() {
  if (nakaabre_ba_ang_mask)
      i_sirado_ang_mask();
    else
      iabri_ang_mask();
    
    nakaabre_ba_ang_mask = !nakaabre_ba_ang_mask;
    Serial.println((nakaabre_ba_ang_mask) ? "MASK OPEN!" : "MASK CLOSE!");

    delay(COOLDOWN);
}

void ayusa_nato_ni_bi() {
  String s = Serial.readString();
  
  i_lihok_ang_mask();
}

void setup() {
  Serial.begin(9600);

  pinMode(BUTTON_PIN, INPUT);  

  servo1.attach(SERVO_1_PIN);
  servo2.attach(SERVO_2_PIN);

  i_sirado_ang_mask();

  giduot_pa_ang_button = false;
  nakaabre_ba_ang_mask = false;
}

void loop() {
  // // kung i-debug ang servo lng kay kani na function i-call tapos i-comment ang uban sa code block
  // ayusa_nato_ni_bi();

  status_ng_button = digitalRead(BUTTON_PIN);

  if (status_ng_button == HIGH) {
    giduot_pa_ang_button = true;
  } else if (status_ng_button == LOW && giduot_pa_ang_button) {
    giduot_pa_ang_button = false;
    
    i_lihok_ang_mask();
  }
}