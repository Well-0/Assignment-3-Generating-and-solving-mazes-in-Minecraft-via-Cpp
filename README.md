# COSC_Assignment3
COSC2804 - C++ Programming Studio - RMIT university

# Running the code
Team, to run, please use the following command:
`make clean && make all && ./build/mazeRunner`
This will clean the old build artifacts to ensure we don't have an accidental case of failing to compile, then running the old version, and working off that. This happened to one member. So lets use this as an all in one 'run' command.

# Starting the Minecraft server
`export JAVA_HOME=$(/usr/libexec/java_home -v 17)`
`./start.command`
This is because we need to set the correct java version in the env for it to work. Likely only on macOS?

## Task Allocation
- Team member 1: <Saad Ahmed Mohammed, s4096321>
- Team member 2: <Bashir Rahmah, s4094267>
- Team member 3: <Darian Albuquerque, s4087853>

## Contribution Notes
> One group member had difficulty using git, causing several issues, including entire-project whitespace commits, overwriting the remote repository, resets, and more. This occurred after a large chunk of contributions. He had apparently liaised with the in-class instructors to remedy some of the issues, but a more thorough audit of contributions is requested to ensure the veracity of the git blame data that the markers may be using to evaluate contributions is representative of the messy reality, given that a lot of code is now wrongly attributed. As such, find below a high-level overview of contributions -- BR: 
- <Bashir Rahmah, s4094267>
    - Implemented his tasks, including contributing in-full his test cases, MazeGenerator.h, MazeGenerator.cpp and MazeDivisibleRegion.cpp.
    - Updated the Makefile to build in a separate build directory, resolve initial build issues with headers, and include teammates' files to support them in compiling their code.
    - Played a key role in working with all team members to ensure project integration at an early stage, including extensive time spent teaching git, helping them configure their environments, assisting with compile issues, resolving git issues, outlining flaws in test cases.
    - Implemented things like the -testmode command line arg, testmode teleportation, and other minor functionality in the mazeRunner to be used by the team, with a focus on integration before complete implementations were written.
    - Provided extensive feedback on the majority of team members' commits, usually via Discord by outlining failure points, compliance issues with code style guidelines, project spec misalignment, inefficient data management, advocating for defensive programming practices, and more.

- <Saad Ahmed Mohammed, s4096321>
    - Created mazeRunner.cpp, the main driver of the program, including the menu system, state machine handling, and integration with maze generation, solving, and rendering features. 
    - Implemented the core functionality for reading maze structures from terminal input, including validation for maze dimensions (odd and positive), character correctness (x and . only), and structural integrity (single entrance and full path reachability).
    - Developed MazeReadWriteUtils.cpp and MazeReadWriteUtils.h, which includes user prompts, error handling, and a BFS-based validation system to ensure the maze is solvable.
    - Created the Minecraft maze rendering logic that builds both walls and paths using Minecraft blocks with visual feedback. The colour-coded entrance (blue carpet) and exit (red carpet) markers were implemented by Darian; however, Saad Ahmed Mohammed helped out with the foundation of the generator. Saad later adjusted the logic to support mazes of any valid odd size.
    - Wrote test cases to simulate edge cases such as mazes with multiple entrances or unreachable regions, verifying the robustness of input validation and the fix mechanism.
 
- <Darian Albuquerque, s4087853>
    - Developed the MazeSolver.h and MazeSolver.cpp files, implementing the manual solving mode, and maze solving algorithm using a Breadth-first search (BFS) approach which creates a path from the entrance to the exit.
    - Implemented the Minecraft rendering logic for the entrance and exit markers (blue and red carpets).
    - Fixed the problem with whitespace commits, solved the problem of diverging branches, and ensured that the code was correctly pushed , and that all the team's work was unaffected.

# Automating running tests - Bashir
`sh Tests/run_tests.sh` will do the following:
- Compile all the code
- Enumerate through all test file pairs, where an identical filename exists coresponding to a test name, with different extensions for inpit and expected output.
- For each file pair, run the test, then compare the diffs of the output to the expected output; if none, print PASS, else FAIL and log diff to failed_outputs subdir. 

In some cases, I found bugs where a test would run infinitely because of a faulty infinite loop, so I added a timeout of ~10 seconds.

In other cases, a single test hitting a segfault, would stop the subsequent tests from running, this was also fixed.

## Branchers
> Note: We seldom used feature branches or akin, and instead committed directly to main. In retrospect, being able to review individual feature pull requests may have been better instead of referencing commit IDs on Discord and irl. Hence, this section is somewhat irrelevant -- BR.
- Bashir Rahmah, latest individual code in branch `bashir-task2`
- Saad Mohammed, latest individual code in branch `saad-task1`
- Darian Albuquerque, latest individual code in branch `backup-branch`
- Integrated code in branch `main`

# Example Mazes (for manual)
### Maze #1
Dimensions: 3 5

```
xxx
..x
x.x
x.x
xxx
```

### Maze #2
Dimensions: 9 7
```
xxxxx.x
x.....x 
x.xxx.x
x.x...x 
xxx.xxx   
x.....x    
x.xxxxx  
x.....x        
xxxxxxx   
```

### Maze #3
Dimensions: 5 5
```
xxx.x
x...x
x.xxx
x...x
xxxxx
```

## Video recording
Link: https://vimeo.com/1093490540?share=copy#t=0
Declaration: I have setup the links such that anyone at RMIT can acess the video.   
