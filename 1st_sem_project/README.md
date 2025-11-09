
# Password Manager (C Project)

## Overview
This project is a **local password manager** written in C.  
It lets users store, view, search, edit, and delete passwords securely.  
Passwords are encrypted using XOR encryption before saving to the file.

---

## Features
- Master password authentication
- Add new password
- View all stored passwords
- Search password by application name
- Edit username / password
- Delete saved entry
- XOR-based encryption

---

## Technologies Used
| Component | Technology |
|----------|------------|
| Language | C |
| Storage | File Handling (passwords.txt) |
| Encryption | XOR Cipher |

---

## Run Instructions
```
gcc password_manager.c -o manager
./manager
```

---

## File Structure
```
|-- password_manager.c
|-- passwords.txt         (auto created)
|-- README.md
```

---

## Security Note
This project uses XOR encryption to demonstrate secure storage concepts.  
It is not intended for commercial use.

---

## Author
Suraj Bhan Kumar— CSE (AI & ML Specialization)
