<<<<<<< HEAD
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
=======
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
To verify that a correctly formatted maze (5x5, valid characters) is accepted and processed successfully.

**Input Sequence:**  
1
1
done
5 5
xxxxx
x...x
x.x.x
x...x
xxxxx
2
5

**Expected Outcome:**  
Maze is accepted, printed, and can be built in Minecraft.

---

## Test Case 2: Maze with Multiple Entrances (Triggers Auto-Fix)
**Purpose:**  
To verify the program detects multiple entrances and triggers auto-fix when the user agrees.

**Input Sequence:**  

1
1
done
5 5
x...x
x...x
x.x.x
x...x
x...x
y
2
5

**Expected Outcome:**  
Maze is flagged for multiple entrances, user agrees to fix, then maze is built.

---

## Test Case 3: Isolated Region in Maze
**Purpose:**  
To verify that isolated path regions are identified and fixed.

**Input Sequence:**  
1
1
done
5 5
xxxxx
x...x
xxx.x
x...x
xxxxx
y
5

**Expected Outcome:**  
Program flags unreachable cells, user agrees to auto-fix, then program exits successfully.

---

## Test Case 4: Mistyped "done" input and Loop Maze
**Purpose:**  
To check handling of incorrect base point input and maze with a loop.

**Input Sequence:**  
1
1
done1
5 5
xxxxx
x...x
x.x.x
x...x
xxxxx
y
2
5

**Expected Outcome:**  
Program rejects invalid base input, expects retry, then flags the maze, and successfully fixes it.

---

## Test Case 5: No Entrance Present
**Purpose:**  
To confirm the program adds a valid entrance when none exists in the maze.

**Input Sequence:**  
1
1
done
5 5
xxxxx
x.x.x
x.x.x
x.x.x
xxxxx
y
5
**Expected Outcome:**  
Program identifies missing entrance, inserts one automatically after user agrees.

---

## Test Case 6: Base Point Input in All Caps ("DONE")
**Purpose:**  
To confirm input is case-sensitive and only "done" is accepted.

**Input Sequence:**  
1
1
DONE                      
5        

**Expected Outcome:**  
Base point input fails, prints error message, and returns to main menu.

---

## Notes
- All test cases simulate realistic user interaction through standard input.
- Test input is recorded in: `test_readMazeTerminal.input`
- Expected outputs are demonstrated in: `Saad_TeamMember1_TestOutput.txt`
>>>>>>> fa4d201 (READMEFILE updated and Saad_TeamMEMBER1_Tests updated to match the new test cases.)
