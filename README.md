Bank Management System (C++ Console Application)

A console-based Bank Management System developed in C++ that allows administrators and authorized users to manage clients, perform banking transactions, and manage system users with permission control.

This project was built while learning C++ fundamentals, file handling, structs, vectors, and basic system design.
The system simulates a simple banking environment where data is stored in text files, and users interact with the system through a menu-driven console interface.
------------------------------------------------------------------------------------------------------------------------------------
(IMPORTANT SECTION):
Test Login Credentials

To quickly test the system, you can log in using the default administrator account:

Username: admin
Password: 1234

This account has full permissions to access all system features including:

Client management

Transactions

User management

After logging in, you can explore all the system menus and test the available functionalities.
------------------------------------------------------------------------------------------------------------------------------------

 Features
 
Client Management

Show all clients
Add new client
Update client information
Delete client
Search for a client
Store client records in file

Each client contains:

Account Number
PIN Code
Name
Phone
Account Balance

 Transactions System

Users can perform banking operations such as:

Deposit money
Withdraw money
View total balances
Validate withdrawals against available balance

 User Management

The system includes an authentication system with permission control.

Users can:

Login to the system
Create new users
Update user accounts
Delete users
Search for users
View all users

Each user contains:

Username
Password
Permission level

 Permission System

The system implements a bitwise permission system to control access to features.

Permissions include:

View clients
Add clients
Delete clients
Update clients
Find clients
Transactions
Manage users

This allows creating users with restricted access to specific operations.

 Data Storage

The system uses text files as a simple database.

Concepts Practiced

This project helped practice many core C++ programming concepts, including:

Structs
Enums
Vectors
File handling (fstream)
String parsing
Menu-driven programs
Authentication systems
Bitwise permission management
Data persistence using files
Modular function design
