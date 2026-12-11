#include <SPI.h>
#include <SD.h>
#include <NimBLEDevice.h>
#include <NimBLEScan.h>
#include <Crypto.h>
#include <SHA256.h>


// ESP32-S3 SPI pin configuration
#define SD_CS    10
#define SD_SCK   12
#define SD_MOSI  11
#define SD_MISO  13

SPIClass sdSPI(FSPI);

const char *filename = "/evidence_hash.csv";
NimBLEScan* bleScanner = nullptr;

const int SCAN_TIME = 5;
const int SCAN_INTERVAL = 10000;
String previousHash = "0000000000000000000000000000000000000000000000000000000000000000";
String calculateSHA256(String data) {
  SHA256 sha;
  uint8_t digest[32];

  sha.reset();

  sha.update(
    (const uint8_t*)data.c_str(),
    data.length()
  );

  sha.finalize(digest, sizeof(digest));

  char output[65];

  for (int i = 0; i < 32; i++) {
    sprintf(output + (i * 2), "%02x", digest[i]);
  }

  output[64] = '\0';

  return String(output);
}

void setup() {
  Serial.begin(115200);
  delay(1500);
  
  // Initialize BLE

/*
NimBLEDevice::init("Forensic_Collector");
bleScanner = NimBLEDevice::getScan();

bleScanner->setActiveScan(true);
bleScanner->setInterval(100);
bleScanner->setWindow(99);

Serial.println("BLE scanner initialized!");
*/
  Serial.println("\n================================");
  Serial.println(" MOBILE FORENSIC EVIDENCE SYSTEM");
  Serial.println("================================");

  // Initialize SPI
  sdSPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);

  // Initialize SD card
  Serial.println("Initializing SD card...");

  if (!SD.begin(SD_CS, sdSPI)) {
    Serial.println("ERROR: SD card initialization failed!");
    return;
  }

  Serial.println("SD card detected successfully!");

  // Check card size
  uint64_t cardSize = SD.cardSize() / (1024 * 1024);

  Serial.print("Card Size: ");
  Serial.print(cardSize);
  Serial.println(" MB");

  File file = SD.open(filename, FILE_READ);

if (!file) {
  Serial.println("ERROR: Cannot open evidence file!");
  return;
}

Serial.print("Stored evidence file size: ");
Serial.println(file.size());

Serial.println("----- STORED EVIDENCE -----");

while (file.available()) {
  Serial.write(file.read());
}

file.close();

Serial.println("\n----- READBACK COMPLETE -----");

  file.close();

  Serial.println("Evidence file ready!");

  // Write a test evidence record
  //writeEvidence("EV001", "SD card test successful");

  // Read evidence file
  readEvidence();
}

void loop() {
  // Waiting - SD readback runs once in setup()
}


void writeEvidence(const char *id, const char *event) {
  uint32_t timestamp = millis();

  String recordData = String(id) + "," +
                      String(event) + "," +
                      String(timestamp) + "," +
                      previousHash;

  String currentHash = calculateSHA256(recordData);

  File file = SD.open(filename, FILE_APPEND);

  if (!file) {
    Serial.println("ERROR: Unable to write evidence!");
    return;
  }

  file.print(id);
  file.print(",");
  file.print(event);
  file.print(",");
  file.print(timestamp);
  file.print(",");
  file.print(previousHash);
  file.print(",");
  file.println(currentHash);

  file.flush();
  file.close();

  previousHash = currentHash;

  Serial.println("Evidence record saved successfully!");
  Serial.print("SHA-256: ");
  Serial.println(currentHash);
}

void readEvidence() {
  File file = SD.open(filename, FILE_READ);

  if (!file) {
    Serial.println("ERROR: Unable to read evidence!");
    return;
  }

  Serial.println("\n----- STORED EVIDENCE -----");
  Serial.print("File size: ");
Serial.println(file.size());

  while (file.available()) {
    Serial.write(file.read());
  }

  file.close();

  Serial.println("\n---------------------------");
}

void scanAndStore() {

  Serial.println("\nScanning nearby BLE devices...");

  NimBLEScanResults results =
      bleScanner->getResults(SCAN_TIME * 1000, false);

  int count = results.getCount();

  Serial.print("Devices detected: ");
  Serial.println(count);

  for (int i = 0; i < count; i++) {

    const NimBLEAdvertisedDevice* device =
        results.getDevice(i);

    String address = String(device->getAddress().toString().c_str());

    String name = device->haveName()
                    ? String(device->getName().c_str())
                    : String("Unknown");

    int rssi = device->getRSSI();

    char event[200];

    snprintf(event, sizeof(event),
             "Address=%s;Name=%s;RSSI=%d dBm",
             address.c_str(), name.c_str(), rssi);

    char id[20];
    snprintf(id, sizeof(id), "BLE%03d", i + 1);

    writeEvidence(id, event);

    Serial.println(event);
  }

  bleScanner->clearResults();
}
