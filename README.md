# Student Result Processing System

## File Format

The input file (`student_data.txt`) should follow this format:

### Format:
```
STUDENT_ID NAME MARK1 MARK2 MARK3 MARK4 MARK5
```

### Rules:
1. **One student per line**
2. **Student ID**: Must be alphanumeric (no special characters), must be unique
3. **Name**: 
   - For single-word names: Just write the name directly
   - For names with spaces: Enclose in double quotes (e.g., `"Veto clove"`)
4. **Marks**: Five space-separated integers (0-100) representing marks in 5 subjects

### Examples:

**Single-word name:**
```
SCIS01  Reyna 80 90 85 94 89
```

**Multi-word name (with quotes):**
```
SCIS05 "Veto clove" 30 58 60 57 59
```

**Multi-word name (alternative, spaces allowed):**
```
SCIS04  Chamber qa 65 70 68 72 67
```

### Sample Input File Format:
```
SCIS01  Reyna 80 90 85 94 89
SCIS02  Raze 92 95 90 93 93
SCIS03  Omen 75 81 80 90 79
SCIS04  Chamber qa 65 70 68 72 67
SCIS05 "Veto clove" 30 58 60 57 59
```

### Validation Rules:
- **Student ID**: Must be alphanumeric, unique (no duplicates)
- **Name**: Only alphabets and spaces allowed (no digits or special characters)
- **Marks**: Each mark must be between 0 and 100 (inclusive)

### Output:
The program generates `student_results.txt` with:
- Tabular report of all students with ID, Name, Marks, Total, Percentage, Grade, CGPA
- Class statistics (average, highest, lowest percentage)
- Grade distribution

### Grades:
- ≥ 90% → O
- 85-90% → A+
- 75-85% → A
- 65-75% → B+
- 60-65% → B
- 55-60% → C
- 50-55% → D
- < 50% → F

### Passing Criteria:
- Minimum 50% in each subject to pass


