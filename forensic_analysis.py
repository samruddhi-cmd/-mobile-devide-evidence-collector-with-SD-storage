import csv
import hashlib

ZERO_HASH = "0" * 64


def calculate_hash(data):
    return hashlib.sha256(data.encode("utf-8")).hexdigest()


def verify_file(file_name, initial_hash):
    print("\n================================")
    print("Verifying:", file_name)
    print("================================")

    previous_hash = initial_hash
    total = 0
    valid = 0
    invalid = 0

    try:
        with open(file_name, "r", newline="", encoding="utf-8") as file:
            reader = csv.DictReader(file)

            required = {
                "Evidence_ID", "Event", "Timestamp_ms",
                "Previous_Hash", "SHA256"
            }

            if not required.issubset(reader.fieldnames or []):
                print("ERROR: Incorrect CSV headers.")
                return

            for row in reader:
                evidence_id = row["Evidence_ID"]
                event = row["Event"]
                timestamp = row["Timestamp_ms"]
                stored_previous = row["Previous_Hash"]
                stored_hash = row["SHA256"].strip()

                record_data = (
                    evidence_id + "," +
                    event + "," +
                    timestamp + "," +
                    stored_previous
                )

                calculated_hash = calculate_hash(record_data)

                total += 1

                hash_matches = calculated_hash == stored_hash
                chain_matches = stored_previous == previous_hash

                if hash_matches and chain_matches:
                    print(evidence_id, "- VALID")
                    valid += 1
                else:
                    print(evidence_id, "- INTEGRITY ERROR")
                    invalid += 1

                previous_hash = stored_hash

        print("\nTotal records:", total)
        print("Valid records:", valid)
        print("Invalid records:", invalid)

        if total > 0 and invalid == 0:
            print("RESULT: INTEGRITY CHECK PASSED")
        else:
            print("RESULT: INTEGRITY CHECK FAILED")

    except FileNotFoundError:
        print("ERROR:", file_name, "not found.")


print("MOBILE FORENSIC EVIDENCE ANALYSIS")

# Verify manual evidence
verify_file("manual_evidence.csv", "")

# Verify BLE evidence
verify_file("example_evidence_hash.csv", ZERO_HASH)