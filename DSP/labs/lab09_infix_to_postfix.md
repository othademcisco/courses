# Lab 9: Infix to Postfix Conversion with Unary & Exponential Operators

## 📚 Learning Objectives

- Master stack-based expression parsing
- Understand operator precedence and associativity
- Handle unary operators and exponentiation
- Learn compiler design fundamentals

## 🎯 Real-Life Application

**Student Life Example**: Calculators convert your math expressions (3+4*2) into computer-executable format.

**Employee Life Example**: Compilers convert code expressions into machine instructions using similar techniques.

## 🧠 Memory Tip

**"Precedence Decides, Stack Holds, Postfix Builds"**

**Operator Precedence (High to Low):**
- **U**nary: +, - (unary)
- **E**xponentiation: ^
- **M**ultiplication/Division: *, /
- **A**ddition/Subtraction: +, -

**Mnemonic: "UEMA"**

---

## 📊 Conversion Examples

| Infix           | Postfix        | Evaluation Order |
|-----------------|----------------|------------------|
| A + B           | A B +          | Add              |
| A + B * C       | A B C * +      | Multiply then Add|
| (A + B) * C     | A B + C *      | Add then Multiply|
| A ^ B ^ C       | A B C ^ ^      | Right associative|
| -A + B          | A - B +        | Unary then Add   |

---

## 💻 Implementation

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX 100

/*
 * Stack for operators
 */
typedef struct {
    char data[MAX];
    int top;
} Stack;

void initStack(Stack *s) {
    s->top = -1;
}

bool isEmpty(Stack *s) {
    return s->top == -1;
}

bool isFull(Stack *s) {
    return s->top == MAX - 1;
}

void push(Stack *s, char ch) {
    if (!isFull(s)) {
        s->data[++(s->top)] = ch;
    }
}

char pop(Stack *s) {
    if (!isEmpty(s)) {
        return s->data[(s->top)--];
    }
    return '\0';
}

char peek(Stack *s) {
    if (!isEmpty(s)) {
        return s->data[s->top];
    }
    return '\0';
}

/*
 * Function: isOperator
 * Purpose: Check if character is an operator
 */
bool isOperator(char ch) {
    return (ch == '+' || ch == '-' || ch == '*' || 
            ch == '/' || ch == '^');
}

/*
 * Function: precedence
 * Purpose: Return precedence level of operator
 * Higher number = higher precedence
 */
int precedence(char op) {
    switch(op) {
        case '^': return 4;  // Exponentiation (highest)
        case '*':
        case '/': return 3;  // Multiplication, Division
        case '+':
        case '-': return 2;  // Addition, Subtraction
        default:  return 0;
    }
}

/*
 * Function: isRightAssociative
 * Purpose: Check if operator is right associative
 * (Only exponentiation is right associative)
 */
bool isRightAssociative(char op) {
    return op == '^';
}

/*
 * Function: infixToPostfix
 * Purpose: Convert infix expression to postfix
 * Handles:
 * - Unary operators
 * - Exponentiation (right associative)
 * - Parentheses
 * - Multi-digit numbers
 * 
 * Time Complexity: O(n) where n is expression length
 * Space Complexity: O(n) for stack
 */
void infixToPostfix(char *infix, char *postfix) {
    Stack s;
    initStack(&s);
    
    int i = 0, j = 0;
    bool expectOperand = true;  // To detect unary operators
    
    printf("\n--- CONVERSION PROCESS ---\n");
    printf("%-20s %-15s %-20s %s\n", 
           "Input", "Action", "Stack", "Postfix");
    printf("------------------------------------------------------------------\n");
    
    while (infix[i] != '\0') {
        char ch = infix[i];
        
        // Skip whitespace
        if (isspace(ch)) {
            i++;
            continue;
        }
        
        // Operand (letter or digit)
        if (isalnum(ch)) {
            // Handle multi-digit numbers
            while (isalnum(infix[i])) {
                postfix[j++] = infix[i++];
            }
            postfix[j++] = ' ';  // Space separator
            expectOperand = false;
            
            printf("%-20c %-15s ", ch, "Add to output");
            for (int k = 0; k <= s.top; k++) printf("%c", s.data[k]);
            printf("%*s", 15 - s.top, "");
            postfix[j] = '\0';
            printf("%s\n", postfix);
            continue;
        }
        
        // Left parenthesis
        if (ch == '(') {
            push(&s, ch);
            expectOperand = true;
            printf("%-20c %-15s ", ch, "Push (");
        }
        // Right parenthesis
        else if (ch == ')') {
            while (!isEmpty(&s) && peek(&s) != '(') {
                postfix[j++] = pop(&s);
                postfix[j++] = ' ';
            }
            if (!isEmpty(&s)) {
                pop(&s);  // Remove '('
            }
            expectOperand = false;
            printf("%-20c %-15s ", ch, "Pop until (");
        }
        // Operator
        else if (isOperator(ch)) {
            // Handle unary minus/plus
            if ((ch == '+' || ch == '-') && expectOperand) {
                if (ch == '-') {
                    push(&s, '~');  // Use ~ to represent unary minus
                    printf("%-20c %-15s ", ch, "Unary - (as ~)");
                }
                // Unary + is ignored
            } else {
                // Binary operator
                while (!isEmpty(&s) && peek(&s) != '(' &&
                       (precedence(peek(&s)) > precedence(ch) ||
                        (precedence(peek(&s)) == precedence(ch) && 
                         !isRightAssociative(ch)))) {
                    char op = pop(&s);
                    if (op == '~') {
                        postfix[j++] = '-';  // Unary minus
                        postfix[j++] = 'u';  // Mark as unary
                    } else {
                        postfix[j++] = op;
                    }
                    postfix[j++] = ' ';
                }
                push(&s, ch);
                expectOperand = true;
                printf("%-20c %-15s ", ch, "Push operator");
            }
        }
        
        // Print stack state
        for (int k = 0; k <= s.top; k++) {
            if (s.data[k] == '~') printf("-u");
            else printf("%c", s.data[k]);
        }
        printf("%*s", 15 - s.top * 2, "");
        postfix[j] = '\0';
        printf("%s\n", postfix);
        
        i++;
    }
    
    // Pop remaining operators
    printf("\nPopping remaining operators:\n");
    while (!isEmpty(&s)) {
        char op = pop(&s);
        if (op == '~') {
            postfix[j++] = '-';
            postfix[j++] = 'u';
        } else if (op != '(') {
            postfix[j++] = op;
        }
        postfix[j++] = ' ';
    }
    
    postfix[j] = '\0';
}

/*
 * Function: evaluatePostfix
 * Purpose: Evaluate postfix expression
 */
int evaluatePostfix(char *postfix) {
    int stack[MAX];
    int top = -1;
    
    int i = 0;
    while (postfix[i] != '\0') {
        if (isspace(postfix[i])) {
            i++;
            continue;
        }
        
        if (isdigit(postfix[i])) {
            int num = 0;
            while (isdigit(postfix[i])) {
                num = num * 10 + (postfix[i] - '0');
                i++;
            }
            stack[++top] = num;
        } else if (postfix[i] == '-' && postfix[i+1] == 'u') {
            // Unary minus
            stack[top] = -stack[top];
            i += 2;
        } else if (isOperator(postfix[i])) {
            int b = stack[top--];
            int a = stack[top--];
            
            switch(postfix[i]) {
                case '+': stack[++top] = a + b; break;
                case '-': stack[++top] = a - b; break;
                case '*': stack[++top] = a * b; break;
                case '/': stack[++top] = a / b; break;
                case '^': {
                    int result = 1;
                    for (int k = 0; k < b; k++) result *= a;
                    stack[++top] = result;
                    break;
                }
            }
            i++;
        } else {
            i++;
        }
    }
    
    return stack[top];
}

/*
 * Main demonstration
 */
int main() {
    char infix[MAX], postfix[MAX];
    
    printf("=================================================\n");
    printf("    INFIX TO POSTFIX CONVERTER                 \n");
    printf("    (Supports: +, -, *, /, ^, Unary -, ())     \n");
    printf("=================================================\n\n");
    
    // Test cases
    char *testCases[] = {
        "A+B*C",
        "(A+B)*C",
        "A^B^C",
        "A+B-C",
        "-A+B",
        "A*-B+C",
        "(A+B)*(C-D)",
        "A+B*C^D-E",
        "((A+B)*C-(D-E))^(F+G)"
    };
    
    int numTests = sizeof(testCases) / sizeof(testCases[0]);
    
    for (int t = 0; t < numTests; t++) {
        strcpy(infix, testCases[t]);
        
        printf("\n=================================================\n");
        printf("Test %d: %s\n", t + 1, infix);
        printf("=================================================\n");
        
        infixToPostfix(infix, postfix);
        
        printf("\n--- RESULT ---\n");
        printf("Infix:    %s\n", infix);
        printf("Postfix:  %s\n", postfix);
    }
    
    // Interactive mode
    printf("\n\n=================================================\n");
    printf("Enter your own expression (or 'q' to quit):\n");
    printf("=================================================\n");
    
    while (1) {
        printf("\nInfix: ");
        if (fgets(infix, MAX, stdin) == NULL) break;
        
        infix[strcspn(infix, "\n")] = '\0';
        
        if (strcmp(infix, "q") == 0) break;
        
        infixToPostfix(infix, postfix);
        printf("\nPostfix: %s\n", postfix);
    }
    
    return 0;
}
```

---

## 🔍 Detailed Examples

### Example 1: A + B * C

```
Step  Symbol  Action              Stack    Postfix
1     A       Output              -        A
2     +       Push                +        A
3     B       Output              +        A B
4     *       Push (higher prec)  + *      A B
5     C       Output              + *      A B C
6     END     Pop all             -        A B C * +
```

### Example 2: A ^ B ^ C (Right Associative)

```
Step  Symbol  Action              Stack    Postfix
1     A       Output              -        A
2     ^       Push                ^        A
3     B       Output              ^        A B
4     ^       Push (right assoc)  ^ ^      A B
5     C       Output              ^ ^      A B C
6     END     Pop all             -        A B C ^ ^
```

---

## ⏱️ Complexity

| Operation         | Time  | Space |
|-------------------|-------|-------|
| Infix→Postfix     | O(n)  | O(n)  |
| Evaluate Postfix  | O(n)  | O(n)  |

---

## 🎓 Practice Problems

1. Add modulo operator (%)
2. Handle multi-character operators (&&, ||)
3. Implement prefix conversion
4. Add error detection
5. Support variables and evaluation
6. Implement expression tree
7. Convert postfix to infix
8. Optimize for constant folding

---

## 📝 Lab Checklist

- [ ] Understand operator precedence
- [ ] Implement basic conversion
- [ ] Handle parentheses
- [ ] Add unary operator support
- [ ] Implement exponentiation
- [ ] Test associativity
- [ ] Add postfix evaluation
- [ ] Create comprehensive tests

---

**Happy Coding! 🚀**
