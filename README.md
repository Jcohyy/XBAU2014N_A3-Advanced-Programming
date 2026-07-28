# University Management System with Academic Grade Analysis

**UOW XBAU2014N Advanced Programming A3**

**Author:** Joie Khoo Huan Yun  
**Student ID:** 0209184  
**Date:** 28/7/2026  
**Github Repo:** https://github.com/Jcohyy/XBAU2014N_A3-Advanced-Programming

---

## Overview

This program is an extension to the coursework management system created in the previous assignment. This version introduces an academic grade analysis system with more detailed reporting features, alongside several adjustments and optimizations to the existing code structure. The project demonstrates the implementation of templates and STL containers (`vector` and `map`) to improve the flexibility, maintainability, and extensibility of the system.

---

## How to Run

1. Build and run the project using your preferred C++ IDE (e.g. Code::Blocks, Visual Studio) or execute the compiled `.exe`.
2. Ensure the required data files are in the same directory as the executable:
   - `course.txt`
   - `components.txt`
   - `student.txt`
   - `marks.txt`
3. If all files are read successfully, press **Enter** to continue.
4. From the main menu, choose:
   - **1** – Students Menu
   - **2** – Course Menu
   - **0** – Save all data and exit

---

## Features

### Student Management

- View student details
- Enter coursework marks
- Update existing marks
- Generate student reports with grades and CGPA

### Course Management

- View course details
- Edit credit hours
- Add coursework components
- Edit existing components

### Academic Grade Analysis

- Generate enhanced student reports with statistical analysis
- Generate course grade distribution reports
- Display highest, lowest, average, and standard deviation of marks
- Display the frequency of each grade achieved in a course

---

## Enhancements

This version extends the previous coursework management system with the following improvements:

- Implemented template functions for reusable statistical calculations.
- Replaced fixed-size arrays with STL `vector` containers for dynamic data storage.
- Utilized STL `map` to calculate and display grade distributions.
- Improved maximum marks validation by validating against each component's stored maximum marks.
- Updated weightage validation logic.
- Refactored grade calculation to support flexible grade boundary configurations for each course.

---

## File Format

### `course.txt`

```text
CourseCode;CourseName;CreditHour
```

### `components.txt`

```text
CourseCode;ComponentID;ComponentName;MaxMarks;Weightage
```

### `student.txt`

```text
StudentID;StudentName
```

### `marks.txt`

```text
StudentID;CourseCode;ComponentID;MarksObtained
```

---

## Technologies Used

- C++
- Object-Oriented Programming (OOP)
- Templates (Generic Programming)
- STL Containers (`vector`, `map`)
- File Handling (`fstream`)

---

## Project Structure

```text
├── Course.h / Course.cpp
├── Student.h / Student.cpp
├── Person.h
├── Marks.h / Marks.cpp
├── Component.h / Component.cpp
├── GradeBoundary.h / GradeBoundary.cpp
├── Statistics.h
├── utils.h / utils.cpp
├── main.cpp
├── course.txt
├── components.txt
├── student.txt
├── marks.txt
└── README.md
```

---

## Sample Outputs

### Student Report

![Student Report](student_report.png)

### Grade Distribution Report

![Grade Distribution](grade_distribution.png)
