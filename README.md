# DIT400_Console_Course_Management_System
Repository of Group 7 for the OOP Assignment

---

## Team Members

| Member              |                    Role             | Student ID |
|---------------------|-------------------------------------|------------|
| Manju Kabba         | Authentication & File I/O Lead      | 2511850    |
| Pewee Flomoku       | Course CRUD & Array Management Lead | 2511851    |
| Patricia M. Davis   | Search/Update & Java Lead           | 2511849    |

---

## Description
This project is a **console-based Course Management System** implemented in **Java**.  
It uses **parallel arrays** to manage course records and persists data using text files.  

- **users.txt** → stores login credentials (`username|password`)  
- **courses.txt** → stores course information (`courseId|title|creditHours`)  

The system supports:
- User registration & login  
- Add, delete, update, search, and list courses  
- Data persistence between runs  

---

## Functional Requirements Implemented
1. **User Registration & Login**
   - New users can register.
   - Existing users can log in.
   - Credentials stored in `users.txt`.

2. **Course Management**
   - **Add Course**: Prevents duplicate `courseId`.
   - **Delete Course**: Removes by `courseId`.
   - **Search Course**: By `courseId` or title substring.
   - **Update Course**: Edit course `title` or `creditHours`.
   - **List All Courses**: Displays all stored courses.

3. **Storage**
   - Uses **parallel arrays** with a max size of 1000.
   - Changes saved immediately to `courses.txt`.

---

## Build & Run Instructions

### Prerequisites
- Install **Java JDK 8+**
- Ensure `javac` and `java` are in your PATH.

### Compile
```bash
javac Main.java

