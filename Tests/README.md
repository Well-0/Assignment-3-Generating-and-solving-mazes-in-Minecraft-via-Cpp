# Automating running tests - Bashir
`sh run_tests.sh` will do the following:
- Compile all the code
- Enumerate through all test file pairs, where an identical filename exists coresponding to a test name, with different extensions for inpit and expected output.
- For each file pair, run the test, then compare the diffs of the output to the expected output; if none, print PASS, else FAIL and log diff to failed_outputs subdir. 

In some cases, I found bugs where a test would run infinitely because of a faulty infinite loop, so I added a timeout of ~10 seconds.

In other cases, a single test hitting a segfault, would stop the subsequent tests from running, this was also fixed.

# Descriptions of test cases

- `test_readMazeTerminal`: Testing reading maze from terminal, normal case. Read a 7 by 5 maze from terminal.

# Team Member 1 - Test Case Documentation
**Name of the file:** Saad_TeamMember1_Tests  
**Task:** Read maze from terminal and build maze in Minecraft.

## Overview
This test suite validates the functionality implemented by Team Member 1. It focuses on reading a maze from the terminal, validating input, handling edge cases, and ensuring that the maze is correctly parsed before building it in Minecraft.

---

## Test Case 1: Maze with Multiple Entrances (Triggers Auto-Fix)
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

## Test Case 2: Isolated Region in Maze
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

## Test Case 3: Mistyped "done" input and Loop Maze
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

## Test Case 4: No Entrance Present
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

## Test Case 5: Base Point Input in All Caps ("DONE")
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

## Test Case 6: Wrong character written during maze structure input
**Purpose:**  
To confirm input is case-sensitive and only "done" is accepted.

**Input Sequence:**  
1
1
done
9 7
xxxx$x                      
5        

**Expected Outcome:**  
Base point input fails, prints error message, and returns to main menu.

---

# Team Member 2 - Test Case Documentation

---

## Test Case 1: Even Dimensions Input
**Purpose:**  
To verify the program correctly rejects even-numbered dimensions as per maze generation requirements.

**Input Sequence:**  
1
2
done
6 8
5

**Expected Outcome:**  
Program rejects even dimensions with "Maze dimensions must be positive odd numbers" error and returns to main menu.

---

## Test Case 2: Negative Dimensions Input
**Purpose:**  
To ensure the program handles negative dimension inputs gracefully without crashing.

**Input Sequence:**  
1
2
done
-5 -3
5

**Expected Outcome:**  
Program rejects negative dimensions with appropriate error message and returns to main menu safely.

---

## Test Case 3: Zero Dimensions Input
**Purpose:**  
To test boundary condition handling when zero dimensions are provided.

**Input Sequence:**  
1
2
done
0 0
5

**Expected Outcome:**  
Program correctly identifies zero as invalid dimension and provides error feedback.

---

## Test Case 4: Minimal 1x1 Maze (Segfault crash detected & fixed)
**Purpose:**  
To test the smallest theoretically valid maze size and ensure proper error handling for dimensions too small for the recursive division algorithm.

**Input Sequence:**  
1
2
done
1 1
5

**Expected Outcome:**  
**FIXED:** Previously caused segmentation fault. Now properly validates maze dimensions and gracefully handles cases where dimensions are too small (< 3x3) for the recursive division algorithm. Program displays clear error message explaining minimum requirements and returns to main menu safely.

---

## Test Case 5: Deterministic Test Mode Generation (5x5)
**Purpose:**  
To verify that test mode produces consistent, deterministic maze generation using fixed seed.

**Input Sequence:**  
1
2
done
5 5
2
5

**Expected Outcome:**  
Program successfully generates a 5x5 maze in test mode with deterministic output. The maze structure should be consistent across multiple runs due to the fixed seed (42) used in test mode, demonstrating the difference between normal mode (random) and test mode (deterministic).

---

## Test Case 6: Large Maze Generation (7x13)
**Purpose:**  
To test successful maze generation with larger dimensions and verify the algorithm handles non-square mazes correctly.

**Input Sequence:**  
1
2
done
7 13
2
5

**Expected Outcome:**  
Program successfully generates a 7x13 maze using the recursive division algorithm. This tests a larger, non-square maze to ensure the algorithm scales properly and handles rectangular mazes with different width/height ratios. The maze should be displayed with proper structure, then the program attempts to build it in Minecraft before exiting gracefully.

---

## Notes
- All test cases simulate realistic user interaction through standard input.
- Test input is recorded in: `test_readMazeTerminal.input`
- Expected outputs are demonstrated in: `Saad_TeamMember1_TestOutput.txt`
- Critical segmentation fault bug in minimal maze generation has been FIXED -- BR
