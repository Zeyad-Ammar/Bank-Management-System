<h1>Bank Management System (C++ Console Application)</h1>

A console-based Bank Management System developed in C++ that allows administrators and authorized users to manage clients, perform banking transactions, and manage system users with permission control.




This project was built while learning C++ fundamentals, file handling, structs, vectors, and basic system design.
The system simulates a simple banking environment where data is stored in text files, and users interact with the system through a menu-driven console interface.
_____________________________________________________________________________________________________________________________
<h2>(IMPORTANT SECTION)</h2>
<h3>Test Login Credentials</h3>

To quickly test the system, you can log in using the default administrator account:

Username: admin<br>
Password: 1234

This account has full permissions to access all system features including:

Client management<br>
Transactions<br>
User management<br>

After logging in, you can explore all the system menus and test the available functionalities.
_____________________________________________________________________________________________________________________________

<h3>Features</h3>
 
<h4>Client Management</h4>
<img width="654" height="430" alt="image" src="https://github.com/user-attachments/assets/78c2a8a0-973d-4f33-9840-87a1b0467e12" />
Show all clients<br>
Add new client<br>
Update client information<br>
Delete client<br>
Search for a client<br>
Store client records in file<br>

Each client contains:

Account Number<br>
PIN Code<br>
Name<br>
Phone<br>
Account Balance<br>

<h3>Transactions System</h3>

<img width="616" height="295" alt="image" src="https://github.com/user-attachments/assets/bcdddfc5-fed2-48c3-a99f-9ab26c3caff1" />

Users can perform banking operations such as:

Deposit money<br>
Withdraw money<br>
View total balances<br>
Validate withdrawals against available balance<br>

<h3>User Management</h3>
<img width="629" height="319" alt="image" src="https://github.com/user-attachments/assets/1cdd4c46-0cad-4c09-ae41-50befef00ccc" />

The system includes an authentication system with permission control.

Users can:

Login to the system<br>
Create new users<br>
Update user accounts<br>
Delete users<br>
Search for users<br>
View all users<br>

Each user contains:

Username<br>
Password<br>
Permission level<br>

<h3>Permission System</h3>

The system implements a bitwise permission system to control access to features.

Permissions include:

View clients<br>
Add clients<br>
Delete clients<br>
Update clients<br>
Find clients<br>
Transactions<br>
Manage users<br>

This allows creating users with restricted access to specific operations.

<h3>Data Storage</h3>

The system uses text files as a simple database.

<h3>Concepts Practiced</h3>

This project helped practice many core C++ programming concepts, including:

Structs<br>
Enums<br>
Vectors<br>
File handling (fstream)<br>
String parsing<br>
Menu-driven programs<br>
Authentication systems<br>
Bitwise permission management<br>
Data persistence using files<br>
Modular function design<br>
