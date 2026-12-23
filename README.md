# SWYNEX Task 1: Model shipments (C++)

Simulated logistics allocation project. All inputs here are synthetic.

## Run
Needs a C++17 compiler. Run from the project folder.

    g++ -std=c++17 src/main.cpp -o shipments
    ./shipments data/synthetic-normal.csv output/normal.csv

Supplied practice data (24 records):

    ./shipments data/practice-data.csv output/practice-result.csv

## Workflow
Input CSV -> row validation -> `Shipment` / `Vehicle` objects -> result CSV (VALID or REJECTED with reason).
The input file is never modified.

## Class model
- `Kilograms`: makes the weight unit explicit
- `Priority`: low, medium, high
- `Shipment`: id, zone, weight, priority
- `Vehicle`: capacity, `canCarry()`

## Assumptions
- weight and vehicle_capacity are in kg (the data dictionary gives no unit)
- priority is low, medium or high (the dictionary shows only `low`)
- weight equal to capacity is allowed
- shipment_id is unique and kept as text
- missing values are rejected, never filled in

## Validation
See `evidence/validation-results.csv` and the logs beside it. T01 uses the supplied practice data. T02 to T04 use synthetic files.

## Limitations
- No quoted commas in CSV
- zone accepts any non-empty text
- Each row is checked alone; total load per vehicle and allocation are not handled
