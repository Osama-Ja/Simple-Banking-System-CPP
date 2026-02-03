# Banking Management System (C++)

This is a console-based application developed in C++ to manage banking records. The project focuses on implementing fundamental programming concepts such as file handling, data structures, and system logic to simulate a real-world banking environment.

### Core Features
- **Client Management**: Full functionality to add new clients, delete records, or update existing information.
- **Transaction Module**: Supports deposits and withdrawals with real-time balance validation to prevent overdrafts.
- **Persistent Storage**: All data is stored in and retrieved from a local text file (Clients.txt), ensuring data is preserved after the program closes.
- **Navigation System**: Organized through a menu-driven interface for easy access to different system modules.

### Technical Implementation
- **Structs**: Used for organized data representation of client profiles.
- **String Tokenization**: Implemented to parse and convert raw file data into usable program objects.
- **Vectors (STL)**: Utilized for efficient memory management and data manipulation.
- **File I/O**: Leveraged the fstream library for robust database management.

### Project Files
- **main.cpp**: Contains the source code, logic, and user interface.
- **Clients.txt**: The text-based database used for storing records.