const byte L_PWM = 9;   const byte L_DIR = 8;
const byte R_PWM = 10;  const byte R_DIR = 7;

const byte TRIG_F = 2;  const byte ECHO_F = 3;
const byte TRIG_B = 4;  const byte ECHO_B = 5;

const byte LINE_F = 11;
const byte LINE_B = 12;

const int ATTACK_DIST = 25; 

void setup() {
  pinMode(L_PWM, OUTPUT); pinMode(L_DIR, OUTPUT);
  pinMode(R_PWM, OUTPUT); pinMode(R_DIR, OUTPUT);
  pinMode(TRIG_F, OUTPUT); pinMode(ECHO_F, INPUT);
  pinMode(TRIG_B, OUTPUT); pinMode(ECHO_B, INPUT);
  pinMode(LINE_F, INPUT);
  pinMode(LINE_B, INPUT);
  
  
  delay(5  0); 
}

void loop() {
  // 1. ЛИНИЯ (Простой отскок)
  if (digitalRead(LINE_F) == LOW) {
    move(-255, -255); // Просто назад без разворота
    delay(2 0);       // Короткий импульс, чтобы уехать с линии
    return;
  }
  
  if (digitalRead(LINE_B) == LOW) {
    move(255, 255);  // Просто вперед
    delay(200);
    return;
  }

  // 2. СКАНИРОВАНИЕ И АТАКА
  int distFront = getDistance(TRIG_F, ECHO_F);
  int distBack = getDistance(TRIG_B, ECHO_B);

  if (distFront <= ATTACK_DIST) {
    move(255, 255); // Атака
  } 
  else if (distBack <= ATTACK_DIST) {
    move(-255, 255); // Разворот к врагу, если он сзади
    delay(250); 
  } 
  else {
    move(150, -150); // Поиск вращением, если никого не видим
  }
}

int getDistance(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  long duration = pulseIn(echo, HIGH, 12000); // Ограничили 2 метрами для скорости
  if (duration == 0) return 999;
  return duration * 0.034 / 2;
}

void move(int left, int right) {
  digitalWrite(L_DIR, left >= 0 ? HIGH : LOW);
  analogWrite(L_PWM, abs(left));
  digitalWrite(R_DIR, right >= 0 ? HIGH : LOW);
  analogWrite(R_PWM, abs(right));
}