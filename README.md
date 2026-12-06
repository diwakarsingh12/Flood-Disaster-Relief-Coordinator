# Flood Disaster Relief Coordinator

## Project Overview
The Flood Disaster Relief Coordinator is a console-based C++ application developed to manage relief requests from families affected by floods.

The system allows users to add relief requests and display the stored requests.

## Features
- Add a new relief request
- Display all stored relief requests
- Validate request information
- Prevent duplicate request IDs
- Assign a default status of Pending to new requests

## Technologies Used
- C++
- Visual Studio Code

## Project Structure
- src/ - Contains the C++ source code
- docs/ - Contains project documentation
- data/ - Reserved for project data files
- tests/ - Reserved for testing
- README.md/ - Project overview and instructions

## How to Compile
Open the project folder in Visual Studio Code.

Compile the source file using a C++ compiler:

bash
g++ src/ReliefRequest.cpp -o ReliefRequest


## How to Run
On Windows:

bash
.\ReliefRequest.exe


## Current Scope
The current version stores relief requests in memory. Data is not preserved after the program exits.

File-based storage and additional features will be implemented in later project phases.

## Binary File Handling 

In CA2, binary file handling was added to make the application data persistent. Earlier, relief request details were stored only in memory. Now, the application stores records in a binary file named `ReliefData.dat`.

The `ReliefRecord` structure uses fixed-size character arrays and integer variables to maintain a consistent record format.

### Implemented Features

- **Save Records:** New relief requests are stored in the binary file.
- **Load Records:** Previously saved records are loaded when the application starts.
- **Search Records:** A relief request can be searched using its unique Request ID.
- **Update Records:** The status of an existing request can be updated in the binary file.
- **Data Persistence:** Records remain available even after the application is closed and restarted.

### File Used

- `ReliefData.dat` – stores relief request records in binary format.

### Testing

The application was tested for adding, displaying, searching, updating and loading records after restarting. Duplicate Request IDs and invalid status values were also tested.
