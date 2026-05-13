🍽️ Restaurant Management System (C Language)

A simple yet powerful console-based Restaurant Management System built using C programming language.
This project uses linked lists and file handling to manage menu items, customer orders, and total sales efficiently.

🚀 Features

👨‍💼 Admin Panel
View full menu
Add new food items
Update existing items
Delete items safely (prevents deleting ordered items)
View total sales

🧑 Customer Panel
View menu
Place orders
View ordered items
Delete orders
Generate bill
💾 Data Persistence
Menu saved in file (menu.txt)
Orders saved in file (orders.txt)
Total sales saved in file (sales.txt)
Data remains available after program restart

🧠 Technologies Used
C Programming Language
Linked List Data Structure
File Handling (CRUD operations)
Standard I/O Library
📂 Project Structure
Restaurant-Management-System/
│
├── main.c              # Main source code
├── menu.txt            # Saved menu data
├── orders.txt          # Saved order data
├── sales.txt           # Total sales record
└── README.md           # Project documentation
⚙️ How to Run
1. Compile the program
gcc main.c -o restaurant
2. Run the program
./restaurant
🔐 Admin Login
Username: admin  
Password: 1234
📊 Example Menu
1. Noodles     - 100
2. Fried Rice  - 120
3. Burger      - 80
4. 
🎯 Learning Outcomes
This project helps to understand:
Linked list operations in C
File handling for data persistence
Real-world system design
Menu-driven program structure
Memory management using malloc/free

📌 Future Improvements
GUI version using Java / Python
Database integration (MySQL)
Online ordering system
Receipt printing system
User authentication system
