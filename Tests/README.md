# Descriptions of test cases

- `test_readMazeTerminal`: Testing reading maze from terminal, normal case. Read a 7 by 5 maze from terminal.

# Team Member 1 - Test Case Documentation
**Name of the file:** Saad_TeamMember1_Tests  
**Task:** Read maze from terminal and build maze in Minecraft.

## Overview
This test suite validates the functionality implemented by Team Member 1. It focuses on reading a maze from the terminal, validating input, handling edge cases, and ensuring that the maze is correctly parsed before building it in Minecraft.

---

## Test Case 1: Valid Maze Input
**Purpose:**  
To verify that a correctly formatted maze (odd dimensions, valid characters) is accepted and processed successfully.

**Assumptions:**  
- User enters `"done"` to set the base point correctly.
- Maze dimensions are valid odd numbers.
- Maze contains only `'x'` (walls) and `'.'` (paths).
- Input characters match `xlength * zlength`.

---

## Test Case 2: Invalid Dimensions
**Purpose:**  
To test the rejection of even maze dimensions, which are not allowed.

**Assumptions:**  
- Maze must have odd length and width for correct structure.
- User still provides `"done"` correctly.
- Input should trigger a specific validation message.

---

## Test Case 3: Invalid Maze Characters
**Purpose:**  
To confirm that any character outside of `'x'` and `'.'` causes a read error and the maze is rejected.

**Assumptions:**  
- Maze dimensions are valid.
- Invalid characters (e.g., `'#'`) in the input should result in incorrect character count.
- Application should display an error and reject the maze.

---

## Test Case 4: Zero or Negative Dimensions
**Purpose:**  
To ensure the program correctly rejects maze dimensions that are zero or negative.

**Assumptions:**  
- Dimensions must be positive integers.
- Input like `0 0` should trigger a validation error and stop maze input.

---

## Test Case 5: Base Point Input Fails
**Purpose:**  
To test how the program handles an incorrect base point setup, such as mistyped input.

**Assumptions:**  
- The user must type `"done"` to successfully register the base point.
- Any other input (e.g., `diner`) should cause an error and stop further processing.

---

## Test Case 6: Base Point Input Uses Uppercase
**Purpose:**
To test how the program handles case-sensitive input when the user attempts to set the base point using uppercase characters.

**Assumptions:**
- The user is required to type "done" in lowercase to successfully register the base point.
- Typing "DONE" (uppercase) or any other variation should be rejected by the system.

The program should print an error message and return to the main menu without proceeding.

---

## Notes
- All test cases simulate realistic user interaction through standard input.
- Test input is recorded in: `test_readMazeTerminal.input`
- Expected outputs are demonstrated in: `Saad_TeamMember1_TestOutput.txt`
