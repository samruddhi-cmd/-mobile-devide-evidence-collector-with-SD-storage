Mobile Device Forensic Evidence Collector with SD Storage

1. Project Overview

This project demonstrates a portable forensic evidence collection prototype using an ESP32-S3 microcontroller and a MicroSD card module. The system is designed to record structured evidence information and store it on removable storage for further forensic examination.

The prototype combines embedded systems, evidence storage, and digital evidence integrity verification.

2. Objectives

* To develop a portable forensic evidence collection unit using ESP32-S3.
* To store structured evidence records on a MicroSD card.
* To organize collected evidence in CSV format.
* To generate SHA-256 hashes to support evidence integrity verification.
* To use Python for forensic analysis and hash verification.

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
* SPI library
* SD library
* Python 3
* Visual Studio Code (optional)

5. System Architecture

The ESP32-S3 acts as the main processing unit and communicates with the MicroSD card module through the SPI interface.

The system records structured evidence information and stores it in CSV format on the MicroSD card. SHA-256 hashing is used to support the verification of stored evidence records.

A Python program is used for further forensic analysis and integrity checking.

6. Working Methodology

1. The ESP32-S3 is connected to the MicroSD card module.
2. The system initializes the MicroSD card.
3. Structured evidence information is recorded.
4. Evidence records are organized in CSV format.
5. The records are stored on the MicroSD card.
6. SHA-256 hashing is used to support evidence integrity verification.
7. The stored records can be accessed using a readback program.
8. A Python program analyses the evidence records and performs hash verification.

7. Evidence Storage

Evidence records are stored in CSV format on the MicroSD card.

The CSV files provide a structured representation of the recorded evidence information and can be accessed for further forensic examination.

8. SHA-256 Integrity Verification

SHA-256 is a cryptographic hashing algorithm used to generate a fixed-length hash value.

In this project, hashing supports evidence integrity verification by allowing stored records to be checked for unexpected changes.

9. Python Forensic Analysis

The Python program is used to analyse the evidence CSV files and perform hash verification.

It provides an additional method of checking the integrity of stored evidence records.

10. Project Files

File	Description
mobile_forensic_final.ino	Main ESP32-S3 program
mobile_forensic_readback.ino	SD card evidence readback program
forensic_analysis.py	Python forensic analysis and integrity verification
manual_evidence.csv	Sample manually entered evidence records
example_evidence_hash.csv	Example evidence hash dataset

11. Limitations

* The prototype is a basic evidence-recording and storage system, not a complete mobile phone forensic extraction tool.
* The integrity verification depends on the correct generation and handling of hash values.
* The prototype has limited storage capacity depending on the MicroSD card used.
* Further development is required for advanced evidence acquisition and forensic analysis.

12. Conclusion

The project demonstrates a portable forensic evidence collection prototype using an ESP32-S3 microcontroller and MicroSD storage.

By combining structured evidence recording, CSV-based storage, SHA-256 hashing, and Python-based forensic analysis, the prototype provides a practical demonstration of evidence management and integrity verification.

13. Author

Project: Mobile Device Forensic Evidence Collector with SD Storage

Technology: ESP32-S3, MicroSD, Arduino IDE, Python, SHA-256

Domain: Mobile and Digital Forensics
14. Technical Report

The complete technical report for this project is available below:

[📄 View Technical Report (PDF)](Technical%20Report%20MNF.pdf)
