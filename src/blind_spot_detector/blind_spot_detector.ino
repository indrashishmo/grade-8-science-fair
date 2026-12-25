int left_led_pin = 12;
int right_led_pin = 10;
int center_led_pin = 11;
int buzzer_pin = 13;

int right_direction = 1;
int left_direction = 0;
int right_trig_pin = 7;
int right_echo_pin = 4;
int left_trig_pin = 9;
int left_echo_pin = 8;

int duration = 0;
int distance = 0;
int safe_distance_cm = 20;

void setup() {
  pinMode(left_led_pin, OUTPUT);
  pinMode(right_led_pin, OUTPUT);
  pinMode(center_led_pin, OUTPUT);
  pinMode(buzzer_pin, OUTPUT);
  Serial.begin(9600);
  pinMode(right_trig_pin, OUTPUT);
  pinMode(right_echo_pin, INPUT);
  pinMode(left_trig_pin, OUTPUT);
  pinMode(left_echo_pin, INPUT);
}

void loop() {
  measure_distance(right_trig_pin, right_echo_pin, right_led_pin);
  measure_distance(left_trig_pin, left_echo_pin, left_led_pin);
  // for(int i = 0; i < 3; i++) {
  //   Serial.print("Beep cycle");
  //   Serial.println(i+1);
  //   tone(buzzer_pin, 1000);
  //   delay(1000);
  //   noTone(buzzer_pin);
  //   delay(2000);
  // }

  if (Serial.available() > 0) {
    // Serial.println("Ujan1");
    int hazard = Serial.read();
    // int hazard = 0;
    digitalWrite(buzzer_pin, hazard);
    // if(hazard == 1) {
    //   tone(buzzer_pin, 1000);
    //   delay(1000);
    //   noTone(buzzer_pin);
    // }
  }
}

void measure_distance(int trig_pin, int echo_pin, int led_pin) {
  digitalWrite(trig_pin, HIGH);
  delayMicroseconds(500);
  digitalWrite(trig_pin, LOW);
  duration = pulseIn(echo_pin, HIGH);
  distance = (duration * 0.0343) / 2;
  
  if (distance > 0 && distance < safe_distance_cm) {
    digitalWrite(led_pin, 1);
    Serial.println(distance);
    delay(100);
  } else {
    digitalWrite(led_pin, 0);
  }
}
