# Class Routine Reminder & Distraction Blocker

A small Windows C project in two programs. One records your weekly class routine. The other runs in the background, reminds you before each class, and closes Facebook/YouTube windows while you get ready.

## Project Structure

| File | Purpose |
|------|---------|
| `input.c` | Interactive program that collects the routine for 7 days and writes `routine.txt`. |
| `output.c` | Background monitor that reads `routine.txt`, shows alerts, and closes distracting windows. |
| `routine.txt` | Generated routine data (one line per class or holiday). |
| `input.exe`, `output.exe` | Compiled programs. |
| `a.exe` | Default compiler output (a leftover build, same size as `input.exe`). |
| `tempCodeRunnerFile.c` | Temporary file from the VS Code Code Runner extension. Can be ignored or deleted. |
| `.cph/` | Competitive Programming Helper metadata. Unrelated to this project. |

## How It Works

### `input.c` – Routine entry
Repeats seven times, once per day:
1. Asks for the day name (e.g. `Saturday`). The first letter must be capital.
2. Asks whether you have a class that day (`yes`/`no`). Any other answer asks again.
   - `yes`: asks for the class count. For each class it asks for the subject name (a single word, up to 49 characters), the hour (24-hour clock) and the minute.
   - `no`: the day is saved as a holiday.

Each line in `routine.txt` has the format `Day,seconds_since_midnight,subject`.

```
Saturday,37800,coa     # Saturday 10:30, subject "coa"
Friday,900,no          # Friday is a holiday
```

### `output.c` – Monitor
Checks `routine.txt` once a minute. For an entry matching today:
- **Class:** from 15 minutes before the class starts, it beeps and shows a "Get yourself ready to attend the class" pop-up with the subject name. For the next 5 minutes it closes any window whose title contains `Facebook` or `YouTube`, then sleeps 15 minutes.
- **Holiday (`no`):** shows "Hurray! It's holiday." and sleeps until the end of the day.

## Requirements
- Windows. It uses `windows.h` (`MessageBox`, `Beep`, `EnumWindows`).
- A C compiler such as MinGW GCC.

## Build & Run

```powershell
gcc input.c -o input.exe
gcc output.c -o output.exe -luser32

.\input.exe     # 1. enter your routine
.\output.exe    # 2. start the reminder and leave it running
```

Run both from the same folder so they share `routine.txt`.

## Known Limitations
- `input.exe` opens `routine.txt` in write mode, so each run **overwrites** the old routine. You must enter all 7 days every time.
- Subject names cannot contain spaces.
- Entering a day name that isn't spelled exactly like `Sunday`…`Saturday` means it never matches in `output.exe`.
- Blocking only closes windows by title match. It does not block network access.
- Entries are only matched against the current time. A class that has already started is not announced.
- Unused code: `class_decide` in `output.c` and `<math.h>` in both files.

## Possible Improvements
- Append to or edit the routine instead of overwriting it.
- Make the blocked-site list and reminder times configurable.
- Support subject names with spaces.
- Validate day names against the weekday list.
