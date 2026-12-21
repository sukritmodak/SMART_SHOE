/*
  SMART_SHOE / DigiWALK - ESP32-C3 SuperMini BLE ultrasonic firmware
  Sends CSV notifications: front,left,right,lower followed by newline.
  Invalid/no echo is 999 cm.
  HC-SR04 ECHO is 5V: use a voltage divider to bring it down to 3.3V.
*/
#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

static const uint8_t NUM_SENSORS = 4;
static const uint8_t TRIG_PINS[NUM_SENSORS] = {0, 1, 3, 4};
static const uint8_t ECHO_PINS[NUM_SENSORS] = {5, 6, 7, 10};
static const uint32_t ECHO_TIMEOUT_US = 25000UL;
static const uint32_t SENSOR_GAP_MS = 60;
#define NUS_SERVICE_UUID "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
#define NUS_TX_UUID      "6E400003-B5A3-F393-E0A9-E50E24DCCA9E"

BLECharacteristic *txCharacteristic = nullptr;
volatile bool bleConnected = false;

class ServerCallbacks final : public BLEServerCallbacks {
  void onConnect(BLEServer *server) override { bleConnected = true; }
  void onDisconnect(BLEServer *server) override {
    bleConnected = false;
    BLEDevice::startAdvertising();
  }
};

float readDistanceCm(uint8_t trigPin, uint8_t echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(3);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  uint32_t duration = pulseIn(echoPin, HIGH, ECHO_TIMEOUT_US);
  if (duration == 0) return 999.0f;
  float cm = duration * 0.0343f * 0.5f;
  if (cm < 2.0f || cm > 400.0f) return 999.0f;
  return cm;
}

void setup() {
  Serial.begin(115200);
  for (uint8_t i=0; i<NUM_SENSORS; i++) {
    pinMode(TRIG_PINS[i], OUTPUT);
    digitalWrite(TRIG_PINS[i], LOW);
    pinMode(ECHO_PINS[i], INPUT);
  }
  BLEDevice::init("ESP32C3-Sonar");
  BLEServer *server = BLEDevice::createServer();
  server->setCallbacks(new ServerCallbacks());
  BLEService *service = server->createService(NUS_SERVICE_UUID);
  txCharacteristic = service->createCharacteristic(
    NUS_TX_UUID, BLECharacteristic::PROPERTY_NOTIFY
  );
  txCharacteristic->addDescriptor(new BLE2902());
  service->start();
  BLEAdvertising *advertising = BLEDevice::getAdvertising();
  advertising->addServiceUUID(NUS_SERVICE_UUID);
  advertising->setScanResponse(true);
  BLEDevice::startAdvertising();
  Serial.println("ESP32-C3 BLE ultrasonic system ready");
}

void loop() {
  int d[NUM_SENSORS];
  for (uint8_t i=0; i<NUM_SENSORS; i++) {
    float cm = readDistanceCm(TRIG_PINS[i], ECHO_PINS[i]);
    d[i] = (cm >= 999.0f) ? 999 : (int)(cm + 0.5f);
    delay(SENSOR_GAP_MS);
  }
  char packet[24];
  snprintf(packet, sizeof(packet), "%d,%d,%d,%d\n", d[0], d[1], d[2], d[3]);
  Serial.print(packet);
  if (bleConnected && txCharacteristic) {
    txCharacteristic->setValue((uint8_t*)packet, strlen(packet));
    txCharacteristic->notify();
  }
  delay(150);
}
