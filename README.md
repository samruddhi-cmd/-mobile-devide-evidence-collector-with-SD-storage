Mobile Device Forensic Evidence Collector with SD Storage

1. Project Overview

This project demonstrates a portable forensic evidence collection prototype using an ESP32-S3 microcontroller and an SD card module. It collects BLE (Bluetooth Low Energy) observations and stores structured evidence records on removable storage.

2. Objective

To build a portable event-acquisition unit that stores structured records on removable storage.

3. Hardware Requirements

* ESP32-S3 development board
* MicroSD card module
* 16 GB MicroSD card
* Breadboard
* Jumper wires
* USB data cable

4. Software Requirements

* Arduino IDE
* ESP32 board package
* NimBLE-Arduino library
* Crypto library
* Python 3
* Visual Studio Code

5. Working Methodology

1. The ESP32-S3 initializes the MicroSD card.
2. The BLE scanner detects nearby Bluetooth Low Energy advertising devices.
3. Device addresses, advertised names and RSSI values are collected.
4. Each observation is assigned an evidence ID and timestamp.
5. Evidence records are stored in CSV format on the SD card.
6. SHA-256 hashes are generated to support integrity verification.
7. A Python program analyses the CSV records and checks their hashes.

6. Evidence Storage

Evidence is stored in CSV format with the following fields:

* Evidence_ID
* Event
* Timestamp_ms
* Previous_Hash
* SHA256

7. Python Forensic Analysis

The Python program reads the evidence CSV file, recalculates SHA-256 hashes and checks the hash chain to identify integrity mismatches.

8. Project Files

* mobile_forensic_final.ino – Main ESP32-S3 program.
* mobile_forensic_readback.ino – SD card evidence readback program.
* forensic_analysis.py – Python integrity verification program.
* example_evidence_hash.csv – Sample BLE evidence dataset.
* manual_evidence.csv – Sample manually entered evidence record.

9. Limitations

* The prototype records BLE advertising observations; it does not perform a complete extraction of mobile phone data.
* BLE device names may not always be available.
* Timestamps are based on ESP32 uptime rather than actual date and time.
* Hash-chain continuity across device restarts requires additional handling.

10. Conclusion

The project demonstrates a portable evidence collection prototype using ESP32-S3, BLE scanning, SD card storage and SHA-256-based integrity verification. Python-based analysis provides an additional method for checking the integrity of stored evidence records.
