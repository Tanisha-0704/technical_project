/*
 * ============================================================
 *        MINI COMPILER PROJECT IN C
 * ============================================================
 * Phases Implemented:
 *   1. Lexical Analysis     - Tokenization
 *   2. Syntax Analysis      - Expression Validation
 *   3. Infix to Postfix     - Stack-Based Conversion
 *   4. Intermediate Code    - Three-Address Code Generation
 *   5. Expression Evaluation- Postfix Numeric Evaluation
 *
 * Author  : Mini Compiler Project
 * Language: C (C99 or later)
 * Compile : gcc -o mini_compiler mini_compiler.c
 * Run     : ./mini_compiler
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* ============================================================
 *  CONSTANTS & LIMITS
 * ============================================================ */
#define MAX_EXPR   256   /* Maximum expression length          */
#define MAX_TOKENS 128   /* Maximum number of tokens           */
#define MAX_STACK  256   /* Maximum stack depth                */
#define MAX_TVAR   64    /* Maximum temporary variables        */

/* ============================================================
 *  TOKEN TYPES
 * ============================================================ */
typedef enum {
    TOK_NUMBER,      /* e.g., 42, 3.14                        */
    TOK_IDENTIFIER,  /* e.g., a, b, myVar                     */
    TOK_OPERATOR,    /* +  -  *  /  %  ^                      */
    TOK_LPAREN,      /* (                                      */
    TOK_RPAREN,      /* )                                      */
    TOK_UNKNOWN      /* anything unrecognised                  */
} TokenType;

/* ============================================================
 *  TOKEN STRUCTURE
 * ============================================================ */
typedef struct {
    TokenType type;
    char      value[64];  /* The actual text of the token      */
} Token;

/* ============================================================
 *  THREE-ADDRESS CODE INSTRUCTION
 * ============================================================ */
typedef struct {
    char result[16];  /* e.g., t1                             */
    char op1[64];     /* left operand                         */
    char operator_[4];/* operator                             */
    char op2[64];     /* right operand                        */
} TAC;

/* ============================================================
 *  GLOBAL STORAGE
 * ============================================================ */
Token tokens[MAX_TOKENS];
int   tokenCount = 0;

char  postfix[MAX_EXPR];
int   postfixLen = 0;

TAC   tacCode[MAX_TVAR];
int   tacCount = 0;

/* ============================================================
 *  GENERIC CHARACTER STACK  (for infix->postfix)
 * ============================================================ */
typedef struct {
    char data[MAX_STACK];
    int  top;
} CharStack;

void  cs_init(CharStack *s)          { s->top = -1; }
int   cs_isEmpty(CharStack *s)       { return s->top == -1; }
void  cs_push(CharStack *s, char c)  { s->data[++(s->top)] = c; }
char  cs_pop(CharStack *s)           { return s->data[(s->top)--]; }
char  cs_peek(CharStack *s)          { return s->data[s->top]; }

/* ============================================================
 *  GENERIC STRING STACK  (for postfix evaluation / TAC gen)
 * ============================================================ */
typedef struct {
    char data[MAX_STACK][64];
    int  top;
} StrStack;

void  ss_init(StrStack *s)                    { s->top = -1; }
int   ss_isEmpty(StrStack *s)                 { return s->top == -1; }
void  ss_push(StrStack *s, const char *str)   { strcpy(s->data[++(s->top)], str); }
char *ss_pop(StrStack *s)                     { return s->data[(s->top)--]; }
char *ss_peek(StrStack *s)                    { return s->data[s->top]; }

/* ============================================================
 *  HELPER: Operator precedence
 *  Higher number = higher precedence
 * ============================================================ */
int precedence(char op) {
    switch (op) {
        case '+': case '-': return 1;
        case '*': case '/': case '%': return 2;
        case '^': return 3;  /* right-associative */
        default:  return 0;
    }
}

/* ============================================================
 *  HELPER: Is character an operator?
 * ============================================================ */
int isOperator(char c) {
    return (c == '+' || c == '-' || c == '*' ||
            c == '/' || c == '%' || c == '^');
}

/* ============================================================
 *  HELPER: Token type name as string
 * ============================================================ */
const char *tokenTypeName(TokenType t) {
    switch (t) {
        case TOK_NUMBER:     return "NUMBER";
        case TOK_IDENTIFIER: return "IDENTIFIER";
        case TOK_OPERATOR:   return "OPERATOR";
        case TOK_LPAREN:     return "LPAREN";
        case TOK_RPAREN:     return "RPAREN";
        default:             return "UNKNOWN";
    }
}

/* ============================================================
 *  HELPER: Print a separator line
 * ============================================================ */
void printSeparator(void) {
    printf("\n----------------------------------------------------------\n");
}

/* ============================================================
 *  PHASE 1 — LEXICAL ANALYSIS
 *
 *  Scans the input string character-by-character and groups
 *  characters into meaningful tokens:
 *    NUMBER     : digit sequence (supports decimals)
 *    IDENTIFIER : letter/underscore followed by alphanumerics
 *    OPERATOR   : + - * / % ^
 *    LPAREN     : (
 *    RPAREN     : )
 *    UNKNOWN    : anything else  → error
 *
 *  Time Complexity: O(n)  where n = length of expression
 * ============================================================ */
int lexicalAnalysis(const char *expr) {
    tokenCount = 0;
    int i = 0;
    int n = strlen(expr);

    printf("\n[PHASE 1] LEXICAL ANALYSIS\n");
    printSeparator();

    while (i < n) {
        /* Skip whitespace */
        if (isspace(expr[i])) { i++; continue; }

        Token tok;

        /* --- NUMBER --- */
        if (isdigit(expr[i]) || (expr[i] == '.' && isdigit(expr[i+1]))) {
            int j = 0;
            int hasDot = 0;
            while (i < n && (isdigit(expr[i]) || (expr[i] == '.' && !hasDot))) {
                if (expr[i] == '.') hasDot = 1;
                tok.value[j++] = expr[i++];
            }
            tok.value[j] = '\0';
            tok.type = TOK_NUMBER;
        }
        /* --- IDENTIFIER --- */
        else if (isalpha(expr[i]) || expr[i] == '_') {
            int j = 0;
            while (i < n && (isalnum(expr[i]) || expr[i] == '_'))
                tok.value[j++] = expr[i++];
            tok.value[j] = '\0';
            tok.type = TOK_IDENTIFIER;
        }
        /* --- OPERATOR --- */
        else if (isOperator(expr[i])) {
            tok.value[0] = expr[i];
            tok.value[1] = '\0';
            tok.type = TOK_OPERATOR;
            i++;
        }
        /* --- LEFT PAREN --- */
        else if (expr[i] == '(') {
            tok.value[0] = '(';
            tok.value[1] = '\0';
            tok.type = TOK_LPAREN;
            i++;
        }
        /* --- RIGHT PAREN --- */
        else if (expr[i] == ')') {
            tok.value[0] = ')';
            tok.value[1] = '\0';
            tok.type = TOK_RPAREN;
            i++;
        }
        /* --- UNKNOWN / ERROR --- */
        else {
            printf("  [ERROR] Unknown character: '%c' at position %d\n", expr[i], i);
            tok.value[0] = expr[i];
            tok.value[1] = '\0';
            tok.type = TOK_UNKNOWN;
            i++;
        }

        tokens[tokenCount++] = tok;
    }

    /* Print tokens */
    printf("  Tokens found: %d\n\n", tokenCount);
    printf("  %-5s  %-14s  %s\n", "No.", "TYPE", "VALUE");
    printf("  %-5s  %-14s  %s\n", "---", "----", "-----");
    for (int t = 0; t < tokenCount; t++) {
        printf("  %-5d  %-14s  %s\n",
               t + 1,
               tokenTypeName(tokens[t].type),
               tokens[t].value);
    }

    /* Compact token list (like specification example) */
    printf("\n  Token Stream:\n  ");
    for (int t = 0; t < tokenCount; t++) {
        printf("%s(%s)", tokenTypeName(tokens[t].type), tokens[t].value);
        if (t < tokenCount - 1) printf(", ");
    }
    printf("\n");

    /* Return 0 if any UNKNOWN token found */
    for (int t = 0; t < tokenCount; t++)
        if (tokens[t].type == TOK_UNKNOWN) return 0;
    return 1;
}

/* ============================================================
 *  PHASE 2 — SYNTAX ANALYSIS
 *
 *  Validates the token stream using these rules:
 *    (a) Balanced parentheses
 *    (b) No two consecutive operators
 *    (c) Expression does not start or end with an operator
 *    (d) Operator must have operands on both sides
 *    (e) No empty parentheses  ()
 *
 *  Time Complexity: O(n)
 * ============================================================ */
int syntaxAnalysis(void) {
    printf("\n[PHASE 2] SYNTAX ANALYSIS\n");
    printSeparator();

    int parenDepth = 0;
    int errors     = 0;

    for (int i = 0; i < tokenCount; i++) {
        TokenType cur  = tokens[i].type;
        TokenType prev = (i > 0) ? tokens[i-1].type : -1;
        TokenType next = (i < tokenCount-1) ? tokens[i+1].type : -1;

        /* Track paren balance */
        if (cur == TOK_LPAREN)  parenDepth++;
        if (cur == TOK_RPAREN)  parenDepth--;

        /* Unbalanced close paren */
        if (parenDepth < 0) {
            printf("  [ERROR] Unexpected ')' at token %d\n", i+1);
            errors++; parenDepth = 0;
        }

        /* Expression starts with operator (but allow unary minus? No for simplicity) */
        if (i == 0 && cur == TOK_OPERATOR) {
            printf("  [ERROR] Expression cannot start with operator '%s'\n", tokens[i].value);
            errors++;
        }

        /* Expression ends with operator */
        if (i == tokenCount-1 && cur == TOK_OPERATOR) {
            printf("  [ERROR] Expression cannot end with operator '%s'\n", tokens[i].value);
            errors++;
        }

        /* Two consecutive operators */
        if (cur == TOK_OPERATOR && prev == TOK_OPERATOR) {
            printf("  [ERROR] Consecutive operators at tokens %d and %d\n", i, i+1);
            errors++;
        }

        /* Operator not followed by operand or LPAREN */
        if (cur == TOK_OPERATOR) {
            if (next != TOK_NUMBER && next != TOK_IDENTIFIER && next != TOK_LPAREN) {
                printf("  [ERROR] Operator '%s' at token %d has no right operand\n",
                       tokens[i].value, i+1);
                errors++;
            }
        }

        /* Empty parentheses () */
        if (cur == TOK_LPAREN && next == TOK_RPAREN) {
            printf("  [ERROR] Empty parentheses at token %d\n", i+1);
            errors++;
        }

        /* Operand directly followed by operand (missing operator) */
        if ((cur == TOK_NUMBER || cur == TOK_IDENTIFIER) &&
            (prev == TOK_NUMBER || prev == TOK_IDENTIFIER)) {
            printf("  [ERROR] Missing operator between tokens %d and %d\n", i, i+1);
            errors++;
        }
    }

    /* Unbalanced open paren */
    if (parenDepth != 0) {
        printf("  [ERROR] %d unclosed parenthesis(es)\n", parenDepth);
        errors++;
    }

    if (errors == 0)
        printf("  Result: VALID expression ✔\n");
    else
        printf("\n  Result: INVALID expression — %d error(s) found ✘\n", errors);

    return (errors == 0);
}

/* ============================================================
 *  PHASE 3 — INFIX TO POSTFIX  (Shunting-Yard Algorithm)
 *
 *  Uses a character stack for operators.
 *  Precedence rules handled via precedence() function.
 *  ^ (exponentiation) is right-associative.
 *
 *  Time Complexity: O(n)
 * ============================================================ */
void infixToPostfix(const char *expr) {
    printf("\n[PHASE 3] INFIX TO POSTFIX CONVERSION\n");
    printSeparator();

    CharStack opStack;
    cs_init(&opStack);

    postfixLen = 0;
    memset(postfix, 0, sizeof(postfix));

    /* We operate on the TOKEN list, not raw chars, so multi-char
       identifiers and numbers are handled correctly.               */

    /* Build postfix token list as a space-separated string         */
    char postfixTokens[MAX_TOKENS][64];
    int  pfCount = 0;

    /* Operator stack stores single chars; multi-char ops not needed
       since we only support single-char operators (+,-,*,/,%,^)    */

    printf("  Step-by-step conversion:\n");
    printf("  %-5s  %-20s  %-20s  %s\n", "Step", "Token", "Stack", "Output");
    printf("  %-5s  %-20s  %-20s  %s\n", "----", "-----", "-----", "------");

    /* We'll use a string stack for operators since tokens may be
       multi-character (identifiers). But operators are 1 char each. */
    CharStack ops;
    cs_init(&ops);

    /* Build temporary output buffer for display */
    char outputBuf[MAX_EXPR] = "";

    for (int i = 0; i < tokenCount; i++) {
        Token *t = &tokens[i];
        char stackBuf[MAX_EXPR] = "";

        if (t->type == TOK_NUMBER || t->type == TOK_IDENTIFIER) {
            /* Operand → straight to output */
            strcpy(postfixTokens[pfCount++], t->value);
            if (strlen(outputBuf)) strcat(outputBuf, " ");
            strcat(outputBuf, t->value);
        }
        else if (t->type == TOK_LPAREN) {
            cs_push(&ops, '(');
        }
        else if (t->type == TOK_RPAREN) {
            /* Pop until matching LPAREN */
            while (!cs_isEmpty(&ops) && cs_peek(&ops) != '(') {
                char op[2] = { cs_pop(&ops), '\0' };
                strcpy(postfixTokens[pfCount++], op);
                if (strlen(outputBuf)) strcat(outputBuf, " ");
                strcat(outputBuf, op);
            }
            if (!cs_isEmpty(&ops)) cs_pop(&ops); /* discard '(' */
        }
        else if (t->type == TOK_OPERATOR) {
            char curOp = t->value[0];
            /* For right-associative ^ use strict less-than */
            while (!cs_isEmpty(&ops) && cs_peek(&ops) != '(' &&
                   ((curOp != '^' && precedence(cs_peek(&ops)) >= precedence(curOp)) ||
                    (curOp == '^' && precedence(cs_peek(&ops)) >  precedence(curOp)))) {
                char op[2] = { cs_pop(&ops), '\0' };
                strcpy(postfixTokens[pfCount++], op);
                if (strlen(outputBuf)) strcat(outputBuf, " ");
                strcat(outputBuf, op);
            }
            cs_push(&ops, curOp);
        }

        /* Build stack display string */
        for (int k = 0; k <= ops.top; k++) {
            stackBuf[k] = ops.data[k];
            stackBuf[k+1] = '\0';
        }
        printf("  %-5d  %-20s  %-20s  %s\n",
               i+1, t->value,
               cs_isEmpty(&ops) ? "(empty)" : stackBuf,
               strlen(outputBuf) ? outputBuf : "(empty)");
    }

    /* Pop remaining operators */
    while (!cs_isEmpty(&ops)) {
        char op[2] = { cs_pop(&ops), '\0' };
        strcpy(postfixTokens[pfCount++], op);
        if (strlen(outputBuf)) strcat(outputBuf, " ");
        strcat(outputBuf, op);
    }

    /* Build compact postfix string (no spaces) for display */
    postfixLen = 0;
    for (int i = 0; i < pfCount; i++) {
        strcat(postfix + postfixLen, postfixTokens[i]);
        postfixLen += strlen(postfixTokens[i]);
    }

    printf("\n  Postfix Expression : %s\n", outputBuf);
    printf("  Compact Postfix    : %s\n", postfix);
}

/* ============================================================
 *  PHASE 4 — INTERMEDIATE CODE GENERATION
 *
 *  Generates Three-Address Code (TAC) from the postfix token
 *  stream.  Uses a string stack:
 *    - Push operands.
 *    - On operator: pop two operands, create  ti = op1 op op2,
 *      push  ti  back.
 *
 *  Time Complexity: O(n)
 * ============================================================ */
void generateIntermediateCode(void) {
    printf("\n[PHASE 4] INTERMEDIATE CODE GENERATION (Three-Address Code)\n");
    printSeparator();

    /* Re-tokenize the postfix string into individual tokens */
    char postfixTokens[MAX_TOKENS][64];
    int  pfCount = 0;

    /* The postfix string was stored compactly; re-split from token list */
    /* Instead, replay Phase 3 token order directly using tacTokens      */

    /* Build postfix token array from token list again (same logic)      */
    CharStack ops;
    cs_init(&ops);

    char pfArr[MAX_TOKENS][64];
    int  pfIdx = 0;

    for (int i = 0; i < tokenCount; i++) {
        Token *t = &tokens[i];
        if (t->type == TOK_NUMBER || t->type == TOK_IDENTIFIER) {
            strcpy(pfArr[pfIdx++], t->value);
        } else if (t->type == TOK_LPAREN) {
            cs_push(&ops, '(');
        } else if (t->type == TOK_RPAREN) {
            while (!cs_isEmpty(&ops) && cs_peek(&ops) != '(') {
                char op[2] = { cs_pop(&ops), '\0' };
                strcpy(pfArr[pfIdx++], op);
            }
            if (!cs_isEmpty(&ops)) cs_pop(&ops);
        } else if (t->type == TOK_OPERATOR) {
            char curOp = t->value[0];
            while (!cs_isEmpty(&ops) && cs_peek(&ops) != '(' &&
                   ((curOp != '^' && precedence(cs_peek(&ops)) >= precedence(curOp)) ||
                    (curOp == '^' && precedence(cs_peek(&ops)) >  precedence(curOp)))) {
                char op[2] = { cs_pop(&ops), '\0' };
                strcpy(pfArr[pfIdx++], op);
            }
            cs_push(&ops, curOp);
        }
    }
    while (!cs_isEmpty(&ops)) {
        char op[2] = { cs_pop(&ops), '\0' };
        strcpy(pfArr[pfIdx++], op);
    }

    /* Now generate TAC from pfArr */
    StrStack operands;
    ss_init(&operands);
    tacCount = 0;
    int tempNum = 1;

    printf("  %-8s  %-10s  %-4s  %-10s\n", "Temp", "Operand1", "Op", "Operand2");
    printf("  %-8s  %-10s  %-4s  %-10s\n", "----", "--------", "--", "--------");

    for (int i = 0; i < pfIdx; i++) {
        if (!isOperator(pfArr[i][0]) || strlen(pfArr[i]) > 1) {
            /* Operand */
            ss_push(&operands, pfArr[i]);
        } else {
            /* Operator: pop two operands */
            if (ss_isEmpty(&operands)) {
                printf("  [ERROR] Not enough operands for operator '%s'\n", pfArr[i]);
                return;
            }
            char op2[64], op1[64];
            strcpy(op2, ss_pop(&operands));
            if (ss_isEmpty(&operands)) {
                printf("  [ERROR] Not enough operands for operator '%s'\n", pfArr[i]);
                return;
            }
            strcpy(op1, ss_pop(&operands));

            /* Create temporary */
            TAC tac;
            sprintf(tac.result, "t%d", tempNum++);
            strcpy(tac.op1, op1);
            strcpy(tac.operator_, pfArr[i]);
            strcpy(tac.op2, op2);
            tacCode[tacCount++] = tac;

            printf("  %-8s  %-10s  %-4s  %-10s\n",
                   tac.result, tac.op1, tac.operator_, tac.op2);

            /* Push the temp variable back */
            ss_push(&operands, tac.result);
        }
    }

    printf("\n  Generated Three-Address Code:\n");
    for (int i = 0; i < tacCount; i++) {
        printf("    %s = %s %s %s\n",
               tacCode[i].result,
               tacCode[i].op1,
               tacCode[i].operator_,
               tacCode[i].op2);
    }
}

/* ============================================================
 *  PHASE 5 — EXPRESSION EVALUATION
 *
 *  Evaluates the postfix expression numerically.
 *  Works ONLY when all tokens are numbers (no identifiers).
 *  Handles division-by-zero and modulus-by-zero.
 *
 *  Time Complexity: O(n)
 * ============================================================ */
void evaluateExpression(void) {
    printf("\n[PHASE 5] EXPRESSION EVALUATION\n");
    printSeparator();

    /* Check all operands are numbers */
    for (int i = 0; i < tokenCount; i++) {
        if (tokens[i].type == TOK_IDENTIFIER) {
            printf("  [INFO] Expression contains identifiers ('%s').\n",
                   tokens[i].value);
            printf("         Numeric evaluation requires all operands to be numbers.\n");
            printf("         Skipping evaluation.\n");
            return;
        }
    }

    /* Build postfix token array */
    CharStack ops;
    cs_init(&ops);

    char pfArr[MAX_TOKENS][64];
    int  pfIdx = 0;

    for (int i = 0; i < tokenCount; i++) {
        Token *t = &tokens[i];
        if (t->type == TOK_NUMBER) {
            strcpy(pfArr[pfIdx++], t->value);
        } else if (t->type == TOK_LPAREN) {
            cs_push(&ops, '(');
        } else if (t->type == TOK_RPAREN) {
            while (!cs_isEmpty(&ops) && cs_peek(&ops) != '(') {
                char op[2] = { cs_pop(&ops), '\0' };
                strcpy(pfArr[pfIdx++], op);
            }
            if (!cs_isEmpty(&ops)) cs_pop(&ops);
        } else if (t->type == TOK_OPERATOR) {
            char curOp = t->value[0];
            while (!cs_isEmpty(&ops) && cs_peek(&ops) != '(' &&
                   ((curOp != '^' && precedence(cs_peek(&ops)) >= precedence(curOp)) ||
                    (curOp == '^' && precedence(cs_peek(&ops)) >  precedence(curOp)))) {
                char op2c[2] = { cs_pop(&ops), '\0' };
                strcpy(pfArr[pfIdx++], op2c);
            }
            cs_push(&ops, curOp);
        }
    }
    while (!cs_isEmpty(&ops)) {
        char op[2] = { cs_pop(&ops), '\0' };
        strcpy(pfArr[pfIdx++], op);
    }

    /* Evaluate using a double stack */
    double numStack[MAX_STACK];
    int    numTop = -1;

    printf("  Step-by-step evaluation:\n");

    for (int i = 0; i < pfIdx; i++) {
        if (!isOperator(pfArr[i][0])) {
            /* Push number */
            double val = atof(pfArr[i]);
            numStack[++numTop] = val;
            printf("    Push %s  →  stack top = %.4g\n", pfArr[i], val);
        } else {
            if (numTop < 1) {
                printf("  [ERROR] Stack underflow at operator '%s'\n", pfArr[i]);
                return;
            }
            double b = numStack[numTop--];
            double a = numStack[numTop--];
            double result = 0.0;
            char   op     = pfArr[i][0];

            switch (op) {
                case '+': result = a + b; break;
                case '-': result = a - b; break;
                case '*': result = a * b; break;
                case '/':
                    if (b == 0.0) {
                        printf("  [ERROR] Division by zero!\n");
                        return;
                    }
                    result = a / b;
                    break;
                case '%':
                    if ((int)b == 0) {
                        printf("  [ERROR] Modulus by zero!\n");
                        return;
                    }
                    result = (int)a % (int)b;
                    break;
                case '^': {
                    /* Simple integer power */
                    result = 1.0;
                    int exp = (int)b;
                    for (int k = 0; k < (exp < 0 ? -exp : exp); k++)
                        result *= a;
                    if (exp < 0) result = 1.0 / result;
                    break;
                }
            }

            numStack[++numTop] = result;
            printf("    %.4g %c %.4g = %.4g\n", a, op, b, result);
        }
    }

    if (numTop == 0)
        printf("\n  Final Result = %.10g\n", numStack[0]);
    else
        printf("  [ERROR] Malformed expression (extra operands on stack)\n");
}

/* ============================================================
 *  COMPILE ALL PHASES  (convenience wrapper)
 * ============================================================ */
void compileExpression(const char *expr) {
    printf("\n==========================================================\n");
    printf("  INPUT EXPRESSION: %s\n", expr);
    printf("==========================================================\n");

    /* Phase 1 */
    int lexOk = lexicalAnalysis(expr);
    if (!lexOk) {
        printf("\n  [ABORT] Lexical errors found. Stopping.\n");
        return;
    }

    /* Phase 2 */
    int synOk = syntaxAnalysis();
    if (!synOk) {
        printf("\n  [ABORT] Syntax errors found. Stopping.\n");
        return;
    }

    /* Phase 3 */
    infixToPostfix(expr);

    /* Phase 4 */
    generateIntermediateCode();

    /* Phase 5 */
    evaluateExpression();

    printf("\n==========================================================\n");
    printf("  COMPILATION COMPLETE\n");
    printf("==========================================================\n");
}

/* ============================================================
 *  MENU — DISPLAY
 * ============================================================ */
void showMenu(void) {
    printf("\n___________________________________________\n");
    printf("│        MINI COMPILER — MAIN MENU         │\n");
    printf("|__________________________________________|\n");
    printf("│  1. Compile an expression (all phases)   │\n");
    printf("│  2. Run Phase 1: Lexical Analysis only   │\n");
    printf("│  3. Run Phase 2: Syntax Check only       │\n");
    printf("│  4. Run Phase 3: Infix → Postfix only    │\n");
    printf("│  5. Run Phase 4: Intermediate Code only  │\n");
    printf("│  6. Run Phase 5: Evaluate expression     │\n");
    printf("│  7. Run built-in test cases              │\n");
    printf("│  8. Exit                                 │\n");
    printf("____________________________________________\n");
    printf("  Choice: ");
}

/* ============================================================
 *  TEST CASES
 * ============================================================ */
void runTestCases(void) {
    const char *tests[] = {
        "3 + 5 * 2",
        "a + b * c",
        "(3 + 5) * 2",
        "10 / 2 + 3 * 4 - 1",
        "a + b * (c - d) / e",
        "2 ^ 3 ^ 2",        /* right-associative: 2^(3^2) = 2^9 = 512 */
        "3 + * 5",          /* SYNTAX ERROR: consecutive operators     */
        "( 3 + 5",          /* SYNTAX ERROR: unbalanced parens         */
        "10 / 0",           /* RUNTIME ERROR: division by zero         */
        "3 + 5 * 2 - 8 / 4" /* mixed                                  */
    };
    int n = sizeof(tests) / sizeof(tests[0]);

    printf("\n\n***** RUNNING BUILT-IN TEST CASES *****\n");
    for (int i = 0; i < n; i++) {
        printf("\n\n===== TEST CASE %d =====\n", i+1);
        compileExpression(tests[i]);
    }
}

/* ============================================================
 *  MAIN
 * ============================================================ */
int main(void) {
    printf("╔══════════════════════════════════════════╗\n");
    printf("║       MINI COMPILER PROJECT IN C        ║\n");
    printf("║  Lexer → Parser → Postfix → TAC → Eval ║\n");
    printf("╚══════════════════════════════════════════╝\n");

    char expr[MAX_EXPR];
    int  choice;

    while (1) {
        showMenu();
        if (scanf("%d", &choice) != 1) { while(getchar()!='\n'); continue; }
        while (getchar() != '\n');  /* flush newline */

        if (choice == 8) {
            printf("\n  Goodbye!\n\n");
            break;
        }

        if (choice >= 1 && choice <= 6) {
            printf("  Enter expression: ");
            fgets(expr, sizeof(expr), stdin);
            expr[strcspn(expr, "\n")] = '\0';  /* strip newline */
        }

        switch (choice) {
            case 1: compileExpression(expr); break;
            case 2: lexicalAnalysis(expr);   break;
            case 3:
                lexicalAnalysis(expr);
                syntaxAnalysis();
                break;
            case 4:
                lexicalAnalysis(expr);
                if (syntaxAnalysis()) infixToPostfix(expr);
                break;
            case 5:
                lexicalAnalysis(expr);
                if (syntaxAnalysis()) {
                    infixToPostfix(expr);
                    generateIntermediateCode();
                }
                break;
            case 6:
                lexicalAnalysis(expr);
                if (syntaxAnalysis()) {
                    infixToPostfix(expr);
                    evaluateExpression();
                }
                break;
            case 7: runTestCases(); break;
            default: printf("  Invalid choice.\n"); break;
        }
    }

    return 0;
}

/*
 * ============================================================
 *  MODULE SUMMARY
 * ============================================================
 *
 *  lexicalAnalysis()          O(n)
 *    Scans input char-by-char, emits typed Token structs.
 *
 *  syntaxAnalysis()           O(n)
 *    Single pass over token array; checks 5 grammar rules.
 *
 *  infixToPostfix()           O(n)
 *    Shunting-Yard: push/pop CharStack for operators.
 *    Multi-char identifiers handled via token array.
 *
 *  generateIntermediateCode() O(n)
 *    Re-runs postfix conversion, uses StrStack for operands;
 *    emits TAC struct for each binary operation.
 *
 *  evaluateExpression()       O(n)
 *    Postfix evaluation on double stack; catches /0 and %0.
 *
 *  Overall pipeline:  O(n)  — all phases are linear.
 * ============================================================
 */
