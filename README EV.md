# Dynamic EV Charging Slot Assignment System

A menu-driven C++ console simulation that assigns electric vehicles to compatible charging stations by priority. Built as a Data Structures micro project by a team of six.

## Features
- Assigns waiting vehicles by priority, reservation, battery level and departure time
- Picks the fastest free station with a matching connector (CCS or Type2)
- Handles station faults, repairs and completed charging sessions
- Shows the waiting queue, event history and station utilization

## Data structures and algorithms
Vector, priority queue, stack, merge sort, binary search

## How to run
Requires a C++17 compiler.

    g++ -std=c++17 main.cpp -o ev
    ./ev

## Limitations
This is a simulation: it does not connect to real chargers, and data is lost when the program closes.

## My contribution
Research, C++ implementation support and performance analysis.
