#include <SPI.h>
#include <SD.h>
#include <Crypto.h>
#include <SHA256.h>

// ESP32-S3 SPI pin configuration
#define SD_CS   10
#define SD_SCK  12
#define SD_MOSI 11
#define SD_MISO 13

SPIClass sdSPI(FSPI);

const char *filename = "/manual_evidence.csv";

String previousHash = "";
int evidenceCounter = 0;

// Generate SHA-256 hash
String calculateSHA256(String data) {
  SHA256 sha;
  uint8_t digest[32];

  sha.reset();

  sha.update(
    (const uint8_t *)data.c_str(),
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

// Escape event text for CSV storage
String csvEscape(String value) {
  value.replace("\"", "\"\"");
  return "\"" + value + "\"";
}

// Recover previous hash and evidence count
void recoverPreviousRecords() {
  File file = SD.open(filename, FILE_READ);

  if (!file) {
    Serial.println("Unable to read existing records.");
    previousHash = String('0', 64);
    return;
  }

  String lastLine = "";

  while (file.available()) {
    String line = file.readStringUntil('\n');
    line.trim();

    if (line.length() == 0) {
      continue;
    }

    if (line.startsWith("Evidence_ID")) {
      continue;
    }

    evidenceCounter++;
    lastLine = line;
  }

  file.close();

  if (lastLine.length() > 0) {
    int lastComma = lastLine.lastIndexOf(',');

    if (lastComma >= 0) {
      String recoveredHash = lastLine.substring(lastComma + 1);
      recoveredHash.trim();

      if (recoveredHash.length() == 64) {
        previousHash = recoveredHash;
      } else {
        Serial.println("WARNING: Last hash is invalid.");
        previousHash = String('0', 64);
      }
    }
  } else {
    previousHash = String('0', 64);
  }

  Serial.print("Existing records: ");
  Serial.println(evidenceCounter);

  Serial.println("Previous hash recovered.");
}

// Initialize SD card
void initializeSD() {
  sdSPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);

  Serial.println("Initializing SD card...");

  if (!SD.begin(SD_CS, sdSPI)) {
    Serial.println("ERROR: SD card initialization failed!");
    while (true) {
      delay(1000);
    }
  }

  Serial.println("SD card detected successfully!");

  File file = SD.open(filename, FILE_APPEND);

  if (!file) {
    Serial.println("ERROR: Cannot create evidence file!");
    while (true) {
      delay(1000);
    }
  }

  if (file.size() == 0) {
    file.println(
      "Evidence_ID,Event,Timestamp_ms,Previous_Hash,SHA256"
    );
  }

  file.close();

  recoverPreviousRecords();

  Serial.println("Evidence file ready!");
}

// Store one evidence record
void writeEvidence(String event) {
  evidenceCounter++;

  char id[20];

  snprintf(
    id,
    sizeof(id),
    "EV%03d",
    evidenceCounter
  );

  unsigned long timestamp = millis();

  String recordData =
    String(id) + "," +
    event + "," +
    String(timestamp) + "," +
    previousHash;

  String currentHash = calculateSHA256(recordData);

  File file = SD.open(filename, FILE_APPEND);

  if (!file) {
    Serial.println("ERROR: Unable to write evidence!");
    evidenceCounter--;
    return;
  }

  file.print(id);
  file.print(",");
  file.print(csvEscape(event));
  file.print(",");
  file.print(timestamp);
  file.print(",");
  file.print(previousHash);
  file.print(",");
  file.println(currentHash);

  file.flush();
  file.close();

  previousHash = currentHash;

  Serial.println("\nEvidence saved successfully!");

  Serial.print("Evidence ID: ");
  Serial.println(id);

  Serial.print("Timestamp (ms): ");
  Serial.println(timestamp);

  Serial.print("SHA-256: ");
  Serial.println(currentHash);
}

// Read stored evidence
void readEvidence() {
  File file = SD.open(filename, FILE_READ);

  if (!file) {
    Serial.println("ERROR: Unable to read evidence!");
    return;
  }

  Serial.println("\n========== STORED EVIDENCE ==========");

  Serial.print("File size: ");
  Serial.println(file.size());

  while (file.available()) {
    Serial.write(file.read());
  }

  file.close();

  Serial.println("\n=====================================");
}

void setup() {
  Serial.begin(115200);
  delay(1500);

  Serial.println("\n================================");
  Serial.println(" MOBILE FORENSIC EVIDENCE SYSTEM");
  Serial.println("================================");

  initializeSD();

  Serial.println("\nCommands:");
  Serial.println("1. Enter an observation to save it.");
  Serial.println("2. Type READ to display stored evidence.");
  Serial.println("3. Type HELP to display commands.");

  Serial.println("\nEnter an observation:");
}

void loop() {
  if (Serial.available()) {

    String input = Serial.readStringUntil('\n');
    input.trim();

    if (input.length() == 0) {
      return;
    }

    if (input.equalsIgnoreCase("READ")) {
      readEvidence();
    }

    else if (input.equalsIgnoreCase("HELP")) {
      Serial.println("\nEnter an observation to store it.");
      Serial.println("Type READ to display stored evidence.");
    }

    else {
      writeEvidence(input);
    }

    Serial.println("\nEnter another observation:");
  }
}