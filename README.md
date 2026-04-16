# 🧠 Mini Compiler in C

## 📌 Overview

This project is a **Mini Compiler implemented in C** that demonstrates the fundamental phases of compiler design. It processes arithmetic expressions through multiple stages including lexical analysis, syntax validation, postfix conversion, intermediate code generation, and evaluation.

---

## ⚙️ Features

* 🔹 **Lexical Analysis** – Tokenizes input expressions into meaningful tokens
* 🔹 **Syntax Analysis** – Validates expression structure
* 🔹 **Infix to Postfix Conversion** – Uses stack-based algorithm
* 🔹 **Intermediate Code Generation** – Generates Three-Address Code (TAC)
* 🔹 **Expression Evaluation** – Computes final result (for numeric expressions)
* 🔹 **Error Handling** – Detects syntax and runtime errors

---

## 🧩 Compiler Phases Implemented

1. **Lexical Analysis (Tokenization)**
2. **Syntax Analysis (Validation)**
3. **Infix → Postfix Conversion**
4. **Intermediate Code Generation (TAC)**
5. **Expression Evaluation**

---

## 🛠️ Technologies Used

* Language: **C (C99)**
* Compiler: **GCC**

---

## ▶️ How to Run

### Step 1: Compile

```bash
gcc -o mini_compiler Mini_Compiler.c
```

### Step 2: Run

```bash
./mini_compiler
```

---

## 🖥️ Sample Input

```
3 + 5 * 2
```

## 📤 Output Includes

* Token list
* Syntax validation result
* Postfix expression
* Three-address code
* Final evaluated result

---

## 📂 Project Structure

```
Mini_Compiler.c   # Main source code
README.md         # Project documentation
```

---

## ⚠️ Limitations

* Supports only arithmetic expressions
* Limited operator set (+, -, *, /, %, ^)
* No full programming language support

---

## 📚 Learning Outcome

This project helps in understanding:

* Compiler design basics
* Stack-based algorithms
* Expression parsing and evaluation

---

## 👩‍💻 Author

**Tanisha Chandravanshi**

---

## 📜 License

This project is for educational purposes only.
