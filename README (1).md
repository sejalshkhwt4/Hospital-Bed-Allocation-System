# Hospital Bed Allocation System

## Project Overview
The Hospital Bed Allocation System is a menu-driven, console-based C project. It maintains patient records, allocates available beds, places patients in a waiting queue when all beds are full, searches patient records by ID, and assigns a freed bed to the next waiting patient.

## DSA Concepts Used

1. **2D Array:** `beds[3][4]` represents 3 hospital wards with 4 beds in each ward. Each cell stores the index of the patient occupying that bed. `-1` means the bed is empty.
2. **Queue (FIFO):** A circular queue stores the indexes of patients waiting for a bed. The first patient added to the queue is the first patient considered when a bed becomes free.
3. **Linear Searching:** The `searchPatientIndex()` function checks patient records one by one to find a patient using their ID.

## Features

- Add/admit a patient
- Allocate an available bed automatically
- Add a patient to the waiting queue when all 12 beds are occupied
- Display all wards and their bed status
- Display the waiting queue
- Search for a patient by ID
- Discharge an admitted patient
- Automatically allocate a freed bed to the next waiting patient
- Display all active patient records

## Requirements

- A C compiler such as GCC
- A terminal or command prompt

## How to Compile and Run

### Windows (GCC / MinGW)

```bash
gcc hospital_bed_allocation.c -o hospital_bed_allocation.exe
./hospital_bed_allocation.exe
```

You can also run `hospital_bed_allocation.exe` from File Explorer after compilation.

### Linux / macOS

```bash
gcc hospital_bed_allocation.c -o hospital_bed_allocation
./hospital_bed_allocation
```

## Bed Layout

The sample system contains 3 wards and 4 beds per ward, for a total of 12 beds.

```text
Ward 1: Bed 1 | Bed 2 | Bed 3 | Bed 4
Ward 2: Bed 1 | Bed 2 | Bed 3 | Bed 4
Ward 3: Bed 1 | Bed 2 | Bed 3 | Bed 4
```

## Important Notes

- Patient IDs must be unique.
- Patient names can contain spaces.
- This is an educational DSA demonstration, not a real hospital information or clinical decision system.
- Patient records are stored in memory and are cleared when the program closes; file/database storage is not included in this version.
- The program discharges admitted patients. A patient who is still waiting cannot be discharged in this basic version.

## Author
Student DSA Lab Project
