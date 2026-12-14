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

void setup() {
  // put your setup code here, to run once:

}

void loop() {
  // put your main code here, to run repeatedly:

}
//Чето я устал, спать наверное пойду
