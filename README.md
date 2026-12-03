# Centralized Healthcare Operations

A menu-driven, console-based Hospital Management System written in C++11. The
application provides role-based access for administrators, doctors, and
finance staff.

## Features

- **Admin:** Create staff accounts with Doctor or Finance roles, update staff
  passwords, list and delete staff accounts, and access every module.
- **Doctor:** Add, view, search, and update patient and doctor records; book and
  view appointments; and mark attendance for the doctor profile linked to the
  account. Doctors cannot delete records or access pharmacy billing.
- **Finance:** Manage medicine inventory, restock medicines, generate
  itemized bills, and view doctor attendance.
- **Patients:** Record admission details and update contact/address information.
  Admins can delete records only after discharge.
- **Appointments:** Validate patient and doctor IDs, reject absent doctors, and
  prevent overlapping 30-minute appointments for the same doctor on the same
  date. Dates use `YYYY-MM-DD`; times use 24-hour `HH:MM`.
- **Pharmacy:** Maintain medicine details and stock; billing deducts sold
  quantities from inventory.

The application stores records in memory for the current run. Data is cleared
when the program exits.

## Build and run

Install a C++11 (or later) compiler, such as MinGW-w64 g++ or MSVC, then compile
from the repository directory:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o hms
```

On Windows, run `hms.exe` (or `.\hms.exe` in PowerShell). On Linux or macOS,
run `./hms`.

The first launch prompts you to create the initial administrator account.
Sign in as that administrator to create doctor profiles and staff accounts.
Doctor staff accounts must be linked to an existing doctor profile.
