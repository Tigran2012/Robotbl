//Лабиринт по правилу правой руки
#include <Wire.h>
#include <Adafruit_VL53L0X.h>

Adafruit_VL53L0X lox = Adafruit_VL53L0X();

#define Lspd 6
#define Lrt 7
#define Rspd 9
#define Rrt 10

int distance = 0;
bool sOK = false;
int rSpeed = 255;
int mSpeed = 200;
int d = 300;

void setup() {
  
  pinMode(Lspd, OUTPUT);
  pinMode(Lrt, OUTPUT);
  pinMode(Rspd, OUTPUT);
  pinMode(Rrt, OUTPUT);
  
  Serial.begin(9600);

  if (!lox.begin()) {
    Serial.println("Failed to boot VL53L0X");
    while (1);
  }
  
  Serial.println("VL53L0X sensor online!");
  sensorOK = true;
  delay(100);
}

void loop() {
  if(sensorOK) {
    VL53L0X_RangingMeasurementData_t measure;
    lox.rangingTest(&measure, false);
    
    distance = measure.RangeMilliMeter;
    forward();
    if (distance < 100 && distance > 20){
      forward();
      delay(10);
    else {
      right();
    }
  }
}

void forward(){
  analogWrite(Lspd, mSpeed);
  analogWrite(Rspd, mSpeed);
  digitalWrite(Lrt, HIGH);
  digitalWrite(Rrt, HIGH);
}

void right(){
  analogWrite(Lspd, rSpeed);
  analogWrite(Rspd, rSpeed);
  digitalWrite(Lrt, HIGH);
  digitalWrite(Rrt, LOW);
}
//Готова
