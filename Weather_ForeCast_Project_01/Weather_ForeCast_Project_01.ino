#include <DHT11.h>

#define MQ135_AO_PIN 25
#define DPIN 13
#define LED1 25
#define LED2 27
#define LED3 26
#define LDRPIN 32

int analogPin = 35;
int rain_sensor = 34;

DHT11 dht(DPIN);

void setup() {

  Serial.begin(115200);

  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);
  digitalWrite(LED1, HIGH);
  digitalWrite(LED2, HIGH);
  digitalWrite(LED3, HIGH);

}

void loop() {

  delay(5000);

  int rainSensing = analogRead(rain_sensor);
  Serial.print("Rain Value    : ");
  Serial.println(rainSensing);

  int analogValue = analogRead(MQ135_AO_PIN);
  Serial.print("Air Level     : ");
  Serial.println(analogValue);

  int soundLevel = analogRead(analogPin);
  Serial.print("Sound Level   : ");
  Serial.println(soundLevel);

  float tc = dht.readTemperature();  //Read Temperature in C
  float tf = dht.readTemperature();  //Read Temperature in F
  int hu = dht.readHumidity();       //Read Humidity

  Serial.print("Temperature   : ");
  Serial.print(tc);
  Serial.print(" C |  ");
  Serial.print(tf);
  Serial.println(" F ");
  Serial.print("Humidity      : ");
  Serial.println(hu);

  int value = analogRead(LDRPIN);
  Serial.print("LDR Value     : ");
  Serial.println(value);

}
