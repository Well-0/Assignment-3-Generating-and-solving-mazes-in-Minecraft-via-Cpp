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
## Notes
- All test cases simulate realistic user interaction through standard input.
- Test input is recorded in: `test_readMazeTerminal.input`
- Expected outputs are demonstrated in: `Saad_TeamMember1_TestOutput.txt`
- Critical segmentation fault bug in minimal maze generation has been FIXED -- BR
