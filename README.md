# Carpooling Management System

## Project Overview

The **Carpooling Management System** is a console-based application developed using C++ that automates passenger grouping and driver allocation for shared rides.

The system groups passengers travelling to the same destination, enforces passenger capacity limits, calculates individual fares based on travel distance, and automatically assigns drivers to eligible groups.

The project demonstrates Object-Oriented Programming (OOP) concepts along with dynamic memory allocation and STL containers in C++.

## Features

- **Passenger Registration:** Accepts passenger details including name, ID, pickup location, destination and travel distance.
- **ID Validation:** Validates passenger IDs to ensure they contain exactly 10 numeric digits.
- **Automatic Passenger Grouping:** Groups passengers travelling to the same destination.
- **Group Capacity Management:** Restricts each carpool group to a maximum of 4 passengers.
- **Minimum Passenger Requirement:** Groups with fewer than 2 passengers are rejected.
- **Fare Calculation:** Automatically calculates fares based on distance travelled.
- **Driver Allocation:** Assigns a driver with a unique automatically generated driver ID to each eligible group.
- **Distance-Based Sorting:** Arranges passengers in descending order of travel distance.
- **Rejected Passenger Management:** Maintains a separate collection of rejected passengers.
- **Memory Management:** Uses dynamic memory allocation and proper memory cleanup to prevent memory leaks.

## Technologies Used

- **Programming Language:** C++
- **Libraries:** iostream, vector, algorithm, iomanip, cctype
- **Concepts:** Object-Oriented Programming, Standard Template Library (STL), Dynamic Memory Allocation

## Object-Oriented Programming Concepts

The project implements the following OOP concepts:

| Concept | Implementation |
|---|---|
| Inheritance | Passenger and Driver classes inherit from the User base class. |
| Abstraction | User is an abstract base class with a pure virtual display() function. |
| Polymorphism | Passenger and Driver override the display() function. |
| Encapsulation | Protected and private data members control access to class attributes. |
| Constructors | Initialize passenger and driver objects. |
| Static Members | Maintain passenger and driver counts across objects. |

## Fare Calculation Logic

The fare is calculated based on the passenger's travel distance:

- For distances below 1 km: Flat fare of ₹30.
- For distances of 1 km or more: ₹20 per kilometre.

**Formula:**

Fare = Distance × ₹20 (for distances ≥ 1 km)

## Carpooling Logic

1. Passengers enter their personal and travel details.
2. Passenger IDs are validated.
3. Invalid passengers are rejected.
4. Valid passengers are grouped according to their destination.
5. Each group can accommodate a maximum of 4 passengers.
6. Groups containing fewer than 2 passengers are rejected.
7. Eligible groups are sorted by descending travel distance.
8. A driver is automatically allocated to each eligible group.
9. Passenger details, driver information and fares are displayed.
10. Rejected passengers are displayed separately.

## How to Run the Project

**1. Clone the repository**

```bash
git clone https://github.com/YOUR-USERNAME/carpooling-management-system.git
```

**2. Navigate to the project directory**

```bash
cd carpooling-management-system
```

**3. Compile the program**

```bash
g++ main.cpp -o carpooling
```

**4. Execute the program**

```bash
./carpooling
```

For Windows:

```bash
carpooling.exe
```

## Learning Outcomes

- Understanding inheritance, abstraction and runtime polymorphism.
- Implementing dynamic object creation using pointers.
- Working with STL vectors and algorithms.
- Applying sorting and grouping techniques.
- Managing dynamically allocated memory.
- Developing a real-world application using C++.

## Project Information

**Project Name:** Carpooling Management System

**Language:** C++

**Project Type:** Console-Based Application

**Domain:** Transportation and Ride Sharing
