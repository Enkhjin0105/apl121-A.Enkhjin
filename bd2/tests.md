# Test Cases — Student GPA System

## 1. List students from file (`load_students` + `print_students`)
- **Input:** `bd2/data/students.txt` contains 3 records (`1001|Bat-Erdene|18|3.65`, `1002|Nomin-Erdene|21|3.85`, `1003|Temuulen|15|3.20`), choose menu `2`.
- **Expected:** Displays all 3 students with ID, Name, Credits, and GPA without crashing.

## 2. Add a valid student (`add_student`)
- **Input:** Choose menu `1`, enter ID `1004`, Name `Saruul`, Credits `18`, GPA `3.90`.
- **Expected:** Prints `Student added successfully.` and `1004` appears in option `2` (List students).

## 3. Search by existing ID (`find_student_by_id`)
- **Input:** Choose menu `3`, enter ID `1002`.
- **Expected:** Prints `Found: 1002 | Nomin-Erdene | 21 | GPA: 3.85`.

## 4. Search by non-existent ID (`find_student_by_id`)
- **Input:** Choose menu `3`, enter ID `9999`.
- **Expected:** Prints `Student not found.` without errors.

## 5. Invalid menu / non-numeric input handling
- **Input:** Enter `abc` at the menu prompt, then enter `9` (out-of-range number).
- **Expected:** Prints `Invalid input! Please enter an integer.` / `Please enter a number between 1 and 5.` and loops back cleanly without crashing.

## 6. Recursive credit sum and save/reload (`sum_credits_recursive` + `save_students`)
- **Input:** Choose menu `5` to print total credits, save to `bd2/data/students.txt`, and exit; then start the program again and choose `2`.
- **Expected:** Prints total credits recursively (`18 + 21 + 15 + 18 = 72` after adding `1004`), saves file, and reloads the saved data on next launch.
