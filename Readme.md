# 🌐 Mini HTML Parser — From Scratch in C++

A lightweight HTML parser built in pure C++, with no external libraries.  
Inspired by how **Firefox's Gecko engine** processes HTML to build the DOM tree.

---

## 🧠 How it works

The parser follows the same core logic used by real browser engines:

1. **Tokenizer** — scans the raw HTML string and extracts tokens one by one (`<div>`, `</p>`, `Hello`, ...)
2. **Stack-based tree builder** — uses a `std::stack` to track open tags and build the node tree
3. **Tree printer** — recursively prints the DOM tree with indentation

```
html
  head
    title
      text: "Test"
  body
    div
      h1
        text: "Bonjour"
      p
        text: "Voici un "
        span
          text: "texte"
        text: " important"
    ul
      li → text: "Item 1"
      li → text: "Item 2"
      li → text: "Item 3"
```

---

## 🏗️ Architecture

```
Node (struct)
├── type     → tag name ("div", "p", "text", ...)
├── content  → text content for text nodes
└── children → list of child Node*
```

### Key functions

| Function | Role |
|---|---|
| `getNextToken()` | Extracts the next token from the HTML string |
| `extractTagName()` | Extracts `"div"` from `"<div>"` |
| `parse()` | Builds the DOM tree using a stack |
| `printTree()` | Recursively prints the tree with indentation |

---

## 🚀 Build & Run

```bash
g++ main.cpp -o parser
./parser
```

---

## 📌 Concepts covered

- Tokenization (same principle as C++ compilers)
- Stack-based recursive parsing
- Tree data structures
- Composite design pattern (GoF)
- Recursive tree traversal

---

## 🔭 What's next

- [ ] Handle HTML attributes (`<div class="container">`)
- [ ] Handle self-closing tags (`<br/>`, `<img/>`)
- [ ] CSS selector matching on the DOM tree

---

*Built in one evening as a C++ challenge — understanding how browsers work under the hood.*