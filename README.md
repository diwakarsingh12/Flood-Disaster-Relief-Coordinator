
# Flood Disaster Relief Coordinator

## Project Overview

The Flood Disaster Relief Coordinator is a console-based C++ application developed to manage relief requests from families affected by floods.

It helps maintain family details, affected areas, urgency levels, required supplies, quantities, and request statuses.

## Features

- Add new relief requests
- Display all relief requests
- Search requests using Request ID
- Update the status of a request
- Delete a relief request with confirmation
- Validate input and prevent duplicate Request IDs
- Store and load records using binary file handling
- Sort requests according to urgency
- Display high-priority requests separately
- Count high-urgency requests

## C++ Concepts Used

- Classes and Objects
- Constructors and Copy Constructor
- Destructor
- Encapsulation
- Inheritance
- Friend Functions
- Operator Overloading
- Type Conversion
- Dynamic Memory Allocation
- Runtime Polymorphism
- Exception Handling
- Function Templates and Class Templates
- STL Vector and List
- STL Algorithms: sort(), find_if(), count_if()

## File Handling

The application uses binary file handling to store relief request records in `ReliefData.dat`.

It supports saving, loading, searching, and updating records so that data can remain available after restarting the program.

## Technologies Used

- C++
- Visual Studio Code
- GCC Compiler

## Project Structure

```text
Flood-Disaster-Relief-Coordinator/
│
├── ReliefRequest.cpp
├── ReliefData.dat
├── .gitignore
└── README.md
```

## How to Compile

Open the project folder in the terminal and run:

```bash
g++ ReliefRequest.cpp -o ReliefRequest
```

## How to Run

On Windows, run:

```powershell
.\ReliefRequest.exe
```

## Purpose

The purpose of this project is to apply C++ programming concepts to a practical situation and demonstrate how a computerized system can help organize flood relief requests.
