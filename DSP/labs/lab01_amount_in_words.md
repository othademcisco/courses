# Lab 1: Writing Amount in Words (Like in a Cheque)

## 📚 Learning Objectives
- Master string manipulation in C
- Understand modular programming with functions
- Learn number-to-text conversion algorithms
- Practice array and string operations

## 🎯 Real-Life Application
**Student Life Example**: When you pay your college fees by cheque, you write "Five Thousand Only" for ₹5,000. The bank's system needs to verify that the numerical amount matches the written amount to prevent fraud.

**Employee Life Example**: HR departments use such systems when generating salary slips and cheques for employees, ensuring payment accuracy.

## 🧠 Memory Tip (Mnemonic)
**"Break, Map, Build, Print"** - The four steps to convert numbers to words:
- **B**reak the number into groups (thousands, hundreds, tens, ones)
- **M**ap each digit/group to corresponding words
- **B**uild the complete sentence by concatenating
- **P**rint the final result

---

## 📊 Algorithm Flow

```mermaid
flowchart TD
    A[Start] --> B[Input Amount]
    B --> C{Amount > 0?}
    C -->|No| D[Print 'Zero']
    C -->|Yes| E[Extract Thousands]
    E --> F{Thousands > 0?}
    F -->|Yes| G[Convert Thousands to Words]
    G --> H[Add 'Thousand']
    F -->|No| I[Extract Hundreds]
    H --> I
    I --> J{Hundreds > 0?}
    J -->|Yes| K[Convert Hundreds to Words]
    K --> L[Add 'Hundred']
    J -->|No| M[Extract Tens and Ones]
    L --> M
    M --> N{Tens >= 2?}
    N -->|Yes| O[Convert Tens to Words]
    O --> P[Convert Ones to Words]
    N -->|No| Q{Number 10-19?}
    Q -->|Yes| R[Convert to Special Words]
    Q -->|No| S[Convert Ones to Words]
    P --> T[Concatenate All Parts]
    R --> T
    S --> T
    T --> U[Print Result]
    U --> V[End]
```

---

## 💻 Implementation

### Complete C Program with Detailed Comments

```c
#include <stdio.h>
#include <string.h>

/* 
 * Arrays to store word mappings for different number ranges
 * These act as lookup tables for conversion
 */

// Words for numbers 1-9
char *ones[] = {"", "One", "Two", "Three", "Four", "Five", 
                "Six", "Seven", "Eight", "Nine"};

// Words for numbers 10-19 (special cases)
char *teens[] = {"Ten", "Eleven", "Twelve", "Thirteen", "Fourteen",
                 "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen"};

// Words for multiples of 10 (20, 30, 40, etc.)
char *tens[] = {"", "", "Twenty", "Thirty", "Forty", "Fifty",
                "Sixty", "Seventy", "Eighty", "Ninety"};

// Words for place values
char *thousands[] = {"", "Thousand", "Million", "Billion"};

/*
 * Function: convertTwoDigits
 * Purpose: Convert a two-digit number (0-99) to words
 * Parameters: num - the number to convert
 *            result - string to store the result
 * Time Complexity: O(1) - constant time operations
 */
void convertTwoDigits(int num, char *result) {
    if (num == 0) {
        result[0] = '\0';  // Empty string for zero
        return;
    }
    
    if (num < 10) {
        // Single digit: 1-9
        strcpy(result, ones[num]);
    } else if (num < 20) {
        // Special case: 10-19
        strcpy(result, teens[num - 10]);
    } else {
        // Two digits: 20-99
        int tensDigit = num / 10;
        int onesDigit = num % 10;
        
        strcpy(result, tens[tensDigit]);
        if (onesDigit > 0) {
            strcat(result, " ");
            strcat(result, ones[onesDigit]);
        }
    }
}

/*
 * Function: convertThreeDigits
 * Purpose: Convert a three-digit number (0-999) to words
 * Parameters: num - the number to convert
 *            result - string to store the result
 * Time Complexity: O(1) - constant time operations
 */
void convertThreeDigits(int num, char *result) {
    char temp[100] = "";
    
    if (num == 0) {
        result[0] = '\0';
        return;
    }
    
    // Process hundreds place
    int hundreds = num / 100;
    int remainder = num % 100;
    
    if (hundreds > 0) {
        strcpy(result, ones[hundreds]);
        strcat(result, " Hundred");
        
        if (remainder > 0) {
            strcat(result, " ");
        }
    } else {
        result[0] = '\0';
    }
    
    // Process tens and ones places
    if (remainder > 0) {
        convertTwoDigits(remainder, temp);
        strcat(result, temp);
    }
}

/*
 * Function: convertToWords
 * Purpose: Convert any positive integer to words
 * Parameters: num - the number to convert (up to 999,999,999)
 *            result - string to store the result
 * Time Complexity: O(1) - processes at most 3 groups of 3 digits
 * Space Complexity: O(1) - uses fixed-size buffers
 */
void convertToWords(long num, char *result) {
    if (num == 0) {
        strcpy(result, "Zero");
        return;
    }
    
    char parts[4][100];  // Store up to 4 groups (ones, thousands, millions, billions)
    int groupIndex = 0;
    
    result[0] = '\0';  // Initialize result as empty string
    
    // Process number in groups of three digits
    while (num > 0) {
        int group = num % 1000;  // Extract last 3 digits
        
        if (group > 0) {
            convertThreeDigits(group, parts[groupIndex]);
            
            // Add place value word (thousand, million, etc.)
            if (groupIndex > 0 && strlen(parts[groupIndex]) > 0) {
                strcat(parts[groupIndex], " ");
                strcat(parts[groupIndex], thousands[groupIndex]);
            }
        } else {
            parts[groupIndex][0] = '\0';
        }
        
        groupIndex++;
        num = num / 1000;  // Move to next group
    }
    
    // Combine all parts from highest to lowest
    for (int i = groupIndex - 1; i >= 0; i--) {
        if (strlen(parts[i]) > 0) {
            strcat(result, parts[i]);
            if (i > 0 && strlen(parts[i-1]) > 0) {
                strcat(result, " ");
            }
        }
    }
}

/*
 * Function: convertAmountToWords
 * Purpose: Convert a monetary amount (with decimals) to words
 * Parameters: amount - the amount to convert (e.g., 1234.56)
 *            result - string to store the result
 * Time Complexity: O(1)
 */
void convertAmountToWords(double amount, char *result) {
    // Separate rupees and paise
    long rupees = (long)amount;
    int paise = (int)((amount - rupees) * 100 + 0.5);  // Round to nearest paise
    
    char rupeesWords[500] = "";
    char paiseWords[100] = "";
    
    // Convert rupees part
    if (rupees > 0) {
        convertToWords(rupees, rupeesWords);
        strcpy(result, rupeesWords);
        strcat(result, " Rupees");
    } else {
        strcpy(result, "Zero Rupees");
    }
    
    // Convert paise part
    if (paise > 0) {
        convertToWords(paise, paiseWords);
        strcat(result, " and ");
        strcat(result, paiseWords);
        strcat(result, " Paise");
    }
    
    strcat(result, " Only");
}

/*
 * Main function: Demonstrates the amount to words conversion
 */
int main() {
    double amount;
    char result[1000];
    
    printf("=================================================\n");
    printf("     AMOUNT TO WORDS CONVERTER (CHEQUE FORMAT)  \n");
    printf("=================================================\n\n");
    
    printf("Enter the amount: ₹");
    scanf("%lf", &amount);
    
    if (amount < 0) {
        printf("\nError: Amount cannot be negative!\n");
        return 1;
    }
    
    if (amount > 999999999.99) {
        printf("\nError: Amount too large (max: 999,999,999.99)!\n");
        return 1;
    }
    
    convertAmountToWords(amount, result);
    
    printf("\n=================================================\n");
    printf("Numerical Amount: ₹%.2f\n", amount);
    printf("In Words: %s\n", result);
    printf("=================================================\n");
    
    return 0;
}
```

---

## 🔍 Step-by-Step Tracing

### Example: Convert ₹5,247.50

**Step 1: Split the amount**
- Rupees part: 5247
- Paise part: 50

**Step 2: Process Rupees (5247)**
```
Iteration 1: num = 5247
  - group = 5247 % 1000 = 247
  - Convert 247: "Two Hundred Forty Seven"
  - groupIndex = 0 (ones place)
  - num = 5247 / 1000 = 5

Iteration 2: num = 5
  - group = 5 % 1000 = 5
  - Convert 5: "Five"
  - Add "Thousand": "Five Thousand"
  - groupIndex = 1
  - num = 5 / 1000 = 0

Combine: "Five Thousand Two Hundred Forty Seven"
```

**Step 3: Process Paise (50)**
```
Convert 50: "Fifty"
```

**Step 4: Final Result**
```
"Five Thousand Two Hundred Forty Seven Rupees and Fifty Paise Only"
```

### Trace Table

| Step | num  | group | groupIndex | Part Converted               | Result So Far                          |
|------|------|-------|------------|------------------------------|----------------------------------------|
| 1    | 5247 | 247   | 0          | "Two Hundred Forty Seven"    | "Two Hundred Forty Seven"              |
| 2    | 5    | 5     | 1          | "Five Thousand"              | "Five Thousand Two Hundred Forty Seven"|
| 3    | 0    | -     | -          | -                            | Add "Rupees"                           |
| 4    | 50   | -     | -          | "Fifty"                      | Add "and Fifty Paise"                  |
| 5    | -    | -     | -          | -                            | Add "Only"                             |

---

## ⏱️ Time Complexity Analysis

### Overall Complexity: **O(log₁₀ n)** where n is the input number

**Detailed Analysis:**

1. **convertTwoDigits()**: O(1)
   - Simple lookups in arrays
   - String operations on fixed-length strings

2. **convertThreeDigits()**: O(1)
   - Constant number of operations
   - Calls convertTwoDigits() once

3. **convertToWords()**: O(log₁₀ n)
   - Loop runs once for every 3 digits
   - For number n, iterations = ⌈log₁₀ n / 3⌉
   - Each iteration: O(1) work
   - Total: O(log₁₀ n)

4. **convertAmountToWords()**: O(log₁₀ n)
   - Calls convertToWords() twice (rupees and paise)
   - Still O(log₁₀ n)

### Space Complexity: **O(log₁₀ n)**
- Storage for groups: proportional to number of digit groups
- String buffers: O(log₁₀ n) for storing result

### Comparison Table

| Input Size | Max Digits | Groups | Iterations | Time  |
|------------|------------|--------|------------|-------|
| 0-999      | 3          | 1      | 1          | O(1)  |
| 1K-999K    | 6          | 2      | 2          | O(1)  |
| 1M-999M    | 9          | 3      | 3          | O(1)  |
| 1B-999B    | 12         | 4      | 4          | O(1)  |

*Note: In practice, this is effectively O(1) for reasonable monetary amounts*

---

## 🎓 Practice Problems

### Level 1: Basic
1. Convert 123 to words
2. Convert 5000 to words
3. Convert 999 to words
4. Convert 1000000 to words

### Level 2: Intermediate
5. Modify the program to handle Indian numbering system (lakhs, crores)
6. Add validation to accept only 2 decimal places
7. Handle negative amounts by adding "Minus" prefix

### Level 3: Advanced
8. Implement British English style (£ Pounds and Pence)
9. Create a version that handles multiple currencies
10. Optimize space by using less string buffers

### Level 4: Challenge
11. Convert the program to handle amounts up to 1 trillion
12. Implement a function to verify if written amount matches numerical amount
13. Create a GUI version using system calls

---

## ✅ Knowledge Check Points

1. **Q**: Why do we process numbers in groups of 3 digits?
   **A**: Because English numbering system uses place values in powers of 1000 (thousand, million, billion).

2. **Q**: What is the time complexity and why?
   **A**: O(log₁₀ n) because we divide the number by 1000 in each iteration.

3. **Q**: Why are 10-19 special cases?
   **A**: They don't follow the regular pattern (e.g., "Eleven" not "Ten One").

4. **Q**: How do we handle decimal amounts?
   **A**: Split into integer and fractional parts, convert separately, combine with "and".

5. **Q**: What's the maximum amount this program can handle?
   **A**: 999,999,999.99 (configurable by adding more place value words).

---

## 🔧 Common Errors and Debugging

### Error 1: Incorrect String Concatenation
```c
// ❌ Wrong: Buffer overflow
char result[10];  // Too small
strcat(result, "Very Long String");

// ✅ Correct: Adequate buffer size
char result[500];  // Sufficient space
```

### Error 2: Forgetting to Initialize Strings
```c
// ❌ Wrong: Uninitialized
char result[100];
strcat(result, "Test");  // Undefined behavior

// ✅ Correct: Initialize first
char result[100] = "";  // or result[0] = '\0';
strcat(result, "Test");
```

### Error 3: Paise Rounding Issues
```c
// ❌ Wrong: Truncation
int paise = (amount - rupees) * 100;  // 0.999 → 99

// ✅ Correct: Proper rounding
int paise = (int)((amount - rupees) * 100 + 0.5);  // 0.999 → 100
```

---

## 📖 Test Cases

```c
/* Test Case 1: Small amount */
Input: 5.00
Output: "Five Rupees Only"

/* Test Case 2: Amount with paise */
Input: 123.45
Output: "One Hundred Twenty Three Rupees and Forty Five Paise Only"

/* Test Case 3: Thousands */
Input: 5247.50
Output: "Five Thousand Two Hundred Forty Seven Rupees and Fifty Paise Only"

/* Test Case 4: Exact thousand */
Input: 10000.00
Output: "Ten Thousand Rupees Only"

/* Test Case 5: Maximum amount */
Input: 999999999.99
Output: "Nine Hundred Ninety Nine Million Nine Hundred Ninety Nine Thousand Nine Hundred Ninety Nine Rupees and Ninety Nine Paise Only"

/* Test Case 6: Zero */
Input: 0.00
Output: "Zero Rupees Only"

/* Test Case 7: Only paise */
Input: 0.75
Output: "Zero Rupees and Seventy Five Paise Only"
```

---

## 🎯 Variations to Implement

### Variation 1: Indian Numbering System
```c
// Support Lakhs and Crores
char *indianPlace[] = {"", "Thousand", "Lakh", "Crore"};
// Groups: ones, thousands, lakhs, crores
// 1,23,45,678 = "One Crore Twenty Three Lakh Forty Five Thousand Six Hundred Seventy Eight"
```

### Variation 2: Support for Other Languages
```c
// Hindi words
char *onesHindi[] = {"", "एक", "दो", "तीन", ...};
```

### Variation 3: Compact Version
```c
// Use switch-case instead of arrays for minimal memory
// Useful for embedded systems
```

---

## 📚 References for Further Exploration

1. **String Manipulation in C**
   - "The C Programming Language" by Kernighan & Ritchie, Chapter 5
   
2. **Number Systems**
   - Understanding place value systems
   - International vs Indian numbering

3. **Online Resources**
   - GeeksforGeeks: Number to Words conversion
   - Stack Overflow: String handling best practices

4. **Related Problems**
   - Roman numeral conversion
   - Date to words conversion
   - Spell checker implementation

---

## 💡 Industry Applications

1. **Banking Software**: Cheque printing systems
2. **Accounting Systems**: Invoice generation
3. **E-commerce**: Payment confirmation displays
4. **Government Systems**: Tax documents, receipts
5. **Educational Tools**: Learning aids for children

---

## 🏆 Interview Questions

1. How would you optimize this for very large numbers (> 1 trillion)?
2. Can you implement this without using string concatenation?
3. How would you add multi-language support?
4. What data structure would you use to make this extensible?
5. How would you test this program comprehensively?

---

## 📝 Lab Exercise Checklist

- [ ] Understand the algorithm flow
- [ ] Trace the example manually
- [ ] Type and compile the program
- [ ] Test with all provided test cases
- [ ] Handle edge cases (0, max value, decimals)
- [ ] Modify for Indian numbering system
- [ ] Add input validation
- [ ] Document your code thoroughly
- [ ] Measure execution time for large numbers
- [ ] Create your own test cases

---

**Happy Coding! 🚀**

Remember: *"Code is like humor. When you have to explain it, it's bad."* – Cory House
Make your code self-explanatory with proper naming and comments!
