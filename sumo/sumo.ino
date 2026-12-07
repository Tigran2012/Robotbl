#include <Wire.h>
#include <Adafruit_VL53L0X.h>

Adafruit_VL53L0X lox = Adafruit_VL53L0X();

// Пины для левого мотора
#define leftIn1 5
#define leftIn2 6

// Пины для правого мотора
#define rightIn3 9
#define rightIn4 10

#define sensor 3

int distance = 0;
bool sensorOK = false;
int d = 255;
int speed = 200;
int bspeed = 150;

void setup() {
  // Устанавливаем пины как выходы
  pinMode(leftIn1, OUTPUT);
  pinMode(leftIn2, OUTPUT);
  pinMode(rightIn3, OUTPUT);
  pinMode(rightIn4, OUTPUT);
  pinMode(sensor, INPUT);

  Serial.begin(9600); // Для отладки через монитор порта

  // Инициализация датчика VL53L0X
  if (!lox.begin()) {
    Serial.println("Failed to boot VL53L0X");
    while (1);
  }
  Serial.println("VL53L0X sensor online!");
  sensorOK = true;
}

void loop() {
  if (sensorOK) {
    VL53L0X_RangingMeasurementData_t measure;
    lox.rangingTest(&measure, false);

    int line = digitalRead(sensor);
    distance = measure.RangeMilliMeter;
    if (line == 1){
      if (distance <= d && distance > 35) {
        forward();
        Serial.println("Turning left");
      } else {
        turnLeft();
        Serial.println("Moving forward");
      }
    }
    else{
      back();
    }
  }
  delay(1); // Задержка для стабильности
}

void forward() {
  analogWrite(leftIn1, speed);
  analogWrite(leftIn2, HIGH);
  analogWrite(rightIn3, speed);
  analogWrite(rightIn4, HIGH);
}

void turnLeft() {
  analogWrite(leftIn1, LOW);   // Левые колёса останавливаются
  analogWrite(leftIn2, LOW);
  analogWrite(rightIn3, bspeed); // Правые колёса едут вперёд
  analogWrite(rightIn4, HIGH);
}
void back() {
  analogWrite(leftIn1, speed);
  analogWrite(leftIn2, LOW);
  analogWrite(rightIn3, speed);
  analogWrite(rightIn4, LOW);
}
