#include <DHT.h>

#define DHTPIN 15
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

#define IR_SENSOR_PIN 4
#define PULSE_PIN 34  

void setup() {
  Serial.begin(115200);
  dht.begin();
  
  pinMode(IR_SENSOR_PIN, INPUT);
  pinMode(PULSE_PIN, INPUT);

  Serial.println("Hospital Bed Monitoring System Started");
}

void loop() {
  float temp = dht.readTemperature();
  float humidity = dht.readHumidity();
  int bedOccupancy = digitalRead(IR_SENSOR_PIN);
  
  int rawPulse = analogRead(PULSE_PIN);  
  int pulseRate = map(rawPulse, 0, 4095, 60, 140); 

  
  Serial.println("------ Patient Data ------");
  Serial.print("Temperature: ");
  Serial.print(temp);
  Serial.println(" °C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  Serial.print("Pulse Rate: ");
  Serial.print(pulseRate);
  Serial.println(" bpm");

  Serial.print("Bed Occupancy: ");
  Serial.println(bedOccupancy == 1 ? "Patient Present" : "No Patient");

  // ALERTS
  if (temp > 38.0) {
    Serial.println("🚨 ALERT: High Temperature!");
  }

  if (pulseRate > 120) {
    Serial.println("🚨 ALERT: High Pulse Rate!");
  }

  if (bedOccupancy == 0) {
    Serial.println("🚨 ALERT: Patient Left the Bed!");
  }

  Serial.println("--------------------------\n");

  delay(10000);  
}
